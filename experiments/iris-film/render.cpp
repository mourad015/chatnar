// CPU path tracer: motion-blurred spheres in an 8-wide BVH, thin lens, soft boxes, clear-coat, bounce light, denoise, grade.
#include "common.h"
#include "eye.h"
#include <immintrin.h>
#include <omp.h>
struct alignas(32) Node { float lo[3][8], hi[3][8]; int ch[8]; };              // ch >= 0 node, < 0 ~leaf
struct alignas(32) Leaf { float c[3][8], d[3][8]; int id[8]; };
struct Bvh {
    std::vector<Node> n; std::vector<Leaf> l; std::vector<int> ix; const V3 *a, *b; int root = 0;
    void box(int s, int e, V3& lo, V3& hi) {
        lo = {1e9, 1e9, 1e9}; hi = {-1e9, -1e9, -1e9};
        for (int i = s; i < e; i++) for (const V3* q : {&a[ix[i]], &b[ix[i]]}) {
            lo = {std::min(lo.x, q->x), std::min(lo.y, q->y), std::min(lo.z, q->z)};
            hi = {std::max(hi.x, q->x), std::max(hi.y, q->y), std::max(hi.z, q->z)}; }
    }
    int split(int s, int e) {
        V3 lo, hi; box(s, e, lo, hi); V3 d = hi - lo; int ax = d.x > d.y ? (d.x > d.z ? 0 : 2) : (d.y > d.z ? 1 : 2);
        int m = s + ((e - s) / 2 + 7) / 8 * 8; if (m >= e) m = (s + e) / 2;
        const V3* A = a; std::nth_element(ix.begin() + s, ix.begin() + m, ix.begin() + e, [=](int i, int j) { return (&A[i].x)[ax] < (&A[j].x)[ax]; });
        return m;
    }
    int build(int s, int e) {
        if (e - s <= 8) {
            Leaf L; for (int k = 0; k < 8; k++) { bool ok = s + k < e; int i = ok ? ix[s + k] : 0; V3 c = ok ? a[i] : V3{1e7, 1e7, 1e7}, d = ok ? b[i] - a[i] : V3{};
                L.c[0][k] = c.x; L.c[1][k] = c.y; L.c[2][k] = c.z; L.d[0][k] = d.x; L.d[1][k] = d.y; L.d[2][k] = d.z; L.id[k] = i; }
            int r; 
            #pragma omp critical(leaf)
            { r = l.size(); l.push_back(L); } 
            return ~r;
        }
        int cut[9] = {s, 0, 0, 0, 0, 0, 0, 0, e};
        auto sp = [&](int i, int m, int j) { cut[m] = cut[j] - cut[i] > 8 ? split(cut[i], cut[j]) : cut[j]; };
        sp(0, 4, 8); sp(0, 2, 4); sp(4, 6, 8); sp(0, 1, 2); sp(2, 3, 4); sp(4, 5, 6); sp(6, 7, 8);
        Node N; int ch[8];
        for (int k = 0; k < 8; k++) {
            #pragma omp task shared(ch, cut) if (e - s > 4000)
            ch[k] = cut[k + 1] > cut[k] ? build(cut[k], cut[k + 1]) : 0x7fffffff;
        }
        #pragma omp taskwait
        for (int k = 0; k < 8; k++) {
            V3 lo{1e9, 1e9, 1e9}, hi{-1e9, -1e9, -1e9}; if (cut[k + 1] > cut[k]) box(cut[k], cut[k + 1], lo, hi);
            for (int x = 0; x < 3; x++) { N.lo[x][k] = (&lo.x)[x] - 1.001f; N.hi[x][k] = (&hi.x)[x] + 1.001f; } N.ch[k] = ch[k];
        }
        int r;
        #pragma omp critical(node)
        { r = n.size(); n.push_back(N); }
        return r;
    }
    void make(const std::vector<V3>& A, const std::vector<V3>& B) {
        a = A.data(); b = B.data(); ix.clear(); n.clear(); l.clear();
        for (size_t i = 0; i < A.size(); i++) if (A[i].y > -700) ix.push_back(i);
        #pragma omp parallel
        #pragma omp single
        root = build(0, ix.size());
    }
    // returns bead id or -1; tmax is updated. any = shadow query.
    int trace(V3 o, V3 d, float tm, float& tmax, bool any) const {
        __m256 O[3], D[3], I[3], T = _mm256_set1_ps(tm);
        for (int x = 0; x < 3; x++) { float q = (&d.x)[x]; if (std::fabs(q) < 1e-9f) q = 1e-9f;
            O[x] = _mm256_set1_ps((&o.x)[x]); D[x] = _mm256_set1_ps((&d.x)[x]); I[x] = _mm256_set1_ps(1 / q); }
        struct E { int n; float t; } st[128]; int sp = 0, best = -1; st[sp++] = {root, 0};
        while (sp) {
            E e = st[--sp]; if (e.t > tmax) continue;
            if (e.n < 0) {
                const Leaf& L = l[~e.n]; __m256 oc[3], b = _mm256_setzero_ps(), p2 = b;
                for (int x = 0; x < 3; x++) { oc[x] = _mm256_sub_ps(_mm256_fmadd_ps(_mm256_load_ps(L.d[x]), T, _mm256_load_ps(L.c[x])), O[x]); b = _mm256_fmadd_ps(oc[x], D[x], b); }
                for (int x = 0; x < 3; x++) { __m256 p = _mm256_fnmadd_ps(b, D[x], oc[x]); p2 = _mm256_fmadd_ps(p, p, p2); }
                __m256 disc = _mm256_sub_ps(_mm256_set1_ps(1), p2);
                __m256 t = _mm256_sub_ps(b, _mm256_sqrt_ps(_mm256_max_ps(disc, _mm256_setzero_ps())));
                int m = _mm256_movemask_ps(_mm256_and_ps(_mm256_cmp_ps(disc, _mm256_setzero_ps(), _CMP_GT_OQ),
                        _mm256_and_ps(_mm256_cmp_ps(t, _mm256_set1_ps(1e-3f), _CMP_GT_OQ), _mm256_cmp_ps(t, _mm256_set1_ps(tmax), _CMP_LT_OQ))));
                if (!m) continue; if (any) return 0;
                alignas(32) float tt[8]; _mm256_store_ps(tt, t);
                for (; m; m &= m - 1) { int k = __builtin_ctz(m); if (tt[k] < tmax) { tmax = tt[k]; best = L.id[k]; } }
                continue;
            }
            const Node& N = n[e.n]; __m256 tn = _mm256_setzero_ps(), tf = _mm256_set1_ps(tmax);
            for (int x = 0; x < 3; x++) {
                __m256 u = _mm256_mul_ps(_mm256_sub_ps(_mm256_load_ps(N.lo[x]), O[x]), I[x]), v = _mm256_mul_ps(_mm256_sub_ps(_mm256_load_ps(N.hi[x]), O[x]), I[x]);
                tn = _mm256_max_ps(tn, _mm256_min_ps(u, v)); tf = _mm256_min_ps(tf, _mm256_max_ps(u, v));
            }
            int m = _mm256_movemask_ps(_mm256_cmp_ps(tn, tf, _CMP_LE_OQ)); alignas(32) float tt[8]; _mm256_store_ps(tt, tn);
            int s0 = sp;
            for (; m; m &= m - 1) { int k = __builtin_ctz(m); if (N.ch[k] == 0x7fffffff) continue; E q{N.ch[k], tt[k]}; int j = sp++;
                while (j > s0 && st[j - 1].t < q.t) { st[j] = st[j - 1]; j--; } st[j] = q; }
        }
        return best;
    }
};
struct Light { V3 c, u, v, n, e; };                                             // rectangle, half vectors, radiance
static Light mk(V3 c, V3 to, float w, float h, V3 e) { V3 n = norm(to - c), u = norm(cross({0, 1, 0.01f}, n)); return {c, u * w, cross(n, u) * h, n, e}; }
struct Scene {
    Bvh bvh; std::vector<V3> p0, p1, col; float hole = 0, time = 0; Light L[3]; V3 amb;
    struct Hit { float t; V3 p, n, alb; float f0; int kind; int id = -1; };                   // kind 0 miss, 1 bead, 2 tray, 3 ground, 4 shaft
    bool solids(V3 o, V3 d, Hit& h, bool any) const {                            // tray, ground, shaft
        bool got = false;
        auto put = [&](float t, V3 n, V3 a, float f0, int k) { h.t = t; h.p = o + d * t; h.n = n; h.alb = a; h.f0 = f0; h.kind = k; got = true; };
        auto rh = [&](V3 q) { return std::sqrt(q.x * q.x + (q.z - EYE_CZ) * (q.z - EYE_CZ)); };
        if (d.y < 0) {
            float t = -o.y / d.y; V3 q = o + d * t;
            if (t > 1e-3f && t < h.t && std::fabs(q.x) < HX && std::fabs(q.z) < HZ && rh(q) >= hole) put(t, {0, 1, 0}, {.035f, .035f, .042f}, .05f, 2);
            t = (-14 - o.y) / d.y; q = o + d * t;
            if (t > 1e-3f && t < h.t && rh(q) >= hole + 1) put(t, {0, 1, 0}, {.018f, .019f, .024f}, .045f, 3);
        }
        const float W = 5, H = 13;                                               // four rim boxes
        const float bx[4][4] = {{-HX - W, -HX, -HZ - W, HZ + W}, {HX, HX + W, -HZ - W, HZ + W}, {-HX, HX, -HZ - W, -HZ}, {-HX, HX, HZ, HZ + W}};
        for (auto& b : bx) {
            float lo[3] = {b[0], -14, b[2]}, hi[3] = {b[1], H, b[3]}, tn = 1e-3f, tf = h.t; int ax = -1;
            for (int x = 0; x < 3; x++) { float q = (&d.x)[x], i = 1 / (std::fabs(q) < 1e-9f ? 1e-9f : q), u = (lo[x] - (&o.x)[x]) * i, v = (hi[x] - (&o.x)[x]) * i;
                if (u > v) std::swap(u, v); if (u > tn) { tn = u; ax = x; } tf = std::min(tf, v); }
            if (tn < tf && ax >= 0) { V3 n; (&n.x)[ax] = (&d.x)[ax] > 0 ? -1 : 1; put(tn, n, {.03f, .031f, .036f}, .06f, 2); }
        }
        if (hole > 0) {                                                          // shaft wall, hit from inside
            float ox = o.x, oz = o.z - EYE_CZ, A = d.x * d.x + d.z * d.z, B = ox * d.x + oz * d.z, C = ox * ox + oz * oz - hole * hole, q = B * B - A * C;
            if (A > 1e-9f && q > 0) { float t = (-B + std::sqrt(q)) / A, y = o.y + d.y * t;
                if (t > 1e-3f && t < h.t && y < 0) { V3 P = o + d * t; put(t, norm({-P.x, 0, EYE_CZ - P.z}), {.02f, .021f, .026f}, .05f, 4); } }
        }
        (void)any; return got;
    }
    Hit hit(V3 o, V3 d, float tm) const {
        Hit h{1e6f, {}, {}, {}, 0, 0}; solids(o, d, h, false);
        int b = bvh.trace(o, d, tm, h.t, false);
        if (b >= 0) { h.p = o + d * h.t; h.n = norm(h.p - mix(p0[b], p1[b], tm)); h.alb = col[b]; h.f0 = .045f; h.kind = 1; h.id = b; }
        return h;
    }
    bool blocked(V3 o, V3 d, float tm, float t) const { Hit h{t, {}, {}, {}, 0, 0}; return bvh.trace(o, d, tm, t, true) >= 0 || solids(o, d, h, true); }
    V3 sky(V3 d) const { float k = .5f + .5f * d.y; return amb * (0.25f + k); }
    int lightHit(V3 o, V3 d, float& t) const {
        for (int i = 0; i < 3; i++) { float c = dot(d, L[i].n); if (c > -1e-4f) continue; float q = dot(L[i].c - o, L[i].n) / c; if (q <= 0) continue;
            V3 r = o + d * q - L[i].c; if (std::fabs(dot(r, L[i].u)) < dot(L[i].u, L[i].u) && std::fabs(dot(r, L[i].v)) < dot(L[i].v, L[i].v)) { t = q; return i; } }
        return -1;
    }
    V3 direct(V3 p, V3 n, float tm, float a, float b, float c) const {           // one shadow ray, light picked by contribution
        V3 E[3], W[3]; float D[3], w[3], s = 0;
        for (int i = 0; i < 3; i++) { V3 q = L[i].c + L[i].u * (2 * a - 1) + L[i].v * (2 * b - 1) - p; float d2 = dot(q, q); D[i] = std::sqrt(d2); W[i] = q * (1 / D[i]);
            float g = std::max(0.f, dot(W[i], n)) * std::max(0.f, -dot(W[i], L[i].n)) / d2 * 4 * len(L[i].u) * len(L[i].v) / float(M_PI);
            E[i] = L[i].e * g; s += w[i] = E[i].x + E[i].y + E[i].z; }
        if (s <= 1e-7f) return {};
        c *= s; int i = c < w[0] ? 0 : c < w[0] + w[1] ? 1 : 2; if (w[i] <= 0) return {};
        return blocked(p + n * 2e-3f, W[i], tm, D[i] - .1f) ? V3{} : E[i] * (s / w[i]);
    }
};
// Hash-Owen-scrambled Sobol pairs.
static uint32_t rev(uint32_t x) { x = __builtin_bswap32(x); x = ((x >> 4) & 0x0f0f0f0fu) | ((x & 0x0f0f0f0fu) << 4); x = ((x >> 2) & 0x33333333u) | ((x & 0x33333333u) << 2); return ((x >> 1) & 0x55555555u) | ((x & 0x55555555u) << 1); }
static uint32_t owen(uint32_t x, uint32_t s) { x = rev(x); x ^= x * 0x3d20adeau; x += s; x *= (s >> 16) | 1; x ^= x * 0x05526c56u; x ^= x * 0x53a22864u; return rev(x); }
struct Smp { uint32_t i, seed; int d = 0;
    void two(float& a, float& b) { uint32_t s = hash32(seed + 0x9e3779b9u * ++d), j = owen(i, s), y = 0; for (uint32_t v = 1u << 31, k = j; k; k >>= 1, v ^= v >> 1) if (k & 1) y ^= v;
        a = (owen(rev(j), hash32(s ^ 1)) >> 8) * (1.f / 16777216); b = (owen(y, hash32(s ^ 2)) >> 8) * (1.f / 16777216); } };
static V3 cosDir(V3 n, float a, float b) { float z = 1 - 2 * a, r = std::sqrt(std::max(0.f, 1 - z * z)), f = 2 * float(M_PI) * b; return norm(n + V3{r * std::cos(f), r * std::sin(f), z} * .9999f); }

struct Cam { float t; V3 p, at, up; float fov, focus, ap; };                      // focus 0 = distance to target
static const Cam K[] = {
    {0.0f,  {-24, 154, 78},   {-10, 151, 61.5f}, {.18f, 1, 0}, 34, 0, .30f},
    {1.0f,  {-8, 156, 116},   {-2, 147, 40},   {.08f, 1, 0}, 36, 54, .8f},
    {1.9f,  {30, 124, 268},   {0, 116, 0},     {0, 1, 0},    40, 208, 1.4f},
    {2.8f,  {58, 62, 246},    {0, 48, 0},      {0, 1, 0},    48, 200, 1.4f},
    {4.2f,  {84, 56, 184},    {0, 30, 10},     {-.05f, 1, 0}, 50, 150, 1.4f},
    {4.95f, {76, 54, 142},    {8, 14, 26},     {-.03f, 1, 0}, 47, 0, 1.3f},
    {5.7f,  {60, 27, 98},     {20, 7, 48},     {0, 1, 0},    42, 0, 1.2f},
    {6.5f,  {36, 19, 70},     {17, 6, 44},     {.08f, 1, 0}, 38, 0, 1.1f},
    {7.6f,  {-14, 20, 66},    {-10, 6, 38},    {.06f, 1, -.1f}, 38, 0, 1.1f},
    {8.6f,  {-16, 170, 82},   {-2, 0, 2},      {.04f, .75f, -.65f}, 38, 0, 1.3f},
    {9.8f,  {0, 424, 4},      {0, 0, -1},      {0, 0, -1},   34.5f, 0, 1.2f},
    {11.5f, {0, 398, 0},      {0, 0, -1},      {0, 0, -1},   34.5f, 0, 1.2f},
    {12.5f, {0, 318, -4},     {0, 0, -5},      {.12f, 0, -1}, 38, 0, 1.2f},
    {13.5f, {0, 120, -6},     {0, -60, -6.2f}, {.50f, 0, -1}, 50, 120, 1.0f},
    {14.3f, {0, -30, -6},     {0, -230, -6.2f}, {1.0f, 0, -1}, 62, 70, .6f},
    {15.0f, {0, -190, -6},    {0, -390, -6.2f}, {1.5f, 0, -1}, 66, 70, .6f}};
static Cam camera(float t) {
    const int n = sizeof K / sizeof *K; int i = 0; while (i < n - 2 && t > K[i + 1].t) i++;
    float h = K[i + 1].t - K[i].t, x = clampf((t - K[i].t) / h, 0, 1); const int F = sizeof(Cam) / 4; Cam o; float* O = (float*)&o;
    auto A = [&](int k, int j) { return ((const float*)&K[k])[j]; };
    auto slope = [&](int k, int j) { if (k == 0 || k == n - 1) return 0.f; float a = (A(k, j) - A(k - 1, j)) / (K[k].t - K[k - 1].t), b = (A(k + 1, j) - A(k, j)) / (K[k + 1].t - K[k].t); return a * b <= 0 ? 0 : 2 * a * b / (a + b); };
    for (int j = 1; j < F; j++) { float a = A(i, j), b = A(i + 1, j), m = slope(i, j) * h, q = slope(i + 1, j) * h, x2 = x * x, x3 = x2 * x;
        O[j] = (2 * x3 - 3 * x2 + 1) * a + (x3 - 2 * x2 + x) * m + (3 * x2 - 2 * x3) * b + (x3 - x2) * q; }
    if (o.focus < 1 || K[i].focus == 0 || K[i + 1].focus == 0) { auto fd = [&](const Cam& c) { return c.focus > 0 ? c.focus : len(c.at - c.p); }; o.focus = mixf(fd(K[i]), fd(K[i + 1]), x); if (K[i].focus == 0 && K[i + 1].focus == 0) o.focus = len(o.at - o.p); }
    o.t = t; return o;
}
static float aces(float x) { return clampf(x * (2.51f * x + .03f) / (x * (2.43f * x + .59f) + .14f), 0, 1); }

int main(int argc, char** argv) {
    std::string dir = argv[1], outp = argv[2]; int W = atoi(argv[3]), H = W * 9 / 16, spp = atoi(argv[4]), f0 = atoi(argv[5]), f1 = atoi(argv[6]), step = argc > 7 ? atoi(argv[7]) : 1;
    FILE* fp = fopen((dir + "/beads.bin").c_str(), "rb"); int N; if (!fp || !fread(&N, 4, 1, fp)) return 1;
    Scene S; S.p0.resize(N); S.p1.resize(N); S.col.resize(N);
    auto load = [&](int k, std::vector<V3>& v) { fseeko(fp, 4 + off_t(k) * N * 12, SEEK_SET); if (fread(v.data(), 12, N, fp) != size_t(N)) exit(2); };
    load(int(T_EYE * FPS) * 2, S.p0);
    for (int i = 0; i < N; i++) S.col[i] = eyeColor(S.p0[i].x, -S.p0[i].z) * (.90f + .2f * hashf(i));
    int P = W * H; std::vector<V3> irr(P), alb(P), nrm(P), rest(P), tmp(P), img(P); std::vector<float> var(P), coc(P), mvx(P), mvy(P);
    for (int f = f0; f < f1; f += step) {
        double t0 = omp_get_wtime(); float ft = float(f) / FPS;
        load(f * 2, S.p0); load(f * 2 + 1, S.p1);
        if (ft > 3 && ft < 12) { V3 c = camera(ft).p; for (int i = 0; i < N; i++) if (dot(S.p0[i] - c, S.p0[i] - c) < 19 * 19) S.p0[i] = S.p1[i] = {0, -5000, 0}; }   // nothing hits the lens
        S.bvh.make(S.p0, S.p1); double tb = omp_get_wtime();
        S.hole = holeRadius(ft); S.time = ft;
        float on = .25f + .75f * smooth(0, 1.0f, ft), on2 = smooth(.5f, 1.8f, ft), top = smooth(6.5f, 9.5f, ft);
        S.L[0] = mk({-330, 270, 150}, {0, 40, 0}, 120, 90, V3{1.0f, .86f, .72f} * (34 * on));
        S.L[1] = mk({430, 190, -60}, {0, 30, 0}, 60, 130, V3{.42f, .66f, 1.0f} * (30 * on2 * smooth(13.05f, 12.6f, ft)));
        S.L[2] = mk(mix({60, 620, 330}, {30, 640, 60}, smooth(11.6f, 13, ft)), {0, 0, 0}, 190, 120, V3{1, .97f, .93f} * (3.5f * on2 + 8.f * top + 40.f * smooth(12.9f, 13.9f, ft)));
        if (ft > 13.05f) { V3 c = camera(ft).p; S.L[1] = mk(c + V3{8, 30, 6}, c + V3{0, -60, 0}, 12, 12, V3{.85f, .92f, 1.0f} * (170 * smooth(13.05f, 14.1f, ft))); }
        S.amb = V3{.10f, .13f, .20f} * (.35f * on + .5f * top);
        float expo = 1.0f;
        Cam a = camera(ft), b = camera(ft + .5f / FPS);
        #pragma omp parallel for schedule(dynamic, 1)
        for (int ty = 0; ty < (H + 15) / 16; ty++) for (int y = ty * 16; y < std::min(H, ty * 16 + 16); y++) for (int x = 0; x < W; x++) {
            V3 sI, sA, sN, sR; float m1 = 0, m2 = 0, sc = 0, sx = 0, sy = 0; int hits = 0, pi = y * W + x;
            for (int s = 0; s < spp; s++) {
                Smp r{uint32_t(s), hash32(pi * 9781u + f * 6271u)}; float u1, u2, l1, l2, tm, e, g1, g2, g3, g4;
                r.two(u1, u2); r.two(l1, l2); r.two(tm, e);
                V3 cp = mix(a.p, b.p, tm), F = norm(mix(a.at, b.at, tm) - cp), R = norm(cross(F, mix(a.up, b.up, tm))), U = cross(R, F);
                float th = std::tan(mixf(a.fov, b.fov, tm) * float(M_PI) / 360), px = (2 * (x + u1) / W - 1) * th * 16 / 9, py = (1 - 2 * (y + u2) / H) * th;
                float lr = std::sqrt(l1) * a.ap, la = 6.2831853f * l2; V3 foc = cp + (F + R * px + U * py) * a.focus;
                V3 o = cp + R * (lr * std::cos(la)) + U * (lr * std::sin(la)), d = norm(foc - o);
                auto h = S.hit(o, d, tm);
                if (!h.kind) { float gl = std::exp(-3.5f * (px * px * .5f + (py + .12f) * (py + .12f)) / (th * th)); sR += V3{.010f, .016f, .030f} * (gl * on2 * 1.6f) + V3{.0012f, .0014f, .002f}; continue; }
                { // how far this point smears on screen: lens blur radius and shutter motion, in pixels
                    float z = dot(h.p - cp, F), pxs = H / (2 * std::tan(a.fov * float(M_PI) / 360)); hits++; sc += a.ap * std::fabs(1 / a.focus - 1 / std::max(z, .5f)) * pxs;
                    V3 dm = h.kind == 1 ? S.p1[h.id] - S.p0[h.id] : V3{}; V3 q0 = h.p - dm * tm, q1 = q0 + dm; auto prj = [&](const Cam& c, V3 q, float& X, float& Y) { V3 f = norm(c.at - c.p), rr = norm(cross(f, c.up)), uu = cross(rr, f); q = q - c.p; float zz = std::max(1.f, dot(q, f)); X = dot(q, rr) / zz * pxs; Y = -dot(q, uu) / zz * pxs; };
                    float X0, Y0, X1, Y1; prj(a, q0, X0, Y0); prj(b, q1, X1, Y1); X1 -= X0; Y1 -= Y0; if (X1 * sx + Y1 * sy < 0) X1 = -X1, Y1 = -Y1; sx += X1; sy += Y1; }
                r.two(g1, g2); r.two(g3, g4);
                V3 I = S.direct(h.p, h.n, tm, g1, g2, g3);
                // one diffuse bounce
                float b1, b2, c1, c2; r.two(b1, b2); r.two(c1, c2);
                V3 bd = cosDir(h.n, b1, b2), q = h.p + h.n * 2e-3f; auto h2 = S.hit(q, bd, tm);
                if (!h2.kind) I += S.sky(bd); else I += h2.alb * (S.direct(h2.p, h2.n, tm, c1, c2, g4) + S.sky(h2.n) * .35f);
                // clear-coat reflection
                float cs = std::max(0.f, -dot(d, h.n)), fr = h.f0 + (1 - h.f0) * std::pow(1 - cs, 5.f);
                V3 rd = d + h.n * (2 * cs); if (h.kind != 1) { rd = norm(rd + V3{b1 - .5f, 0, b2 - .5f} * .10f); if (h.kind == 3) fr *= .55f; }
                float lt; int li = S.lightHit(q, rd, lt); V3 sp;
                if (li >= 0 && h.kind == 3) sp = {.02f, .02f, .03f}; else if (li >= 0) { if (!S.blocked(q, rd, tm, lt)) sp = S.L[li].e; }
                else if (float pr = std::min(1.f, fr * 5); e < pr) { auto h3 = S.hit(q, rd, tm); sp = h3.kind ? h3.alb * (S.direct(h3.p, h3.n, tm, c2, c1, g4) + S.sky(h3.n) * .5f) : S.sky(rd) * .6f; sp = sp * (1 / pr); }
                float fog = h.kind == 3 ? std::exp(-std::max(0.f, h.t - 250) * .0035f) : h.kind == 4 || h.p.y < 0 ? std::exp(std::min(0.f, h.p.y) * .0045f) : 1;
                V3 alb = h.alb * ((1 - fr) * fog);
                sI += I; sA += alb; sN += h.n; float lu = I.x + I.y + I.z; m1 += lu; m2 += lu * lu;
                sR += sp * (fr * fog);
            }
            float k = 1.f / spp; irr[pi] = sI * k; alb[pi] = sA * k; nrm[pi] = sN * k; rest[pi] = sR * k; m1 *= k; var[pi] = std::sqrt(std::max(0.f, m2 * k - m1 * m1) * k) + .02f * m1 + 1e-4f; float ih = hits ? 1.f / hits : 0; coc[pi] = std::min(60.f, sc * ih); mvx[pi] = clampf(sx * ih, -160, 160); mvy[pi] = clampf(sy * ih, -160, 160);
        }
        // edge-aware a-trous denoise of irradiance only: colour and highlights stay untouched
        for (int it = 0; it < 3; it++) {
            int st = 1 << it;
            #pragma omp parallel for schedule(static)
            for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) {
                int c = y * W + x; V3 s = irr[c] * 1.f; float w = 1; V3 A = irr[c]; float lc = A.x + A.y + A.z, sd = 1 / (var[c] * (it ? 1.6f : 2.4f));
                for (int j = -1; j <= 1; j++) for (int i = -1; i <= 1; i++) { if (!i && !j) continue; int X = x + i * st, Y = y + j * st; if (X < 0 || Y < 0 || X >= W || Y >= H) continue;
                    int q = Y * W + X; V3 dn = nrm[q] - nrm[c], B = irr[q]; float dl = (B.x + B.y + B.z - lc) * sd; V3 da = alb[q] - alb[c];
                    float g = std::exp(-dot(dn, dn) * 14 - dl * dl * .5f - dot(da, da) * 12) * ((i && j) ? .5f : .75f); s += B * g; w += g; }
                tmp[c] = s * (1 / w);
            }
            irr.swap(tmp);
        }
        for (int i = 0; i < P; i++) img[i] = irr[i] * alb[i] + rest[i];
        // Reconstruct blur we already know is there: each pixel spreads by its own lens / shutter footprint, so sharp pixels stay sharp.
        for (int pass = 0; pass < 3; pass++) {
            std::vector<float> sg(P), rx(P), ry(P);
            for (int i = 0; i < P; i++) { if (pass == 0) { float l = std::hypot(mvx[i], mvy[i]); sg[i] = l * .16f; rx[i] = l > 1e-3f ? mvx[i] / l : 1; ry[i] = l > 1e-3f ? mvy[i] / l : 0; }
                else { sg[i] = coc[i] * .34f; rx[i] = pass == 1; ry[i] = pass == 2; } }
            std::vector<float> reach(P); const int B = 32;                       // widest footprint near each block
            std::vector<float> bm(((W + B - 1) / B) * ((H + B - 1) / B)); int bw = (W + B - 1) / B, bh = (H + B - 1) / B;
            for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { float& m = bm[y / B * bw + x / B]; m = std::max(m, sg[y * W + x]); }
            #pragma omp parallel for schedule(dynamic, 8)
            for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) {
                int c = y * W + x; float mx = 0; for (int j = -1; j <= 1; j++) for (int i = -1; i <= 1; i++) { int X = x / B + i, Y = y / B + j; if (X >= 0 && Y >= 0 && X < bw && Y < bh) mx = std::max(mx, bm[Y * bw + X]); }
                float own = std::max(sg[c], .3f), w0 = 1 / own, w = w0; V3 s = img[c] * w0; float dx = rx[c], dy = ry[c]; if (mx < .35f) { tmp[c] = img[c]; continue; }
                int R = std::min(40.f, std::ceil((pass ? mx : sg[c] > .35f ? std::min(mx, sg[c] * 1.6f) : 0) * 2.2f));
                for (int k = -R; k <= R; k++) { if (!k) continue; int X = int(std::lround(x + dx * k)), Y = int(std::lround(y + dy * k)); if (X < 0 || Y < 0 || X >= W || Y >= H) continue; int q = Y * W + X;
                    float sq = std::max(sg[q], .3f), g = std::exp(-.5f * k * k / (sq * sq)) / sq; s += img[q] * g; w += g; }
                tmp[c] = s * (1 / w);
            }
            img.swap(tmp);
        }
        // bloom: three box-blurred gaussians at quarter resolution
        int w = W / 4, h = H / 4; std::vector<V3> bl(w * h), sum(w * h), t2(w * h);
        for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) { V3 s; for (int j = 0; j < 4; j++) for (int i = 0; i < 4; i++) { V3 c = img[(y * 4 + j) * W + x * 4 + i]; float l = std::max({c.x, c.y, c.z}); s += c * (std::min(1.f, 6 / (l + 1e-6f)) * smooth(.7f, 2.2f, l)); } bl[y * w + x] = s * (1 / 16.f); }
        for (int lv = 0; lv < 3; lv++) { int rad = std::max(1, (2 << (lv * 1)) * W / 1920 * (lv + 1));
            for (int pass = 0; pass < 2; pass++) {
                for (int y = 0; y < h; y++) { V3 s; for (int i = -rad; i <= rad; i++) s += bl[y * w + std::clamp(i, 0, w - 1)]; for (int x = 0; x < w; x++) { t2[y * w + x] = s * (1.f / (2 * rad + 1)); s += bl[y * w + std::min(w - 1, x + rad + 1)] - bl[y * w + std::max(0, x - rad)]; } }
                for (int x = 0; x < w; x++) { V3 s; for (int i = -rad; i <= rad; i++) s += t2[std::clamp(i, 0, h - 1) * w + x]; for (int y = 0; y < h; y++) { bl[y * w + x] = s * (1.f / (2 * rad + 1)); s += t2[std::min(h - 1, y + rad + 1) * w + x] - t2[std::max(0, y - rad) * w + x]; } } }
            for (int i = 0; i < w * h; i++) sum[i] += bl[i] * (.10f); }
        std::vector<uint8_t> out(P * 3); float fade = smooth(0, .5f, ft) * smooth(14.95f, 14.55f, ft);
        #pragma omp parallel for
        for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) {
            float gx = clampf((x + .5f) / 4 - .5f, 0, w - 1.001f), gy = clampf((y + .5f) / 4 - .5f, 0, h - 1.001f); int ix = gx, iy = gy; gx -= ix; gy -= iy;
            V3 B = mix(mix(sum[iy * w + ix], sum[iy * w + ix + 1], gx), mix(sum[(iy + 1) * w + ix], sum[(iy + 1) * w + ix + 1], gx), gy);
            float nx = 2.f * x / W - 1, ny = 2.f * y / H - 1, vg = 1 - .30f * smooth(.55f, 1.9f, nx * nx + ny * ny); V3 c = (img[y * W + x] + B) * (expo * vg * fade);
            uint32_t q = hash32((y * W + x) * 3u + f * 7919u); float gr = (hashf(q) + hashf(q + 1) - 1);
            for (int k = 0; k < 3; k++) { float v = std::pow(aces((&c.x)[k] * .85f), 1 / 2.2f); v += gr * .012f * (.3f + v) * fade; out[(y * W + x) * 3 + k] = uint8_t(clampf(v * 255 + hashf(q + 2 + k), 0, 255)); }
        }
        char nm[512]; snprintf(nm, sizeof nm, "%s/f%04d.ppm", outp.c_str(), f); std::string part = std::string(nm) + ".part"; FILE* o = fopen(part.c_str(), "wb"); fprintf(o, "P6 %d %d 255\n", W, H); fwrite(out.data(), 1, out.size(), o); fclose(o); rename(part.c_str(), nm);
        printf("f%d bvh %.2f total %.2fs\n", f, tb - t0, omp_get_wtime() - t0); fflush(stdout);
    }
}
