// sound.cpp - the complete 40.0 s soundtrack of the shadow film, synthesised from nothing. 48 kHz stereo, no libraries, no samples.
//   g++ -O3 -march=native -ffast-math -std=c++20 -Wall sound.cpp -o sound      ./sound out.wav [stemdir]
// Every sound is an event or a bed written into a Track; a Track has one acoustic space (image-source early reflections + 16-line FDN)
// and a post fader. Events are peak-normalised and beds RMS-normalised before they are placed, so every level below is a real dBFS number.
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <functional>
#include <memory>
#include <string>
#include <vector>
constexpr int SR = 48000, N = 40 * SR;
constexpr double PI = 3.14159265358979323846, TAU = 2 * PI;
using Buf = std::vector<double>;
using Fn = std::function<double(double)>;
struct St { Buf l, r; St(int n = N) : l(n), r(n) {} };
static double db(double x) { return pow(10, x / 20); }
static double clamp(double x, double a = 0, double b = 1) { return x < a ? a : x > b ? b : x; }
static double sstep(double a, double b, double x) { x = clamp((x - a) / (b - a)); return x * x * (3 - 2 * x); }
static double mix(double a, double b, double t) { return a + (b - a) * t; }
static double cents(double f, double c) { return f * pow(2, c / 1200); }
static double win(double t, double a, double b, double in, double out) { return sstep(a, a + in, t) * (1 - sstep(b - out, b, t)); }   // fader window
static int S(double t) { return (int)std::lround(t * SR); }
struct Rng { uint64_t s; Rng(uint64_t k) : s(k * 0x9E3779B97F4A7C15ull + 0x1234567) { u(); u(); }
    double u() { s ^= s << 13; s ^= s >> 7; s ^= s << 17; return (s >> 11) * (1.0 / 9007199254740992.0); }
    double b() { return 2 * u() - 1; } double r(double a, double c) { return a + (c - a) * u(); } };
static double hash(uint32_t k, int64_t i) { uint64_t x = (uint64_t)i * 0x9E3779B97F4A7C15ull ^ (uint64_t)k * 0xD1B54A32D192ED03ull; x ^= x >> 31; x *= 0xBF58476D1CE4E5B9ull; x ^= x >> 29; return (x >> 11) * (2.0 / 9007199254740992.0) - 1; }
static double vn(uint32_t k, double x) { double f = floor(x); x -= f; double u = x * x * x * (x * (x * 6 - 15) + 10); return mix(hash(k, (int64_t)f), hash(k, (int64_t)f + 1), u); }   // smooth noise -1..1

// ---- filters
struct Bq { double b0 = 1, b1 = 0, b2 = 0, a1 = 0, a2 = 0, z1 = 0, z2 = 0;
    double operator()(double x) { double y = b0 * x + z1; z1 = b1 * x - a1 * y + z2; z2 = b2 * x - a2 * y; return y; } };
enum { LP, HP, BP, PK, LS, HS };
static Bq bq(int type, double f, double q = .7071, double g = 0) {
    double w = TAU * std::min(f, SR * .49) / SR, c = cos(w), s = sin(w), al = s / (2 * q), A = pow(10, g / 40), r = 2 * sqrt(A) * al, b0, b1, b2, a0, a1, a2;
    if (type == LP) b1 = 1 - c, b0 = b2 = b1 / 2, a0 = 1 + al, a1 = -2 * c, a2 = 1 - al;
    else if (type == HP) b1 = -(1 + c), b0 = b2 = -b1 / 2, a0 = 1 + al, a1 = -2 * c, a2 = 1 - al;
    else if (type == BP) b0 = al, b1 = 0, b2 = -al, a0 = 1 + al, a1 = -2 * c, a2 = 1 - al;
    else if (type == PK) b0 = 1 + al * A, b1 = a1 = -2 * c, b2 = 1 - al * A, a0 = 1 + al / A, a2 = 1 - al / A;
    else { double k = type == LS ? 1 : -1; b0 = A * (A + 1 - k * (A - 1) * c + r); b1 = k * 2 * A * (A - 1 - k * (A + 1) * c); b2 = A * (A + 1 - k * (A - 1) * c - r); a0 = A + 1 + k * (A - 1) * c + r; a1 = -k * 2 * (A - 1 + k * (A + 1) * c); a2 = A + 1 + k * (A - 1) * c - r; }
    Bq o; o.b0 = b0 / a0, o.b1 = b1 / a0, o.b2 = b2 / a0, o.a1 = a1 / a0, o.a2 = a2 / a0; return o; }
static void run(Buf& x, Bq f) { for (auto& v : x) v = f(v); }
struct Svf { double g = 0, k = 1, a = 0, z1 = 0, z2 = 0, lp = 0, bp = 0, hp = 0;                                              // safe to modulate every sample
    void set(double f, double q) { g = tan(PI * clamp(f, 10, SR * .45) / SR); k = 1 / q; a = 1 / (1 + g * (g + k)); }
    void in(double x) { hp = (x - (g + k) * z1 - z2) * a; bp = g * hp + z1; z1 = g * hp + bp; lp = g * bp + z2; z2 = g * bp + lp; } };
struct Mode { double c = 0, r2 = 0, g = 0, y1 = 0, y2 = 0;                                                                     // ringing two-pole: unit impulse -> decaying sine of amplitude amp
    Mode(double f, double t60, double amp) { double r = pow(10, -3 / (t60 * SR)), w = TAU * f / SR; c = 2 * r * cos(w); r2 = r * r; g = f > SR * .46 ? 0 : amp * sin(w); }
    double operator()(double x) { double y = c * y1 - r2 * y2 + g * x; y2 = y1; y1 = y; return y; } };
struct Pink { double a = 0, b = 0, c = 0; double operator()(double w) { a = .99765 * a + w * .099046; b = .963 * b + w * .2965164; c = .57 * c + w * 1.0526913; return (a + b + c + w * .1848) * .25; } };
static Buf ringModes(const Buf& x, std::vector<Mode> m) { Buf y(x.size()); for (size_t i = 0; i < x.size(); i++) for (auto& k : m) y[i] += k(x[i]); return y; }
static Buf& normPeak(Buf& x) { double p = 1e-12; for (double v : x) p = std::max(p, fabs(v)); for (auto& v : x) v /= p; return x; }
static Buf& edges(Buf& x, double in = .001, double out = .02) { int n = x.size(), a = S(in), b = S(out); for (int i = 0; i < n; i++) x[i] *= clamp((double)i / a) * sstep(0, b, n - 1 - i); return x; }

// ---- spaces: shoebox image sources for the early part, Jot feedback delay network for the late part
struct Space { double lx, ly, lz, wall, floor, ceil, ends, t60, t60hi, size, pre, late, early, lowcut; };
static const Space ALLEY{26, 6.5, 3.4, .80, .72, 0, .25, 1.25, .55, 1.25, .012, .50, .85, 110}, ROOM{4.8, 2.7, 3.8, .60, .45, .55, .60, .46, .30, .52, .004, .45, .8, 90},
    OPEN{40, 9, 14, .55, .5, 0, .4, 1.9, .6, 1.9, .045, .7, .5, 160}, STUDIO{11, 5.5, 8, .62, .5, .6, .62, 1.7, .95, 1.2, .018, .55, .55, 110}, HALL{24, 12, 16, .66, .55, .6, .66, 3.9, 1.7, 2.0, .032, .75, .45, 100};
static St reverb(const St& in, const Space& s) {
    St out; int n = in.l.size(); const double c = 343;
    std::vector<Buf> dark(6, Buf(n)); for (int i = 0; i < n; i++) dark[0][i] = .7071 * (in.l[i] + in.r[i]);
    for (int o = 1; o < 6; o++) { dark[o] = dark[o - 1]; double z = 0; for (auto& v : dark[o]) z += .55 * (v - z), v = z; }                                   // each bounce loses some treble
    double sx = .43 * s.lx, sy = 1.1, sz = .38 * s.lz, rx = .52 * s.lx, ry = 1.35, rz = .66 * s.lz, d0 = std::hypot(sx - rx, sy - ry, sz - rz);
    for (int i = -3; i <= 3; i++) for (int j = -2; j <= 2; j++) for (int k = -5; k <= 5; k++) { int ord = abs(i) + abs(j) + abs(k); if (!ord || ord > 5) continue;
        double x = i & 1 ? (i + 1) * s.lx - sx : i * s.lx + sx, y = j & 1 ? (j + 1) * s.ly - sy : j * s.ly + sy, z = k & 1 ? (k + 1) * s.lz - sz : k * s.lz + sz;
        int nc = j > 0 ? (j + 1) / 2 : -j / 2, nf = abs(j) - nc; double g = pow(s.ends, abs(i)) * pow(s.wall, abs(k)) * pow(s.floor, nf) * (nc ? pow(s.ceil, nc) : 1); if (g < .004) continue;
        for (int e = 0; e < 2; e++) { double ex = rx + (e ? .11 : -.11), d = std::hypot(x - ex, y - ry, z - rz), dir = (x - ex) / d * (e ? 1 : -1), a = g * d0 / d * (.75 + .25 * dir) * s.early; int del = S((d - d0) / c + .0006 * (hash(e + 7, i * 100 + j * 10 + k)));
            if (del < 20) continue;
            Buf& o = e ? out.r : out.l; const Buf& q = dark[ord]; for (int t = del; t < n; t++) o[t] += q[t - del] * a; } }
    static const int len[16] = {1031, 1163, 1289, 1427, 1549, 1693, 1811, 1949, 2087, 2221, 2371, 2503, 2659, 2801, 2939, 3109}; constexpr int M = 1 << 14;
    std::vector<std::vector<double>> dl(16, std::vector<double>(M)); double L[16], G[16], P[16], z[16] = {}; int w = 0;
    for (int i = 0; i < 16; i++) { L[i] = len[i] * s.size; double g = pow(10, -3 * L[i] / (SR * s.t60)), gh = pow(10, -3 * L[i] / (SR * s.t60hi)); double q = gh / g, a = 0, b = .999;   // one-pole with the right loss at DC and at 6 kHz
        double cw = cos(TAU * 6000 / SR); for (int k = 0; k < 40; k++) { double p = (a + b) / 2, h = (1 - p) / sqrt(1 + p * p - 2 * p * cw); (h > q ? a : b) = p; } P[i] = a; G[i] = g; }
    struct Ap { std::vector<double> d; int i = 0; Ap(int n) : d(n) {} double operator()(double x) { double y = d[i] - .62 * x; d[i] = x + .62 * y; i = (i + 1) % d.size(); return y; } };
    std::vector<Ap> al{{211}, {337}, {523}, {811}}, ar{{227}, {353}, {547}, {787}}; Bq hl = bq(HP, s.lowcut), hr = hl; int pre = S(s.pre) + 200;
    for (int t = 0; t < n; t++) {
        double a = t >= pre ? hl(in.l[t - pre]) : 0, b = t >= pre ? hr(in.r[t - pre]) : 0; for (auto& f : al) a = f(a); for (auto& f : ar) b = f(b);
        double x[16], ol = 0, orr = 0;
        for (int i = 0; i < 16; i++) { double d = L[i] + (i & 1 ? 5.0 * sin(TAU * (.23 + .061 * i) * t / SR + i) : 0), rp = w - d + M; int ip = (int)rp; double f = rp - ip; double v = mix(dl[i][ip & (M - 1)], dl[i][(ip + 1) & (M - 1)], f); z[i] = v + (z[i] - v) * P[i]; x[i] = z[i] * G[i]; }
        for (int i = 0; i < 16; i++) (i & 1 ? orr : ol) += (i & 2 ? -1 : 1) * x[i];
        for (int h = 1; h < 16; h *= 2) for (int i = 0; i < 16; i += 2 * h) for (int j = i; j < i + h; j++) { double p = x[j], q = x[j + h]; x[j] = p + q; x[j + h] = p - q; }
        for (int i = 0; i < 16; i++) dl[i][w] = x[i] * .25 + (i & 1 ? b : a) * ((i & 4) ? -.35 : .35);
        w = (w + 1) & (M - 1);
        out.l[t] += ol * s.late; out.r[t] += orr * s.late; }
    return out; }

struct Track { std::string name; const Space* sp; double wet; Fn post; St dry, send; };
static std::vector<Track*> tracks;
static Track& track(const char* n, const Space& s, double wetDb, Fn post = [](double) { return 1.0; }) { tracks.push_back(new Track{n, &s, db(wetDb), post, {}, {}}); return *tracks.back(); }
// one mono event: constant power pan with a small inter-aural delay and shadow, so it sits in space rather than on a slider
static void place(Track& k, Buf x, double t, double dB, double pan = 0, double wetMul = 1) {
    double g = db(dB), th = (pan + 1) * PI / 4, gl = cos(th) * g * 1.4142, gr = sin(th) * g * 1.4142; int o = S(t), itd = (int)(fabs(pan) * 26); double z = 0, sh = 1 - .55 * fabs(pan);
    for (int i = 0; i < (int)x.size() + itd; i++) { int j = i + o; if (j < 0 || j >= N) continue; double near = i < (int)x.size() ? x[i] : 0, f = i >= itd ? x[i - itd] : 0; z += sh * (f - z);
        double l = (pan > 0 ? z : near) * gl, r = (pan > 0 ? near : z) * gr; k.dry.l[j] += l; k.dry.r[j] += r; k.send.l[j] += l * wetMul; k.send.r[j] += r * wetMul; } }
static void placeMove(Track& k, const Buf& x, double t, double dB, double p0, double p1, double wetMul = 1) { double g = db(dB) * 1.4142; int o = S(t), n = x.size();
    for (int i = 0; i < n; i++) if (i + o >= 0 && i + o < N) { double th = (mix(p0, p1, (double)i / n) + 1) * PI / 4, l = x[i] * cos(th) * g, r = x[i] * sin(th) * g; k.dry.l[i + o] += l; k.dry.r[i + o] += r; k.send.l[i + o] += l * wetMul; k.send.r[i + o] += r * wetMul; } }
// a stereo bed over [a,b): gen(channel) returns a sample generator of absolute time; level is RMS over the bed, env multiplies afterwards
static void bed(Track& k, double a, double b, double dB, Fn env, std::function<Fn(int)> gen, double wetMul = 1) { int n0 = std::max(0, S(a)), n1 = std::min(N, S(b)); Buf c[2]; double e = 1e-20;
    for (int ch = 0; ch < 2; ch++) { Fn f = gen(ch); c[ch].resize(n1 - n0); for (int i = 0; i < 9600; i++) f(a); for (int i = n0; i < n1; i++) { double v = f((double)i / SR); c[ch][i - n0] = v; e += v * v; } }
    double g = db(dB) / sqrt(e / (2 * (n1 - n0))); for (int i = n0; i < n1; i++) { double v = g * env((double)i / SR), l = c[0][i - n0] * v, r = c[1][i - n0] * v; k.dry.l[i] += l; k.dry.r[i] += r; k.send.l[i] += l * wetMul; k.send.r[i] += r * wetMul; } }

// ================================================================ OUD
// Digital waveguide at 96 kHz. A course is two strings a few cents apart, struck a few ms apart by the risha; each string has two polarisations
// with different decay (the two-stage decay of a real pluck). Pitch is a function of time, so slides and vibrato bend the travelling wave itself.
constexpr double D3 = 146.832; constexpr double A_ = 702, Bq_ = 853, C_ = 996, G_ = 498, F_ = 294, Eq_ = 151, D_ = 0;               // Husayni on D: E and B are neutral, near the quarter tone
struct Note { double t, c, vel, dur; double from = 0, glide = 0; double grace = 0; double vib = 0; bool open = false; };        // from/glide: slide in from `from` cents away; grace: starts `grace` cents away for 75 ms, then pulls off
static void waveguide(Buf& out, double t0, const Note& nt, double det, double amp, double t60, double beta, double bright, uint32_t seed) {
    constexpr double R = 2 * SR; double f0 = cents(D3, nt.c + det); int M = 1 << 13, w = 0; std::vector<double> d(M); double z = 0;
    double w0 = TAU * f0 / R, wh = TAU * 4500 / R, G0 = pow(10, -3 / (f0 * t60)), Gh = pow(10, -3 / (f0 * std::min(.62, t60 * .36))), lo = 0, hi = .95;                                     // loop filter from two decay times
    auto H = [](double p, double w) { return (1 - p) / sqrt(1 + p * p - 2 * p * cos(w)); };
    for (int i = 0; i < 40; i++) { double p = (lo + hi) / 2; (H(p, wh) / H(p, w0) > Gh / G0 ? lo : hi) = p; }
    double p = lo, g = G0 / H(p, w0), ph = atan2(p * sin(w0), 1 - p * cos(w0)) / w0, Pn = R / f0; Svf ex; Rng rn(seed);
    { double fc = bright; ex.g = tan(PI * fc / R); ex.k = 1.35; ex.a = 1 / (1 + ex.g * (ex.g + ex.k)); }
    int n0 = (int)(t0 * R), n = (int)((nt.dur + .5) * R), P = (int)Pn, rel = (int)(nt.dur * R); double damp = pow(10, -3 / (f0 * .13));
    for (int i = 0; i < n && n0 + i < (int)out.size(); i++) { double t = i / R, c = 0;
        if (nt.glide > 0) c += nt.from * (1 - sstep(.02, .02 + nt.glide, t));
        if (nt.grace != 0) c += nt.grace * (1 - sstep(.070, .078, t));
        c += nt.vib * sstep(.16, .5, t) * sin(TAU * 5.1 * t + .4 * sin(t * 3)) + 1.2 * vn(seed, t * 3) + 5 * nt.vel * exp(-t / .05);                                                  // tension rise right after the pluck
        double e = i < P + 8 ? (i < beta * P ? 1 - beta : -beta) * (i < P) : 0; ex.in(e); e = ex.lp;                                                               // triangular pluck = zero-mean pulse of width beta*P, softened by the plectrum
        double per = Pn / pow(2, c / 1200) - ph, rp = w - per + M * 4; int ip = (int)floor(rp); double x = rp - ip;                                               // 3rd-order Lagrange fractional read
        double a = d[(ip - 1) & (M - 1)], b = d[ip & (M - 1)], cc = d[(ip + 1) & (M - 1)], q = d[(ip + 2) & (M - 1)];
        double y = -a * x * (x - 1) * (x - 2) / 6 + b * (x + 1) * (x - 1) * (x - 2) / 2 - cc * (x + 1) * x * (x - 2) / 2 + q * (x + 1) * x * (x - 1) / 6;
        z = y * (1 - p) + z * p; double fb = z * (i > rel ? mix(g, g * damp, sstep(0, .02 * R, i - rel)) : g);
        double v = fb + e; d[w] = v; w = (w + 1) & (M - 1); out[n0 + i] += v * amp * (1 - sstep(n - .1 * R, n, i)); } }
static void pluck(Buf& raw, const Note& n, uint32_t seed, double soft) { Rng r(seed); bool low = n.c < -300; double T = (n.open ? 3.4 : 2.3) * (low ? 1.35 : 1), br = mix(2600, 7600, n.vel) * soft * (low ? .6 : 1), beta = r.r(.13, .17), P0 = 1 / cents(D3, n.c), off = low ? .0009 : std::round(.0050 / P0) * P0 + r.r(-.07, .07) * P0;   // the two strings of a course lock through the bridge, so they must not start in antiphase
    double det = r.r(1.4, 2.4), a = n.vel;
    waveguide(raw, n.t, n, -det * .4, a * .60, T, beta, br, seed + 1); waveguide(raw, n.t, n, -det * .4 + .5, a * .22, T * 1.7, beta, br * .7, seed + 1);
    waveguide(raw, n.t + off, n, det * .6, a * .48, T * .92, beta * 1.05, br * .9, seed + 2); waveguide(raw, n.t + off, n, det * .6 - .4, a * .17, T * 1.6, beta, br * .6, seed + 2);
    Bq f = bq(BP, 1250, .8), h = bq(BP, 2300, 1.3);                                                                                                               // the risha dragging over two wound strings, then letting go (raw runs at 96 kHz: corner frequencies double)
    for (int i = 0; i < 2 * S(.022); i++) { double t = i / (2.0 * SR), e = .35 * exp(-pow((t - .0015) / .0011, 2)) + exp(-pow((t - .0045) / .0007, 2)) + .7 * exp(-pow((t - .0045 - off) / .0007, 2)); double w = r.b(); int k = (int)(2 * SR * (n.t - .0045)) + i; if (k >= 0 && k < (int)raw.size()) raw[k] += (f(w) * .9 + h(w) * .5) * e * a * .10 * soft; } }
static St oudBody(const Buf& raw96) {
    Buf x(raw96.size() / 2); { constexpr int T = 63; double h[T], s = 0; for (int i = 0; i < T; i++) { double m = i - T / 2, w = .5 - .5 * cos(TAU * (i + .5) / T); h[i] = (m == 0 ? .44 : sin(PI * .44 * m) / (PI * m)) * w; s += h[i]; }
        for (size_t i = 0; i < x.size(); i++) { double a = 0; for (int k = 0; k < T; k++) { int j = (int)i * 2 + k - T / 2; if (j >= 0 && j < (int)raw96.size()) a += h[k] * raw96[j]; } x[i] = a / s; } }
    // big bowl of thin ribs + spruce top: air mode near 105 Hz, first top modes 170-480, then a dense field
    struct M { double f, q, g; }; std::vector<M> m{{104, 11, .50}, {168, 13, .42}, {213, 14, .34}, {276, 16, .34}, {347, 17, .40}, {431, 18, .36}, {522, 20, .34}, {641, 21, .30}, {764, 22, .30}, {902, 24, .28}};
    Rng r(77); for (double f = 1020; f < 6500; f *= r.r(1.07, 1.15)) m.push_back({f, 26, .30 * pow(1000 / f, .55)});
    St o(x.size()); for (int ch = 0; ch < 2; ch++) { std::vector<Bq> k; std::vector<double> kg; Rng q(5 + ch); for (auto& a : m) { k.push_back(bq(BP, a.f * (a.f > 500 ? q.r(.992, 1.008) : 1), a.q * .45)); kg.push_back(a.g * (a.f > 500 ? q.r(.55, 1.3) : 1)); }   // a driving-point admittance is positive real: every mode adds in phase, so no note falls into a hole
        Buf y(x.size()); for (size_t i = 0; i < x.size(); i++) for (size_t j = 0; j < k.size(); j++) y[i] += kg[j] * k[j](x[i]);
        Bq lo = bq(HP, 78, .7), pr = bq(PK, 2600, 1, 3), hs = bq(HS, 6000, .7, -5); auto& out = ch ? o.r : o.l; for (size_t i = 0; i < x.size(); i++) out[i] = hs(pr(lo(y[i] + x[i] * .16))); }
    return o; }
static double peakOf(const St& s) { double p = 1e-12; for (size_t i = 0; i < s.l.size(); i++) p = std::max({p, fabs(s.l[i]), fabs(s.r[i])}); return p; }
static void oud(Track& k, const std::vector<Note>& ns, double peakDb, uint32_t seed, double soft, Fn gate = [](double) { return 1.0; }) { Buf raw(2 * N); for (size_t i = 0; i < ns.size(); i++) pluck(raw, ns[i], seed + 10 * i, soft); St b = oudBody(raw); double g = db(peakDb) / peakOf(b);
    for (int i = 0; i < N; i++) { double v = g * gate((double)i / SR); k.dry.l[i] += b.l[i] * v; k.dry.r[i] += b.r[i] * v; k.send.l[i] += b.l[i] * v; k.send.r[i] += b.r[i] * v; } }

// ================================================================ BOWED STRINGS
// Helmholtz sawtooth whose every period is slightly wrong, bow noise tied to the slip, brightness that follows bow force, an instrument body.
struct Bow { Fn freq, dyn; double t0, t1; double dark, open; double vib; double noise; bool cello; };
static Buf bowed(const Bow& b, uint32_t seed) { int n = S(b.t1 - b.t0); Buf o(n); Rng r(seed); double ph = r.u(), jit = 1, amp = 1, vr = r.r(4.6, 5.8), det = r.r(-1, 1) * 5; Svf f, ns; std::vector<Bq> body;
    if (b.cello) body = {bq(PK, 104, 3, 4), bq(PK, 188, 3, 5), bq(PK, 410, 2.5, 4), bq(PK, 720, 2, -4), bq(PK, 1050, 2.5, 3), bq(PK, 2300, 1.3, 4), bq(HS, 4000, .7, -10), bq(HP, 45)};
    else body = {bq(PK, 280, 3, 4), bq(PK, 460, 3.5, 4), bq(PK, 570, 3.5, 3), bq(PK, 850, 2, -4), bq(PK, 1200, 2, 3), bq(PK, 2700, 1.2, 4), bq(HS, 5500, .7, -9), bq(HP, 120)};
    double vd = b.vib * r.r(.7, 1.3), a0 = r.r(0, 100);
    for (int i = 0; i < n; i++) { double t = b.t0 + (double)i / SR, d = clamp(b.dyn(t) * (1 + .12 * vn(seed + 5, t * 1.7 + a0)), 0, 1.3); double f0 = b.freq(t) * pow(2, (det * (b.vib > 0) + 3.5 * vn(seed + 9, t * 2.1) + vd * sin(TAU * vr * t + a0 + .8 * vn(seed + 3, t)) * (.5 + .5 * vn(seed + 4, t * .6))) / 1200);
        double dt = f0 / SR * jit; ph += dt; if (ph >= 1) { ph -= 1; jit = 1 + .0022 * r.b(); amp = 1 + .05 * r.b(); }
        double s = 2 * ph - 1; if (ph < dt) { double x = ph / dt; s -= x + x - x * x - 1; } else if (ph > 1 - dt) { double x = (ph - 1) / dt; s -= x * x + x + x + 1; }
        if (!(i & 15)) f.set(b.dark + b.open * pow(d, 1.5), .75), ns.set(1900 + 900 * d, .8);
        f.in(s * amp); ns.in(r.b()); double v = (f.lp + b.noise * ns.bp * (.25 + exp(-7 * ph))) * d; for (auto& q : body) v = q(v); o[i] = v; }
    return edges(o, .004, .02); }
static void section(Track& k, Fn freq, Fn dyn, double t0, double t1, double dB, int players, double panC, double spread, double dark, double open, double vib, bool cello, uint32_t seed) {
    for (int p = 0; p < players; p++) { Buf x = bowed({freq, dyn, t0, t1, dark, open, vib, .055, cello}, seed * 31 + p); double pan = panC + spread * (players > 1 ? 2.0 * p / (players - 1) - 1 : 0); place(k, x, t0 + .004 * hash(seed, p), dB - 10 * log10(players), clamp(pan, -1, 1)); } }
static Fn hold(double f) { return [f](double) { return f; }; }

// ================================================================ PERCUSSION
// Bendir: goat skin, air-loaded membrane modes with a pitch drop, and two gut snares under the skin. The buzz comes from the skin actually hitting the snares.
static Buf bendir(double vel, double edge, uint32_t seed, double snare = 1) { int n = S(1.5); Rng r(seed); static const double ra[] = {1, 1.59, 2.14, 2.30, 2.65, 2.92, 3.16, 3.50, 3.60, 4.06, 4.60, 5.13, 5.80}; Buf y(n); double f1 = 84 * r.r(.985, 1.015);
    std::vector<double> ph(13), am(13), tc(13); for (int m = 0; m < 13; m++) { am[m] = mix(exp(-.75 * m), .25 + .75 * exp(-pow((m - 5) / 3.5, 2)), edge) * r.r(.75, 1.25) * (m == 0 ? mix(1.2, .30, edge) : 1); tc[m] = (m == 0 ? .20 : .14 / (1 + .28 * m)) * mix(1, .6, edge); }
    Buf skin(n); for (int i = 0; i < n; i++) { double t = (double)i / SR, bend = 1 + .07 * vel * exp(-t / .045), at = 1 - exp(-t / mix(.0022, .0006, edge)); for (int m = 0; m < 13; m++) { ph[m] += TAU * f1 * ra[m] * bend / SR; skin[i] += am[m] * sin(ph[m]) * exp(-t / tc[m]) * at; } }
    normPeak(skin); Bq fl = bq(LP, mix(900, 3800, edge)), hp = bq(HP, 220); std::vector<Mode> bz{Mode(310, .05, .6), Mode(780, .035, .7), Mode(1350, .03, .8), Mode(2150, .025, .7), Mode(3300, .02, .5), Mode(4700, .015, .3)}; double last = 0;
    for (int i = 0; i < n; i++) { double t = (double)i / SR, x = skin[i] * vel, v = x - last; last = x; double hit = std::max(0.0, x - .07) * std::max(0.0, v) * 60, b = 0, e = hit * (.6 + .8 * r.u()); for (auto& q : bz) b += q(e); y[i] = skin[i] + snare * .55 * hp(b) + .35 * fl(r.b()) * exp(-t / mix(.010, .006, edge)) * (1 - exp(-t / .0008)); }
    return edges(normPeak(y), .0004, .25); }
static Buf boom(double f0, double f1, double drop, double dec, double len, uint32_t seed, double cloth) { int n = S(len); Buf y(n); Rng r(seed); double ph = 0; Bq l = bq(LP, 240), l2 = bq(LP, 700); for (int i = 0; i < n; i++) { double t = (double)i / SR, at = 1 - exp(-t / .004); ph += TAU * (f1 + (f0 - f1) * exp(-t / drop)) / SR;
        double s = sin(ph) * exp(-t / dec); s = tanh(1.5 * s) / tanh(1.5); double w = r.b(); y[i] = at * (s + 5.0 * cloth * l(w) * exp(-t / .055) + 1.1 * cloth * l2(w) * exp(-t / .02)); } return edges(normPeak(y), .002, len * .4); }

// ================================================================ FOLEY
static Buf step(double weight, double hard, double grit, double drag, uint32_t seed, double toe = .13) { Rng r(seed); int n = S(.55); Buf f(n), g(n), s(n), sc(n);
    auto thud = [&](double t, double a, double w) { int o = S(t), m = S(w); for (int i = 0; i < m; i++) if (o + i < n) f[o + i] += 48.0 / m * a * pow(sin(PI * i / m), 2) * (1 + .5 * hard * r.b()); for (int i = 0; i < S(.02); i++) if (o + i < n) sc[o + i] += a * r.b() * exp(-i / (.0035 * SR)) * std::min(1.0, i / 24.0); };
    thud(.004, 1, mix(.0055, .0004, sqrt(hard))); thud(.004 + r.r(.006, .012), .40, mix(.004, .0010, sqrt(hard))); thud(toe * r.r(.9, 1.1), .40, mix(.009, .0018, sqrt(hard))); double k = r.r(.94, 1.06);                                                // heel, its micro bounce, the ball of the foot
    for (int i = 0; i < n; i++) f[i] += 1.6 * hard * sc[i];
    Buf y = ringModes(f, {Mode(76 * k, .075, .42 * weight), Mode(128 * k, .06, .55 * weight), Mode(215 * k, .045, .55), Mode(390 * k, .032, .6), Mode(690 * k, .030, 1.5 * hard + .10), Mode(1180 * k, .023, 2.0 * hard + .05), Mode(1930 * k, .017, 1.9 * hard), Mode(3050 * k, .009, .5 * hard), Mode(4700 * k, .007, .32 * hard)}); run(y, bq(HP, mix(125, 70, clamp((weight - .9) / .7)), .7)); normPeak(y);   // a small patch of ground radiates little below 100 Hz
    Bq sk = bq(BP, 1250 * k, .6); Svf a, b; a.set(3600 * k, 1.1); b.set(1500, .7); for (int i = 0; i < n; i++) { double t = (double)i / SR, den = exp(-pow((t - .035) / .035, 2)) + .8 * exp(-pow((t - toe - .03) / .045, 2)); if (r.u() < .035 * den) g[i] = r.b() * pow(r.u(), 2) * 2.2; a.in(g[i]); g[i] = a.bp;                                // grains of sand under the sole
        b.in(r.b()); s[i] = b.bp * (.05 * exp(-pow((t - toe - .05) / .05, 2)) + drag * .30 * sstep(0, .05, t) * exp(-pow((t - .12) / .13, 2)) * (.6 + .4 * vn(seed, t * 55))); y[i] += grit * g[i] * .55 + s[i] + 2.6 * (hard + .03) * sk(sc[i]); }
    return edges(normPeak(y), .001, .12); }
static Buf glass(double f, uint32_t seed, double t60 = .55) { Rng r(seed); int n = S(1.4); Buf x(n); auto hit = [&](double t, double a) { int o = S(t); for (int i = 0; i < 9; i++) x[o + i] += a * pow(sin(PI * (i + .5) / 9), 2); }; hit(.001, 1); hit(.001 + r.r(.030, .042), .38); hit(.001 + r.r(.062, .078), .13);                 // clink, and the little chatter after it
    std::vector<Mode> m; static const double ra[] = {1, 1.52, 2.31, 2.98, 4.15}, am[] = {1, .35, .55, .22, .16}; for (int i = 0; i < 5; i++) { double q = t60 / (1 + .75 * i); m.push_back(Mode(f * ra[i] * r.r(.99, 1.01), q, am[i])); m.push_back(Mode(f * ra[i] * r.r(1.002, 1.006), q * .8, am[i] * .6)); }
    m.push_back(Mode(240, .05, .7)); m.push_back(Mode(530, .03, .5)); Buf y = ringModes(x, m); return edges(normPeak(y), .0004, .4); }
static Buf cloth(double len, Fn env, double centre, double grain, uint32_t seed) { int n = S(len); Buf y(n); Rng r(seed); Svf a, b, c; a.set(centre, .7); b.set(centre * 2.6, .9); c.set(centre * .35, .8); double cr = 0; for (int i = 0; i < n; i++) { double t = (double)i / SR, w = r.b(); if (r.u() < grain / SR) cr = 1; cr *= .9955; a.in(w); b.in(w); c.in(w);
        y[i] = env(t) * (a.bp * (.45 + .55 * vn(seed, t * 23)) + .5 * b.bp * (.15 + .9 * cr) + .7 * c.bp) * (.75 + .25 * vn(seed + 1, t * 61)); } return edges(normPeak(y), .01, .03); }
static Buf breath(double len, bool in, double shake, uint32_t seed) { int n = S(len); Buf y(n); Rng r(seed); Svf a, b, c, d; Pink pk; double z = 0; for (int i = 0; i < n; i++) { double t = (double)i / SR, u = t / len, e = in ? pow(sin(PI * pow(u, .75)), 1.3) * (.55 + .45 * u) : pow(clamp(u / .12), 1.5) * pow(1 - u, 1.4);
        double tr = 1 - shake * (.5 + .5 * sin(TAU * (6.3 * t + .5 * vn(seed, t * 3)))) * (.55 + .45 * vn(seed + 1, t * 4)); if (!(i & 31)) { double k = in ? 1.12 : 1 - .12 * u; a.set(560 * k, 2.2); b.set(1480 * k + 90 * vn(seed + 2, t * 5), 3.2); c.set(2700 * k, 3); d.set(5200, .8); }
        double w = r.b(), p = pk(w); a.in(p); b.in(w); c.in(w); d.in(w); double v = a.bp * (in ? .9 : 2.0) + b.bp * .62 + c.bp * (in ? .42 : .22) + d.bp * (in ? .13 : .05); z += .5 * (v - z); y[i] = z * e * tr; } return edges(normPeak(y), .02, .05); }

// ================================================================ THE FILM
int main(int argc, char** argv) {
    if (argc < 2) { fprintf(stderr, "sound <out.wav> [stemdir]\n"); return 1; }
    auto noiseBed = [](double f, double q, double lpf, uint32_t seed, double rate, double depth) { return [=](int ch) -> Fn { auto s = std::make_shared<Svf>(); auto p = std::make_shared<Pink>(); auto r = std::make_shared<Rng>(seed * 7 + ch); auto l = std::make_shared<Bq>(bq(LP, lpf)), h = std::make_shared<Bq>(bq(HP, 75)); int* c = new int(0);
        return [=](double t) { if (!((*c)++ & 31)) s->set(f * (1 + depth * vn(seed, t * rate + ch * 1.7)), q); s->in((*p)(r->b())); return (*h)((*l)(s->lp + .6 * s->bp)); }; }; };
    auto hum = [](double f, double buzz, uint32_t seed) { return [=](int ch) -> Fn { auto r = std::make_shared<Rng>(seed + ch); auto b = std::make_shared<Bq>(bq(BP, 2400, .8)); static const double a[] = {1, .55, .42, .16, .22, .08, .10, .04}; return [=](double t) { double v = 0; for (int k = 0; k < 8; k++) v += a[k] * sin(TAU * f * (k + 1) * t + k * 1.3 + ch * .35 * k); double c = fabs(sin(PI * f * t)); return v * (1 + .05 * vn(seed, t * 7)) + buzz * (*b)(r->b()) * c * c * c * c * (1 + .4 * vn(seed + 1, t * 11)); }; }; };

    // ---------------------------------------------------------------- 0-4 golden hour, alley
    Track& amb = track("amb_day", ALLEY, -9, [](double t) { return 1.7 * win(t, 0, 4.06, .25, .12); });
    bed(amb, 0, 4.2, -43, [](double t) { return 1 + .35 * vn(3, t * .45); }, noiseBed(420, .6, 1800, 11, .4, .3));                                          // sea air
    bed(amb, 0, 4.2, -50, [](double t) { return pow(.55 + .45 * sin(TAU * t / 5.3 - .6), 2); }, noiseBed(2400, .5, 7000, 12, .3, .2));                      // a far wave turning over
    for (int c = 0; c < 6; c++) { Rng r(300 + c); double rate = r.r(5.1, 6.3), pr = r.r(270, 360), ph = r.u(), a0 = r.r(0, 9), pan = (const double[]){-.75, .85, .30, -.35, .95, -.95}[c], k = r.r(.94, 1.07), next = 0; bool steady = c > 3; Buf y(S(4.2)); std::vector<Mode> m{Mode(3900 * k, .006, .5), Mode(4650 * k, .008, 1), Mode(5500 * k, .006, .7), Mode(7300 * k, .004, .25)}; Bq lp = bq(LP, c < 2 ? 9000 : 6000);   // Cicada orni: echemes about 6 per second of tymbal clicks near 4.6 kHz
        for (int i = 0; i < (int)y.size(); i++) { double t = (double)i / SR, u = t * rate * (1 + .02 * vn(c, t)) + ph; u -= floor(u); double e = steady ? .55 + .15 * vn(40 + c, t * 9) : sstep(0, .12, u) * (1 - sstep(.42, .60, u)); e *= .75 + .25 * vn(20 + c, t * .8 + a0); double x = 0; if (t >= next) { x = e * r.r(.5, 1); next = t + r.r(.75, 1.25) / pr / (steady ? 1.6 : 1); } double v = 0; for (auto& q : m) v += q(x); y[i] = lp(v); }
        place(amb, edges(normPeak(y), .05, .05), 0, (c < 2 ? -29 : -35) - (steady ? 3 : 0), pan, c < 2 ? .5 : 1.5); }
    for (int b = 0; b < 7; b++) { static const double at[] = {.15, .75, 1.35, 1.52, 2.35, 2.75, 3.05}; Rng r(500 + b); double len = r.r(.45, .85), f = r.r(.92, 1.08), tr = r.r(62, 84), ph = 0, p2 = 0; Buf y(S(len)); Rng q(b + 9); for (int i = 0; i < (int)y.size(); i++) { double u = (double)i / y.size(); p2 += TAU * tr * (1 + .25 * u) / SR; double fr = f * (b % 3 == 1 ? 6100 - 1900 * pow(u, 1.4) : 4700 + 1300 * pow(sin(PI * pow(u, .7)), .8) - 500 * u) * (1 + .085 * sin(p2) + .012 * vn(b, u * 60)); ph += TAU * fr / SR; double a = pow(sin(PI * pow(u, .8)), 1.2) * (.15 + .85 * pow(.5 + .5 * cos(p2 + .6), 2)) * (.7 + .3 * vn(b + 50, u * 14)); y[i] = a * (sin(ph) + .2 * sin(2 * ph) + .22 * q.b()); }   // swifts screaming past above the roofs
        Bq l = bq(LP, 5200, .6); run(y, l); double p = r.r(-.8, .8); placeMove(amb, normPeak(y), at[b], r.r(-40, -34), p, clamp(p + r.r(-.9, .9), -1, 1), 2.2); }
    Track& foot = track("steps_alley", ALLEY, -7, [](double) { return 1.05; });
    double st[] = {.55, 1.07, 1.59, 2.11, 2.63, 3.0}; for (int i = 0; i < 6; i++) place(foot, step(.9, i == 5 ? .30 : .45 + .06 * (i & 1), .55, i == 5 ? .18 : .05, 900 + i, i == 5 ? .16 : .125), st[i], (i == 5 ? -15 : -12.5) + ((i & 1) ? -1 : 0), -.38 + .075 * i + ((i & 1) ? .05 : -.05));
    { Buf y = step(1.1, .12, .25, .10, 951, .15); run(y, bq(LP, 1300)); place(foot, normPeak(y), 3.0 + 7 / 24.0 - .002, -18.5, -.34, 2.1); }                                     // the shadow's own step: 7 frames late, darker, further away, more alley than sole
    place(foot, cloth(.3, [](double t) { return sin(PI * t / .3); }, 1500, 40, 77), 2.98, -33, .1);

    // ---------------------------------------------------------------- 4-8 home
    Track& roomBed = track("amb_room", ROOM, -20, [](double t) { return win(t, 3.96, 8.05, .15, .15); });
    bed(roomBed, 3.9, 8.1, -49, [](double) { return 1; }, noiseBed(190, .6, 900, 21, .3, .2));
    bed(roomBed, 3.9, 8.1, -58, [](double) { return 1; }, hum(100, .1, 22));
    Track& home = track("foley_home", ROOM, -8);
    place(home, glass(2480, 31, .42), 5.2, -19, .36); place(home, glass(2230, 32, .46), 6.9, -20.5, -.33);
    place(home, cloth(.5, [](double t) { return sin(PI * t / .5); }, 1300, 30, 33), 4.75, -37, .3); place(home, cloth(.6, [](double t) { return sin(PI * t / .6); }, 1200, 30, 34), 6.45, -37, -.3);
    Track& oud1 = track("oud_home", STUDIO, -11);
    std::vector<Note> ph{{4.22, A_, .72, .60}, {4.84, Bq_, .52, .27, -151, .07}, {5.12, C_, .80, .80, 0, 0, 0, 9}, {5.88, A_, .60, .34, 151, .075}, {6.21, G_, .55, .85}, {6.52, F_, .58, .44}, {6.97, Eq_, .66, .47, 0, 0, 143, 5}, {7.47, D_, .62, 2.6, 0, 0, 0, 0, true},
        {4.215, D_ - 1200, .50, 2.6, 0, 0, 0, 0, true}, {5.875, G_ - 1200, .36, 1.5, 0, 0, 0, 0, true}, {7.462, D_ - 1200, .50, 2.6, 0, 0, 0, 0, true}};
    oud(oud1, ph, -10.5, 4000, .85, [](double t) { return 1 - sstep(7.98, 9.0, t); });
    Track& pad = track("pad_home", HALL, -6, [](double t) { return 1 - sstep(7.95, 8.8, t); });
    { Fn e1 = [](double t) { return .55 * win(t, 4.1, 6.15, 1.1, .6); }, e2 = [](double t) { return .55 * win(t, 5.7, 7.75, .6, .6); }, e3 = [](double t) { return .5 * win(t, 7.25, 8.7, .5, 1.1); }; uint32_t s = 60;
      for (double c : {-1200., -498., 0., 702.}) section(pad, hold(cents(D3, c)), e1, 4.1, 6.2, c > 500 ? -31 : -27, 4, 0, .75, 260, 700, 8, c < 100, s++);
      for (double c : {-702., 0., 498., 792.}) section(pad, hold(cents(D3, c)), e2, 5.7, 7.8, c > 400 ? -31 : -27, 4, 0, .75, 260, 700, 8, c < 100, s++);
      for (double c : {-1200., -498., 0., 702.}) section(pad, hold(cents(D3, c)), e3, 7.25, 8.8, c > 500 ? -32 : -28, 4, 0, .75, 260, 700, 8, c < 100, s++); }

    // ---------------------------------------------------------------- 8-13.5 night: life, then the drop
    Track& night = track("amb_night", OPEN, -8, [](double t) { return 1.7 * win(t, 7.93, 9.62, .2, .20) + .02 * win(t, 9.3, 13.5, .3, .1); });
    bed(night, 7.9, 13.6, -47, [](double) { return 1; }, noiseBed(260, .6, 900, 41, .3, .25));
    for (int c = 0; c < 6; c++) { Rng r(700 + c); bool tree = c >= 4; double f = tree ? r.r(2750, 3050) : r.r(4250, 4900), pr = tree ? 42 : r.r(27, 32), cr = r.r(1.9, 2.6), off = r.u(), ph = 0; Buf y(S(5.6)); for (int i = 0; i < (int)y.size(); i++) { double t = (double)i / SR, u = t * (tree ? 1.05 : cr) + off, k = floor(u); u -= k; double dur = tree ? .62 : 3.0 / pr * cr + .1 * hash(c, (int64_t)k), e = u < dur ? 1 : 0, s = u / (tree ? 1.05 : cr) * pr; s -= floor(s); e *= s < .62 ? pow(sin(PI * s / .62), 1.3) : 0; e *= tree ? sin(PI * clamp(u / dur)) : .8 + .2 * hash(c + 9, (int64_t)k); ph += TAU * f * (1 - .018 * s) / SR; y[i] = e * (sin(ph) + .05 * sin(2 * ph)); }   // field crickets in threes, tree crickets in slow trills
        run(y, bq(LP, 7000)); place(night, edges(y, .02, .02), 7.95, (tree ? -36 : -32) - 2.2 * (c % 3), (c % 2 ? 1 : -1) * r.r(.35, .95), 1.2); }
    for (int b = 0; b < 3; b++) { static const double at[] = {8.42, 8.68, 9.13}; Rng r(800 + b); int n = S(.20); Buf y(n); double ph = 0; Svf f1, f2, f3; f1.set(620, 4); f2.set(1150, 5); f3.set(2300, 4); for (int i = 0; i < n; i++) { double u = (double)i / n, f = (330 + 190 * sin(PI * pow(u, .6))) * (1 + .03 * r.b()); ph += f / SR; ph -= floor(ph); double s = (2 * ph - 1) + .5 * r.b(); f1.in(s); f2.in(s); f3.in(s); y[i] = pow(clamp(u / .08), 1.5) * pow(1 - u, 1.6) * (f1.bp + .8 * f2.bp + .3 * f3.bp); }
        run(y, bq(LP, 1500)); run(y, bq(HP, 260)); place(night, edges(normPeak(y), .004, .02), at[b], -29 - (b == 1 ? 2 : 0), .72, .9); }
    Track& lamp = track("lamp", ALLEY, -14);
    bed(lamp, 7.9, 13.6, -44, [](double t) { return win(t, 7.93, 9.62, .2, .2) + .10 * win(t, 9.4, 13.49, .25, .1); }, hum(100, .5, 51));
    Track& solo = track("bow_solo", HALL, -9, [](double t) { return 1 - sstep(13.46, 13.50, t) * .75 - .25 * sstep(13.5, 14.4, t); });
    { Fn e = [](double t) { double u = clamp((t - 9.7) / 3.78); return (.05 * sstep(0, .08, u) + .95 * pow(u, 1.9)) * (1 - sstep(13.47, 13.5, t)); }; Fn f = [](double t) { return cents(D3 / 2, 9 * vn(91, t * .8) - 14 * sstep(12.3, 13.4, t)); };
      Buf x = bowed({f, e, 9.7, 13.52, 170, 2100, 0, .16, true}, 92); place(solo, normPeak(x), 9.7, -13, 0); Buf y = bowed({[f](double t) { return f(t) / 2; }, e, 9.7, 13.52, 120, 300, 0, .02, true}, 93); place(solo, normPeak(y), 9.7, -19, 0, .4);
      Buf z = bowed({[f](double t) { return f(t) * 6.01; }, [](double t) { return .5 * pow(clamp((t - 11.6) / 1.88), 2.2); }, 11.6, 13.52, 500, 3500, 6, .30, false}, 94); place(solo, normPeak(z), 11.6, -29, .25, 2); }
    Track& skin = track("skin_touch", ROOM, -13);
    { Buf y = boom(92, 50, .03, .10, .6, 95, .55); Rng r(96); Svf s; s.set(620, .8); for (int i = 0; i < S(.10); i++) { double t = (double)i / SR; s.in(r.b()); y[i] += .22 * s.bp * exp(-t / .016) * (1 - exp(-t / .002)); } place(skin, normPeak(y), 11.5, -15, 0); }

    // ---------------------------------------------------------------- 13.5-20 the room empties: four layers, one leaves at every cut
    auto until = [](double c, double f = .012) { return Fn([=](double t) { return t < 13.4 ? 0.0 : 1 - sstep(c - f * .5, c + f * .5, t); }); };
    Track& tick = track("lay4_ticks", ROOM, -10, until(15.0)); for (int i = 0; i < 12; i++) { Rng r(1100 + i); int n = S(.18); Buf y(n); std::vector<Mode> m{Mode(5200, .10, .5), Mode(6900, .12, .7), Mode(8300, .09, .6), Mode(9700, .07, .4)}; for (int i2 = 0; i2 < n; i2++) { double t = (double)i2 / SR, e = r.b() * exp(-t / .010) * (1 - exp(-t / .0008)); double v = 0; for (auto& q : m) v += q(e); y[i2] = v; }   // riqq jingles, finger strokes
        place(tick, edges(normPeak(y), .0005, .05), 13.5 + .125 * i, (i % 4 == 0 ? -27 : i % 2 == 0 ? -31 : -36), .45); }
    Fn trem = [](double t) { return .8 * win(t, 13.5, 15.2, .25, .1) * (.6 + .4 * fabs(sin(PI * 8 * t))); }; section(tick, hold(cents(D3, 2400)), trem, 13.5, 15.1, -33, 4, -.3, .5, 900, 2600, 10, false, 111); section(tick, hold(cents(D3, 1902)), trem, 13.5, 15.1, -33, 4, -.3, .5, 900, 2600, 10, false, 112);
    Track& oud2 = track("lay3_oud", STUDIO, -13, until(16.0, .016));
    { double q[] = {A_, Bq_, C_, A_, G_, F_, Eq_, F_, G_, A_}; std::vector<Note> v; for (int i = 0; i < 10; i++) v.push_back({13.5 + .25 * i, q[i], i % 4 == 0 ? .72 : i == 2 ? .7 : .5, i == 9 ? 1. : .235}); for (double t : {13.5, 14.5, 15.5}) v.push_back({t - .004, D_ - 1200, .5, 1.1, 0, 0, 0, 0, true}); oud(oud2, v, -11.5, 5000, .9); }
    Track& ost = track("lay2_bow", STUDIO, -12, until(17.0)); { Fn e = [](double t) { double u = (t - 13.5) / .25; int k = (int)floor(u); u -= k; double a = k % 4 == 0 ? .95 : k % 2 == 0 ? .7 : .52; return t < 13.5 ? 0. : a * sstep(0, .12, u) * (1 - .55 * u) * (1 - sstep(.88, 1, u)); }; Fn f = [](double t) { return cents(D3 / 2, t < 14.5 ? 0 : t < 15.5 ? -204 : t < 16 ? 0 : -408); };
      section(ost, f, e, 13.5, 17.1, -19.5, 3, -.1, .35, 260, 1500, 4, true, 121); section(ost, [f](double t) { return f(t) * 1.5; }, e, 13.5, 17.1, -24.5, 3, .25, .35, 260, 1300, 4, true, 122); }
    Track& pulse = track("lay1_pulse", STUDIO, -14, until(18.5, .02)); for (int i = 0; i < 10; i++) { place(pulse, bendir(i % 2 ? .45 : .75, .08, 1200 + i, .35), 13.5 + .5 * i, i % 2 ? -18 : i == 3 || i == 5 || i == 7 ? -19 : -15.5, 0); if (i % 2 == 0) place(pulse, bendir(.35, .3, 1240 + i, .4), 13.5 + .5 * i + .375, -25, .15); }
    Track& cuts = track("cut_hits", HALL, -15, [](double t) { return 1 - .9 * sstep(18.9, 20.6, t); }); { double c[] = {15, 16, 17, 18.5}; for (int i = 0; i < 4; i++) place(cuts, boom(112 - 5 * i, 49 - 1.5 * i, .05, .17 + .03 * i, 1.2, 1300 + i, .8), c[i], -14 + .4 * i, 0); }
    Track& hum2 = track("lamp_room", ROOM, -16, [](double t) { return win(t, 13.45, 20.1, .1, .15); }); bed(hum2, 13.4, 20.2, -42, [](double t) { return mix(.5, 1.05, sstep(18.5, 18.8, t)); }, hum(100, .45, 131)); bed(hum2, 13.4, 20.2, -56, [](double) { return 1; }, noiseBed(170, .6, 700, 132, .3, .2));
    Track& slide = track("glass_slide", ROOM, -9);
    { int n = S(1.05); Buf y(n), ex(n); Rng r(141); double ph = 0; Fn sp = [](double t) { return pow(sin(PI * clamp(pow(t / .9, .8))), .8) * (.8 + .25 * vn(142, t * 9)); }; Svf hs; hs.set(1700, .6); for (int i = 0; i < n; i++) { double t = (double)i / SR, v = t < .9 ? std::max(0.0, sp(t)) : 0; ph += (90 + 210 * v) * (1 + .5 * vn(143, t * 70)) / SR; double e = 0; if (ph >= 1) ph -= 1, e = r.r(.4, 1) * v; hs.in(r.b()); ex[i] = e + .10 * v * hs.lp; y[i] = .022 * v * hs.bp; }
      ex[S(.905)] += 2.2; ex[S(.928)] += .7; Buf w = ringModes(ex, {Mode(150, .05, .7), Mode(262, .045, .7), Mode(410, .04, .6), Mode(655, .03, .5), Mode(980, .025, .35), Mode(1920, .07, .10), Mode(2950, .06, .08), Mode(4400, .05, .05)}); for (int i = 0; i < n; i++) y[i] = y[i] * 3 + w[i]; placeMove(slide, edges(normPeak(y), .01, .05), 18.7, -15.5, .30, -.12); }

    // ---------------------------------------------------------------- 20-25 outside again, alone
    Track& wind = track("wind", ALLEY, -12, [](double t) { return win(t, 19.95, 29.6, .5, .35); });
    bed(wind, 19.9, 29.7, -33, [](double t) { return (.62 + .38 * vn(151, t * .55)) * mix(1, .55, sstep(24.8, 25.6, t)); }, [](int ch) -> Fn { auto r = std::make_shared<Rng>(160 + ch); auto p = std::make_shared<Pink>(); auto a = std::make_shared<Svf>(), b = std::make_shared<Svf>(), c = std::make_shared<Svf>(); int* k = new int(0); return [=](double t) { if (!((*k)++ & 31)) { double g = vn(152, t * .55 + ch * .12); a->set(190 * (1 + .4 * g), 1.3); b->set(400 * (1 + .45 * vn(153, t * .8 + ch * .2)), 4.5); c->set(880 * (1 + .35 * vn(154, t * .7 + ch * .25)), 6); } double w = (*p)(r->b()); a->in(w); b->in(w); c->in(w); return a->lp * .9 + b->bp * .30 * (1 + .8 * vn(155, t * .7)) + c->bp * .12 * (1 + vn(156, t * .9)); }; });
    Track& body = track("breath", ROOM, -17);
    place(body, breath(.95, true, .25, 171), 20.55, -27, -.05); place(body, breath(1.25, false, .30, 172), 21.95, -26, -.05); place(body, breath(.7, true, .45, 173), 23.35, -27, -.05); place(body, breath(.95, false, .45, 174), 24.05, -25.5, -.05);
    Track& phone = track("phone", ALLEY, -10);
    { int n = S(.95); Buf m(n), ex(n); Rng r(181); double pf = 0; for (int i = 0; i < n; i++) { double t = (double)i / SR, a = (1 - exp(-t / .035)) * (1 - sstep(.70, .84, t)), f = 168 * (.45 + .55 * a); double o = pf; pf += f / SR; double w = TAU * pf; m[i] = a * a * (sin(w) + .5 * sin(2 * w + .5) + .28 * sin(3 * w + 1) + .12 * sin(5 * w)); if (floor(pf + .06 * vn(182, t * 90)) != floor(o + .06 * vn(182, (t - 1.0 / SR) * 90))) { double q = r.r(.35, 1) * a * a; for (int j = 0; j < 9 && i + j < n; j++) ex[i + j] += q * pow(sin(PI * (j + .5) / 9), 2) * .3; } }                // eccentric motor, and the case chattering on the stone once per turn
      Buf c = ringModes(ex, {Mode(610, .012, .8), Mode(1240, .010, 1), Mode(2150, .009, .9), Mode(3300, .007, .6), Mode(5100, .005, .35)}); for (int i = 0; i < n; i++) m[i] = m[i] * .55 + c[i] * .8; place(phone, edges(normPeak(m), .003, .08), 21.5, -17.5, .28); }
    Track& sub = track("sub", HALL, -18, [](double t) { return 1 - sstep(24.6, 25.3, t); });
    { int n = S(4.2); Buf y(n); double p = 0; for (int i = 0; i < n; i++) { double t = (double)i / SR; p += TAU * cents(D3 / 4, 6 * vn(191, t)) / SR; y[i] = (sin(p) + .42 * sin(2 * p + .3) + .13 * sin(3 * p) + .05 * sin(4 * p)) * sstep(0, 1.1, t) * (1 - sstep(1.9, 4.1, t)); } place(sub, normPeak(y), 21.55, -21.5, 0); }

    // ---------------------------------------------------------------- 25-29.5 she carries him
    Track& haul = track("steps_haul", ALLEY, -8);
    { struct Q { double t, w, h, g, d, dB; }; Q q[] = {{25.4, 1.5, .40, .7, .40, -10}, {26.3, 1.5, .38, .8, .5, -9.5}, {27.2, 1.6, .42, .8, .5, -9}, {27.5, 1.2, .55, 1.1, 1.3, -9}, {27.68, 1.3, .35, .9, .8, -12}, {28.2, 1.7, .40, .9, .6, -9}, {29.0, 1.5, .32, .7, .55, -12}}; int i = 0; for (auto& s : q) { place(haul, step(s.w, s.h, s.g, s.d, 1500 + i, .16), s.t, s.dB, -.15 + .05 * i); i++; } }
    { static const double hits[] = {25.4, 26.3, 27.2, 27.5, 28.2, 29.0}; Fn e = [](double t) { t += 25; double v = .16; for (double h : hits) { double u = t - h - .22; v += .75 * exp(-pow(u / (u < 0 ? .13 : .24), 2)); } return v * win(t, 25, 29.55, .2, .3); }; placeMove(haul, cloth(4.6, e, 1050, 60, 1600), 25, -20.5, -.35, .15); Buf y = cloth(4.6, e, 420, 90, 1601); placeMove(haul, y, 25, -23, -.4, .1); }
    place(body, breath(.55, false, .2, 175), 25.75, -29, -.1); place(body, breath(.5, true, .2, 176), 26.75, -30, -.1); place(body, breath(.55, false, .3, 177), 27.72, -26, -.1); place(body, breath(.6, true, .4, 178), 28.62, -26, -.1);
    Track& rise = track("strings_rise", HALL, -9); uint32_t s = 200;
    auto chord = [&](Track& k, std::initializer_list<double> cs, double a, double b, double in, double out, Fn lev, double dB, double dark, double open) { for (double c : cs) { Fn e = [=](double t) { return lev(t) * win(t, a, b, in, out); }; section(k, hold(cents(D3, c)), e, a, b + .02, dB - (c > 600 ? 3 : 0) + (c < -900 ? 2 : 0), c < -900 ? 3 : 5, c < -900 ? 0 : hash(s, 1) * .3, c < -900 ? .3 : .7, dark, open, 11, c < 100, s); s++; } };
    { Fn lv = [](double t) { return .22 + .78 * pow(clamp((t - 25) / 3.45), 1.5); };
      chord(rise, {-1200, -498, 0, 294}, 25.0, 26.42, .55, .16, lv, -20, 280, 2300); chord(rise, {-1404, -702, 0, 498}, 26.28, 27.32, .14, .16, lv, -20, 280, 2300); chord(rise, {-1608, -906, 0, 294, 702}, 27.18, 28.50, .14, .10, lv, -20, 280, 2300);
      Fn top = [](double t) { return cents(D3 * 2, mix(mix(mix(-498, -204, sstep(26.24, 26.36, t)), 0, sstep(27.12, 27.26, t)), 294, sstep(27.80, 27.98, t))); }; section(rise, top, [lv](double t) { return lv(t) * win(t, 25.6, 28.50, .7, .10); }, 25.6, 28.64, -19.5, 6, .15, .6, 400, 3200, 15, false, 299); }
    Track& drum = track("bendir", STUDIO, -11);
    { struct Q { double t, v, e, dB; }; std::vector<Q> q{{25.4, .7, .05, -15}, {25.85, .45, .8, -20}, {26.075, .5, .7, -18}, {26.3, .8, .05, -13}, {26.75, .5, .8, -18}, {26.8625, .4, .9, -21}, {26.975, .6, .7, -16}, {27.2, .95, .05, -11}, {27.425, .55, .8, -17}, {27.65, .8, .15, -13.5}, {27.7625, .5, .9, -19}, {27.875, .7, .7, -17}};
      for (int i = 0; i < 9; i++) { double u = i / 9.0; q.push_back({28.0 + .5 * u + .0, .45 + .4 * u, .75 - .3 * u, -19 + 6.5 * u - (i & 1 ? 2 : 0)}); } q.push_back({28.5, 1, .06, -11}); int i = 0; for (auto& d : q) place(drum, bendir(d.v, d.e, 1700 + i++), d.t + .004 * hash(17, (int64_t)(d.t * 1000)), d.dB + .5, d.e > .5 ? .22 : .08); }
    { Buf y = boom(90, 46, .06, .30, 1.6, 1390, .35); place(drum, y, 28.5, -15, 0); }

    // ---------------------------------------------------------------- 29.5-34 inside. No music.
    Track& in = track("amb_inside", ROOM, -20, [](double t) { return win(t, 29.42, 34.6, .3, .9); }); bed(in, 29.4, 34.7, -52, [](double) { return 1; }, noiseBed(200, .6, 900, 211, .3, .2));
    Track& ins = track("foley_inside", ROOM, -7, [](double) { return 1.6; });
    place(ins, breath(.95, true, .70, 221), 29.72, -23.5, .05); place(ins, breath(1.15, false, .62, 222), 30.82, -22, .05); place(ins, breath(.42, true, .55, 223), 32.18, -25, .05); place(ins, breath(.30, true, .5, 224), 32.58, -26, .05);
    place(ins, cloth(1.0, [](double t) { return pow(sin(PI * t), 2) * (.6 + .4 * sin(9 * t)); }, 1250, 45, 231), 30.15, -28, -.2); place(ins, cloth(.8, [](double t) { return pow(sin(PI * t / .8), 2); }, 1150, 45, 232), 31.75, -28, .05);
    place(ins, step(1.1, .22, .22, .22, 241, .15), 30.5, -18, -.25); place(ins, step(1.1, .20, .20, .25, 242, .15), 32.0, -18.5, .02);
    { int n = S(.98); Buf ex(n); Rng r(251); double p = 0; for (int i = 0; i < n; i++) { double t = (double)i / SR; if (t > .78) break; double rate = 46 + 62 * sstep(.05, .30, t) - 48 * sstep(.34, .46, t) + 95 * sstep(.5, .72, t), a = win(t, .0, .33, .06, .08) * .65 + win(t, .40, .78, .05, .16); p += rate * (1 + .22 * vn(252, t * 60)) / SR; if (p >= 1) { p -= 1; int m = 14 + (int)(r.u() * 8); double g = a * r.r(.55, 1); for (int j = 0; j < m; j++) if (i + j < n) ex[i + j] += g * sin(PI * j / m) * sin(PI * j / m) / m; } }      // old hinge: stick-slip at 45-160 Hz, ringing in the planks
      Buf y = ringModes(ex, {Mode(228, .06, .5), Mode(395, .055, .7), Mode(610, .05, .9), Mode(905, .04, 1), Mode(1320, .032, .9), Mode(1870, .024, .7), Mode(2650, .018, .45), Mode(3700, .012, .25)}); run(y, bq(LP, 4200)); placeMove(ins, edges(normPeak(y), .01, .05), 33.17, -20.5, .15, .32);
      Buf x(S(.7)); auto hit = [&](double t, double a, int m) { int o = S(t); for (int j = 0; j < m; j++) x[o + j] += a * pow(sin(PI * (j + .5) / m), 2) * 8 / m; }; hit(.004, .9, 60); hit(.012, .30, 9); hit(.074, .42, 7); hit(.092, .16, 8);
      Buf z = ringModes(x, {Mode(88, .13, 1.1), Mode(147, .10, 1), Mode(236, .07, .7), Mode(405, .05, .5), Mode(1010, .05, .16), Mode(1830, .11, .12), Mode(2960, .10, .10), Mode(4350, .07, .06)}); place(ins, edges(normPeak(z), .0008, .2), 33.0, -15, .30); }

    // ---------------------------------------------------------------- 34-40 the phrase comes back, and does not finish
    Track& oud3 = track("oud_return", HALL, -9.5);
    std::vector<Note> pr{{34.45, A_, .62, .80}, {35.27, Bq_, .44, .42, -151, .10}, {35.70, C_, .70, 1.05, 0, 0, 0, 11}, {36.68, A_, .50, .50, 151, .10}, {37.16, G_, .47, 1.1}, {37.66, F_, .48, .62}, {38.28, Eq_, .54, 2.6, 0, 0, 143, 6}, {34.443, -408, .34, 2.1}, {36.675, G_ - 1200, .34, 2.4, 0, 0, 0, 0, true}};
    oud(oud3, pr, -13, 6000, .72);
    Track& warm = track("strings_warm", HALL, -7);
    { Fn lv = [](double t) { return .30 + .28 * sstep(34.2, 36.2, t) - .18 * sstep(37.6, 39.3, t); }; chord(warm, {-1608, -906, 0, 294}, 34.05, 36.95, 1.2, .55, lv, -25, 260, 1300); chord(warm, {-702, 0, 498, 792}, 36.45, 38.5, .55, .75, lv, -26, 260, 1200); chord(warm, {-702, 498, 1698}, 37.8, 39.75, .6, 1.3, lv, -26.5, 260, 1000); }

    // ================================================================ MIX
    St mixb; std::string stem = argc > 2 ? argv[2] : "";
    auto write = [](const std::string& f, const St& s) { FILE* o = fopen(f.c_str(), "wb"); if (!o) { perror(f.c_str()); exit(1); } auto u4 = [&](uint32_t v) { fwrite(&v, 4, 1, o); }; auto u2 = [&](uint16_t v) { fwrite(&v, 2, 1, o); }; uint32_t n = s.l.size() * 6; fwrite("RIFF", 1, 4, o); u4(36 + n); fwrite("WAVEfmt ", 1, 8, o); u4(16); u2(1); u2(2); u4(SR); u4(SR * 6); u2(6); u2(24); fwrite("data", 1, 4, o); u4(n);
        std::vector<uint8_t> b(n); for (size_t i = 0; i < s.l.size(); i++) for (int c = 0; c < 2; c++) { int v = (int)std::lround(clamp(c ? s.r[i] : s.l[i], -1, 1) * 8388607); b[i * 6 + c * 3] = v; b[i * 6 + c * 3 + 1] = v >> 8; b[i * 6 + c * 3 + 2] = v >> 16; } fwrite(b.data(), 1, n, o); fclose(o); };
    std::vector<St> outs(tracks.size());
    #pragma omp parallel for schedule(dynamic)
    for (size_t k = 0; k < tracks.size(); k++) { Track& t = *tracks[k]; St w = reverb(t.send, *t.sp); St& o = outs[k]; for (int i = 0; i < N; i++) { double p = t.post((double)i / SR); o.l[i] = (t.dry.l[i] + w.l[i] * t.wet) * p; o.r[i] = (t.dry.r[i] + w.r[i] * t.wet) * p; } }
    for (size_t k = 0; k < tracks.size(); k++) { if (!stem.empty()) { write(stem + "/" + tracks[k]->name + ".wav", outs[k]); St d = tracks[k]->dry; write(stem + "/dry_" + tracks[k]->name + ".wav", d); } for (int i = 0; i < N; i++) mixb.l[i] += outs[k].l[i], mixb.r[i] += outs[k].r[i]; }
    for (Buf* b : {&mixb.l, &mixb.r}) { run(*b, bq(HP, 24, .6)); run(*b, bq(LS, 120, .7, -1.5)); run(*b, bq(HS, 9000, .7, 1.5)); }
    for (int i = 0; i < N; i++) { double t = (double)i / SR, f = sstep(0, .06, t) * pow(cos(PI / 2 * clamp((t - 39.4) / .595)), 1.5); mixb.l[i] *= f; mixb.r[i] *= f; }
    // BS.1770 loudness -> gain, then a look-ahead true-peak limiter; repeated so the limited result lands on target
    auto lufs = [](const St& s) { std::vector<double> bl; Buf e(N); for (const Buf* b : {&s.l, &s.r}) { Bq p, q; p.b0 = 1.53512485958697, p.b1 = -2.69169618940638, p.b2 = 1.19839281085285, p.a1 = -1.69065929318241, p.a2 = .73248077421585; q.b0 = 1, q.b1 = -2, q.b2 = 1, q.a1 = -1.99004745483398, q.a2 = .99007225036621; for (int i = 0; i < N; i++) { double v = q(p((*b)[i])); e[i] += v * v; } }
        for (int i = 0; i + 19200 <= N; i += 4800) { double a = 0; for (int j = 0; j < 19200; j++) a += e[i + j]; bl.push_back(a / 19200); } auto g = [&](double th) { double a = 0; int n = 0; for (double v : bl) if (v > th) a += v, n++; return n ? a / n : 1e-12; }; double a = g(pow(10, (-70 + .691) / 10)); return -.691 + 10 * log10(g(a * .1)); };
    double where = 0; int over = 0; auto limit = [&](const St& s, double ceil, double& most) { Buf need(N, 1); constexpr int T = 12; double h[4][2 * T]; for (int p = 0; p < 4; p++) for (int k = 0; k < 2 * T; k++) { double x = k - T + 1 - p / 4.0, w = .5 + .5 * cos(PI * x / (T + 1)); h[p][k] = fabs(x) < 1e-9 ? 1 : sin(PI * x) / (PI * x) * w; }
        for (int i = T; i < N - T; i++) { double pk = 0; for (const Buf* b : {&s.l, &s.r}) for (int p = 0; p < 4; p++) { double v = 0; for (int k = 0; k < 2 * T; k++) v += h[p][k] * (*b)[i + k - T + 1]; pk = std::max(pk, fabs(v)); } if (pk > ceil) need[i] = ceil / pk; }
        constexpr int W = 240; Buf mn(N); for (int i = 0; i < N; i++) { double m = 1; for (int j = std::max(0, i - W); j <= std::min(N - 1, i + W); j++) m = std::min(m, need[j]); mn[i] = m; } double g = 1, rel = exp(-1 / (.12 * SR)); for (int i = 0; i < N; i++) { g = mn[i] < g ? mn[i] : 1 - (1 - g) * rel; g = std::min(g, mn[i]); mn[i] = g; }
        St o; Buf c(N + 1); for (int i = 0; i < N; i++) c[i + 1] = c[i] + mn[i]; most = 1; over = 0; for (int i = 0; i < N; i++) { int a = std::max(0, i - W / 2), b = std::min(N, i + W / 2 + 1); double v = (c[b] - c[a]) / (b - a); if (v < most) most = v, where = (double)i / SR;
            over += v < .708; o.l[i] = s.l[i] * v; o.r[i] = s.r[i] * v; } return o; };
    double gain = 1, L = 0, most = 1; St out; for (int it = 0; it < 4; it++) { St x = mixb; for (int i = 0; i < N; i++) x.l[i] *= gain, x.r[i] *= gain; out = limit(x, db(-1.6), most); L = lufs(out); gain *= db(clamp(-16 - L, -12, 12)); if (fabs(-16 - L) < .05) break; }
    write(argv[1], out); printf("%s  40.0 s  %.2f LUFS  mix gain %+.1f dB  deepest limiting %.1f dB at %.2f s, over 3 dB for %.2f s in total\n", argv[1], L, 20 * log10(gain), 20 * log10(most), where, (double)over / SR);
}
