// Soundtrack synthesised from scratch. Bead rattle is driven by the collisions the simulator logged.
#include "common.h"
constexpr int SR = 48000; constexpr float TAU = 6.28318530718f;
struct BP { float lo = 0, bd = 0; float operator()(float x, float f, float q) { float k = 2 * std::sin(float(M_PI) * std::min(f, 9000.f) / SR); float hp = x - lo - q * bd; bd += k * hp; lo += k * bd; return bd; } };
struct Rev {                                                       // 8-line feedback delay network
    std::vector<float> d[8]; int p[8] = {}; float lp[8] = {};
    Rev() { const int L[8] = {1557, 1949, 2399, 2903, 3467, 4027, 4639, 5303}; for (int i = 0; i < 8; i++) d[i].assign(L[i], 0); }
    void run(float l, float r, float& ol, float& orr) { float v[8], s = 0; for (int i = 0; i < 8; i++) { lp[i] += .42f * (d[i][p[i]] - lp[i]); v[i] = lp[i]; s += v[i]; }
        s *= .25f; for (int i = 0; i < 8; i++) { d[i][p[i]] = ((i & 1) ? r : l) + .87f * (v[i] - s); p[i] = (p[i] + 1) % d[i].size(); }
        ol = v[0] + v[2] + v[4] - v[6]; orr = v[1] + v[3] + v[5] - v[7]; } };
int main(int argc, char** argv) {
    const int N = SR * FRAMES / FPS; std::vector<float> L(N), R(N), sL(N), sR(N), eL(N + 1), eR(N + 1);
    FILE* f = fopen(argv[1], "rb"); if (!f) return 1;
    std::vector<V3> ev; float h[3]; int ne; int last = 0;
    while (fread(h, 4, 3, f) == 3 && fread(&ne, 4, 1, f) == 1) {
        int i = std::min(N, int(h[0] * SR)); for (int k = last; k <= i; k++) { eL[k] = std::sqrt(h[1]); eR[k] = std::sqrt(h[2]); } last = i + 1;
        size_t o = ev.size(); ev.resize(o + ne); if (ne && fread(&ev[o], 12, ne, f) != size_t(ne)) return 2; }
    printf("impacts sampled: %zu\n", ev.size());
    uint32_t rng = 7; auto rnd = [&] { return hashf(rng++) * 2 - 1; };
    // individual clicks
    double keep = std::min(1.0, 60000.0 / std::max<size_t>(1, ev.size()));
    for (auto& e : ev) { if (hashf(rng++) > keep) continue; float ts = std::pow(timeScale(e.x), .45f), v = std::min(1.f, e.z / 120); int s = (e.x + hashf(rng++) * .004f) * SR;
        float fr = (1900 + 4200 * hashf(rng++)) * ts, dc = .0022f + .006f * hashf(rng++), a = .055f * std::pow(v, .8f), pl = std::sqrt(.5f * (1 - .85f * e.y)), pr = std::sqrt(.5f * (1 + .85f * e.y));
        for (int k = 0; k < dc * 6 * SR && s + k < N; k++) { float t = float(k) / SR, x = a * std::exp(-t / dc) * (std::sin(TAU * fr * t) + .5f * std::sin(TAU * fr * 2.71f * t)); L[s + k] += x * pl; R[s + k] += x * pr; } }
    BP b[10]; float mL = 0, mR = 0, pk = 1; for (float x : eL) pk = std::max(pk, x);
    const float chordA[] = {55, 82.41f, 110}, chordB[] = {55, 110, 164.81f, 220, 277.18f, 329.63f, 493.88f};
    double phS = 0;
    for (int i = 0; i < N; i++) {
        float t = float(i) / SR, w = rnd(), w2 = rnd();
        mL += (eL[i] / pk - mL) * .0012f; mR += (eR[i] / pk - mR) * .0012f; float ts = timeScale(t), c = std::pow(ts, .4f);
        float gl = std::pow(mL, .75f), gr = std::pow(mR, .75f);
        L[i] += gl * (b[0](w, 2600 * c, .9f) * .30f + b[1](w2, 420 * c, .8f) * .55f); R[i] += gr * (b[2](w2, 2900 * c, .9f) * .30f + b[3](w, 380 * c, .8f) * .55f);
        // opening drone: swells, then vanishes at release so the fall is almost silent
        float d = smooth(0, 1.6f, t) * smooth(T_RELEASE + .12f, T_RELEASE, t), x = 0, y = 0;
        for (int k = 0; k < 3; k++) { x += std::sin(TAU * chordA[k] * t + .6f * std::sin(TAU * .3f * t + k)) / (1 + k); y += std::sin(TAU * chordA[k] * 1.004f * t + k) / (1 + k); }
        x *= d * .13f; y *= d * .13f;
        float air = smooth(T_RELEASE, T_IMPACT - .02f, t) * (t < T_IMPACT); air *= air; float an = b[4](w, 300 + 1500 * air, .5f) * air * .28f; x += an; y += b[5](w2, 320 + 1500 * air, .5f) * air * .28f;
        // impact
        if (t > T_IMPACT) { float u = t - T_IMPACT, ph = TAU * (34 * u + 60 * .09f * (1 - std::exp(-u / .09f))); float bm = std::sin(ph) * std::exp(-u / .75f) * .85f + b[6](w, 110, .7f) * std::exp(-u / .16f) * .9f; x += bm; y += bm; }
        // the eye assembles: major chord opens up
        float e = smooth(5.6f, 9.6f, t) * smooth(T_OPEN + .35f, T_OPEN - .05f, t);
        for (int k = 0; k < 7; k++) { float g = smooth(5.6f + k * .5f, 7.6f + k * .5f, t) * e * .062f / (1 + k * .12f); x += g * std::sin(TAU * chordB[k] * t + .8f * std::sin(TAU * (.21f + k * .03f) * t)); y += g * std::sin(TAU * chordB[k] * 1.003f * t + k + .8f * std::sin(TAU * (.19f + k * .04f) * t)); }
        // heartbeat
        for (float hb : {9.75f, 10.0f, 10.75f, 11.0f, T_OPEN}) if (t > hb) { float u = t - hb; float a = std::exp(-u / .085f) * std::min(1.f, u * 250) * .62f; float k = std::sin(TAU * (46 * u + 1.3f * (1 - std::exp(-u / .02f)))) * a; x += k; y += k; }
        // the drain: falling endless tone + suction
        float q = smooth(T_OPEN, 13.8f, t) * smooth(14.85f, 14.35f, t);
        if (t > T_OPEN) { phS += (t - T_OPEN) * .38 / SR; double oct = std::fmod(phS, 1.0); for (int k = 0; k < 6; k++) { double pos = k + 1 - oct; float fr = 27.5f * std::pow(2.f, float(pos)); float g = std::exp(-std::pow((pos - 2.8f) / 1.3f, 2.f)) * q * .10f; static double ph[6]; static double prev = 0; if (k == 0) { if (oct < prev) { for (int m = 0; m < 5; m++) ph[m] = ph[m + 1]; ph[5] = 0; } prev = oct; } ph[k] += fr / SR; x += g * std::sin(TAU * float(ph[k] - std::floor(ph[k]))); y += g * std::sin(TAU * float(ph[k] - std::floor(ph[k])) + .7f); } 
            float fc = 1400 * std::pow(.12f, (t - T_OPEN) / 3.2f); x += b[7](w, fc, .35f) * q * .30f; y += b[8](w2, fc * 1.1f, .35f) * q * .30f; }
        sL[i] = x; sR[i] = y;
    }
    Rev rv; float mx = 0;
    for (int i = 0; i < N; i++) { float t = float(i) / SR, a, c, l = L[i] * .75f + sL[i], r = R[i] * .75f + sR[i]; rv.run(l * .16f, r * .16f, a, c); l += a * .5f; r += c * .5f; float fd = smooth(0, .15f, t) * smooth(15.f, 14.7f, t); L[i] = std::tanh(l * 1.25f) * fd; R[i] = std::tanh(r * 1.25f) * fd; mx = std::max({mx, std::fabs(L[i]), std::fabs(R[i])}); }
    std::vector<int16_t> o(N * 2); for (int i = 0; i < N; i++) { o[i * 2] = L[i] / mx * 29000; o[i * 2 + 1] = R[i] / mx * 29000; }
    FILE* g = fopen(argv[2], "wb"); auto u32 = [&](uint32_t v) { fwrite(&v, 4, 1, g); }; auto u16 = [&](uint16_t v) { fwrite(&v, 2, 1, g); }; uint32_t nb = o.size() * 2;
    fwrite("RIFF", 1, 4, g); u32(36 + nb); fwrite("WAVEfmt ", 1, 8, g); u32(16); u16(1); u16(2); u32(SR); u32(SR * 4); u16(4); u16(16); fwrite("data", 1, 4, g); u32(nb); fwrite(o.data(), 1, nb, g); fclose(g);
}
