// Discrete-element simulation of ~100k beads. Verlet neighbour lists over a sorted uniform grid.
#include "common.h"
#include <omp.h>
int main(int argc, char** argv) {
    std::string out = argc > 1 ? argv[1] : ".";
    const float G = 190, DT = 1.f / 1500, KN = 275000, CN = 150, SKIN = 0.7f, CELL = 2 + SKIN;
    std::vector<V3> p, v;
    // Concentric Fibonacci shells: sunflower spirals on the surface.
    for (int s = 0;; s++) {
        float R = BALL_R - s * 2.02f; if (R < 1.2f) break;
        int n = int(4 * M_PI * R * R / 5.3f);       // Fibonacci min spacing = 0.872 sqrt(area) >= 2, so nothing overlaps
        float tw = s * 1.7f;
        for (int i = 0; i < n; i++) {
            float y = 1 - 2 * (i + .5f) / n, r = std::sqrt(1 - y * y);
            double a = i * 2.399963229728653 + tw;
            p.push_back({R * r * float(cos(a)), R * y, R * r * float(sin(a))});
        }
    }
    const int N = p.size();
    std::vector<V3> home = p, acc(N), ref(N), p2(N), v2(N);
    v.assign(N, {});
    std::vector<int> id(N), id2(N), cellOf(N), cnt(N), order(N);
    const int MAXN = 28;
    std::vector<int> nb(size_t(N) * MAXN);
    for (int i = 0; i < N; i++) id[i] = i;
    const float Y0 = -30;
    const int NX = int(2 * HX / CELL) + 3, NZ = int(2 * HZ / CELL) + 3, NY = int(300 / CELL) + 2;
    std::vector<int> start(size_t(NX) * NY * NZ + 1);
    printf("beads %d\n", N);
    auto cell = [&](V3 q, int& cx, int& cy, int& cz) {
        cx = std::clamp(int((q.x + HX) / CELL) + 1, 0, NX - 1);
        cy = std::clamp(int((q.y - Y0) / CELL), 0, NY - 1);
        cz = std::clamp(int((q.z + HZ) / CELL) + 1, 0, NZ - 1);
    };
    auto rebuild = [&] {
        std::fill(start.begin(), start.end(), 0);
        for (int i = 0; i < N; i++) { int a, b, c; cell(p[i], a, b, c); start[(cellOf[i] = (c * NX + a) * NY + b) + 1]++; }
        for (size_t c = 1; c < start.size(); c++) start[c] += start[c - 1];
        for (int i = 0; i < N; i++) order[i] = 0;
        std::vector<int>& cur = order; (void)cur;
        static std::vector<int> pos; pos.assign(start.begin(), start.end() - 1);
        for (int i = 0; i < N; i++) { int j = pos[cellOf[i]]++; p2[j] = p[i]; v2[j] = v[i]; id2[j] = id[i]; }
        p.swap(p2); v.swap(v2); id.swap(id2);
        ref = p;
        #pragma omp parallel for schedule(dynamic, 512)
        for (int i = 0; i < N; i++) {
            int a, b, c, n = 0; cell(p[i], a, b, c);
            if (p[i].y > Y0 + 1)
            for (int z = std::max(0, c - 1); z <= std::min(NZ - 1, c + 1); z++)
            for (int x = std::max(0, a - 1); x <= std::min(NX - 1, a + 1); x++) {
                int base = (z * NX + x) * NY;
                for (int j = start[base + std::max(0, b - 1)]; j < start[base + std::min(NY - 1, b + 1) + 1]; j++) {
                    if (j == i) continue;
                    V3 d = p[j] - p[i];
                    if (dot(d, d) < CELL * CELL && n < MAXN) nb[size_t(i) * MAXN + n++] = j;
                }
            }
            cnt[i] = n;
        }
    };
    FILE* fp = fopen((out + "/beads.bin").c_str(), "wb");
    FILE* fe = fopen((out + "/impacts.bin").c_str(), "wb");   // film time, x, strength  -> drives the sound
    fwrite(&N, 4, 1, fp);
    std::vector<V3> dump(N);
    auto write = [&] { for (int i = 0; i < N; i++) dump[id[i]] = p[i]; fwrite(dump.data(), 12, N, fp); };
    bool released = false; uint32_t rng = 1;
    for (int f = 0; f < FRAMES; f++) {
        float ft = float(f) / FPS;
        if (ft < T_RELEASE) {
            for (int k = 0; k < 2; k++) {
                float a = 0.55f * (ft + k * 0.5f / FPS - T_RELEASE), c = cos(a), s = sin(a);
                for (int i = 0; i < N; i++) p[i] = {home[i].x * c + home[i].z * s, home[i].y + BALL_Y, -home[i].x * s + home[i].z * c};
                write();
            }
            continue;
        }
        if (!released) {
            released = true;
            for (int i = 0; i < N; i++) {
                p[i] = home[i] + V3{0, BALL_Y, 0};
                v[i] = {0.55f * home[i].z, 0, -0.55f * home[i].x};
                for (float* q : {&v[i].x, &v[i].y, &v[i].z}) *q += (hashf(rng++) - .5f) * 0.6f;
            }
            rebuild();
        }
        float ts = timeScale(ft + .5f / FPS);
        int ns = std::max(2, int(std::ceil(ts / FPS / DT / 2)) * 2);
        float dt = ts / FPS / ns;
        for (int s = 0; s < ns; s++) {
            if (s == 0) write();
            if (s == ns / 2) write();                         // shutter closes at 180 degrees
            float t = ft + float(s) / ns / FPS, hole = holeRadius(t);
            float drag = 0.05f + 5.0f * smooth(7.6f, 9.6f, t) * (t < T_OPEN - .1f);
            float vort = smooth(T_OPEN + .05f, T_OPEN + 1.0f, t);
            float md = 0;
            #pragma omp parallel for reduction(max : md) schedule(static)
            for (int i = 0; i < N; i++) { V3 d = p[i] - ref[i]; md = std::max(md, p[i].y < Y0 ? 0.f : dot(d, d)); }
            if (md > SKIN * SKIN * .25f * .8f) rebuild();
            double eL = 0, eR = 0;
            static std::vector<float> ev[64];
            #pragma omp parallel for schedule(static) reduction(+ : eL, eR)
            for (int i = 0; i < N; i++) {
                V3 P = p[i], W = v[i], a{0, -G, 0};
                auto hit = [&](V3 n, float depth, V3 vr, float ct, float kd) {   // n points towards bead i
                    float vn = dot(vr, n);
                    float fn = std::max(0.f, KN * kd * depth - CN * kd * vn);
                    a += n * fn - (vr - n * vn) * ct;
                    if (vn < -4 && depth < -vn * dt * 1.02f) {
                        float e = vn * vn; (P.x < 0 ? eL : eR) += e;
                        uint32_t h = hash32(i * 7919u + s * 104729u + f * 1299709u);
                        if ((h & 255) < 3) { auto& q = ev[omp_get_thread_num()]; q.push_back(t); q.push_back(P.x / HX); q.push_back(-vn); }
                    }
                };
                const int* L = &nb[size_t(i) * MAXN];
                for (int k = 0; k < cnt[i]; k++) {
                    int j = L[k]; V3 d = P - p[j]; float d2 = dot(d, d);
                    if (d2 < 4 && d2 > 1e-8f) { float l = std::sqrt(d2); hit(d * (1 / l), 2 - l, W - v[j], 6, 1); }
                }
                float dx = P.x, dz = P.z - EYE_CZ, r = std::sqrt(dx * dx + dz * dz);
                if (hole <= 0 || r >= hole) { if (P.y < 1 && P.y > -3) hit({0, 1, 0}, 1 - P.y, W, 2.5f, 1.6f); }
                else if (P.y > 0) {
                    V3 q{P.x - dx / std::max(r, 1e-3f) * hole, P.y, P.z - (EYE_CZ + dz / std::max(r, 1e-3f) * hole)};
                    float l = len(q); if (l < 1 && l > 1e-4f) hit(q * (1 / l), 1 - l, W, 1, 1);
                } else if (r > hole - 1) hit({-dx / r, 0, -dz / r}, std::min(1.f, r - hole + 1), W, 1, 1);
                if (P.y > -3) {
                    if (P.x < -HX + 1) hit({1, 0, 0}, 1 - HX - P.x, W, 1, 1.5f);
                    if (P.x > HX - 1) hit({-1, 0, 0}, P.x - HX + 1, W, 1, 1.5f);
                    if (P.z < -HZ + 1) hit({0, 0, 1}, 1 - HZ - P.z, W, 1, 1.5f);
                    if (P.z > HZ - 1) hit({0, 0, -1}, P.z - HZ + 1, W, 1, 1.5f);
                }
                if (vort > 0 && r > 1) {                        // whirlpool into the pupil
                    float fall = vort * smooth(330, 40, r) , in = 150 * fall, tg = 120 * fall * smooth(5, 40, r);
                    a += V3{(-dx * in - dz * tg) / r, 0, (-dz * in + dx * tg) / r} - V3{W.x, 0, W.z} * (0.9f * vort);
                }
                acc[i] = a - W * drag;
            }
            #pragma omp parallel for schedule(static)
            for (int i = 0; i < N; i++) { v[i] += acc[i] * dt; p[i] += v[i] * dt; }
            float hdr[4] = {t, float(eL), float(eR), 0}; int ne = 0;
            for (auto& q : ev) ne += q.size() / 3;
            fwrite(hdr, 4, 3, fe); fwrite(&ne, 4, 1, fe);
            for (auto& q : ev) { fwrite(q.data(), 4, q.size(), fe); q.clear(); }
        }
        if (f % 15 == 0) {
            double ke = 0, mz = 0, my = 0; int gone = 0;
            for (int i = 0; i < N; i++) { ke += dot(v[i], v[i]) * (p[i].y > 0); my = std::max<double>(my, p[i].y); mz += p[i].y; gone += p[i].y < 0; }
            printf("t %.2f  vrms %.2f  ymax %.1f  ymean %.2f  through %d\n", ft, sqrt(ke / N), my, mz / N, gone); fflush(stdout);
        }
    }
    fclose(fp); fclose(fe);
}
