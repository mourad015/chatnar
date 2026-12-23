#include "engine.h"
// ============================================================ modelling
Mesh box(V3 lo, V3 hi, float b) {
    Mesh m; V3 c = (lo + hi) * .5f, h = (hi - lo) * .5f; b = std::min({b, h.x * .99f, h.y * .99f, h.z * .99f});
    if (b <= 0) { for (int a = 0; a < 3; a++) for (int s = -1; s <= 1; s += 2) { V3 n, u, v; n[a] = s; u[(a + 1) % 3] = 1; v[(a + 2) % 3] = s; int k[4]; const float q[4][2] = {{-1, -1}, {1, -1}, {1, 1}, {-1, 1}};
            for (int i = 0; i < 4; i++) k[i] = m.add(c + (n + u * q[i][0] + v * q[i][1]) * h, n, q[i][0] * h[(a + 1) % 3], q[i][1] * h[(a + 2) % 3]); m.quad(k[0], k[1], k[2], k[3]); } return m; }
    // rounded box: each face is a small grid whose outer band bends round the bevel
    const float g[6] = {-1, -.7f, -.35f, .35f, .7f, 1}; (void)g; const int G = 8;
    for (int a = 0; a < 3; a++) for (int s = -1; s <= 1; s += 2) { V3 u, v; int U = (a + 1) % 3, W = (a + 2) % 3; int k0 = int(m.P.size());
        auto pos = [&](int i, float H, float& ang) { int L = G / 2 - 1; if (i <= L) { ang = -PI / 4 * (1 - float(i) / L); return -(H - b); } ang = PI / 4 * float(i - L - 1) / (G - L - 2); return H - b; };
        for (int j = 0; j < G; j++) for (int i = 0; i < G; i++) { float au, av; float pu = pos(i, h[U], au), pv = pos(j, h[W], av); V3 n; n[a] = 1; n[U] = std::tan(au); n[W] = std::tan(av); n = norm(n); V3 p; p[a] = h[a] - b + n[a] * b; p[U] = pu + n[U] * b; p[W] = pv + n[W] * b; if (s < 0) { p[a] = -p[a]; n[a] = -n[a]; } m.add(c + p, n, p[U], p[W]); }
        for (int j = 0; j + 1 < G; j++) for (int i = 0; i + 1 < G; i++) { int q = k0 + j * G + i; s > 0 ? m.quad(q, q + 1, q + G + 1, q + G) : m.quad(q, q + G, q + G + 1, q + 1); } }
    return m;
}
Mesh lathe(const std::vector<std::pair<float, float>>& r, int seg) {
    Mesh m; int n = int(r.size());
    for (int i = 0; i < n; i++) { auto a = r[std::max(0, i - 1)], b = r[std::min(n - 1, i + 1)]; float dr = b.first - a.first, dy = b.second - a.second;
        for (int j = 0; j <= seg; j++) { float t = 2 * PI * j / seg; m.add({r[i].first * std::cos(t), r[i].second, r[i].first * std::sin(t)}, norm({dy * std::cos(t), -dr, dy * std::sin(t)}), float(j) / seg, float(i) / (n - 1)); } }
    for (int i = 0; i + 1 < n; i++) for (int j = 0; j < seg; j++) { int a = i * (seg + 1) + j; m.quad(a, a + seg + 1, a + seg + 2, a + 1); } return m;
}
Mesh tube(const std::vector<V3>& p, const std::vector<float>& rad, int seg, float flat, V3 up) {
    Mesh m; int n = int(p.size()); V3 x0; for (int i = 0; i < n; i++) { V3 t = norm(p[std::min(n - 1, i + 1)] - p[std::max(0, i - 1)]); V3 x = i ? norm(x0 - t * dot(x0, t)) : norm(std::fabs(dot(t, up)) > .98f ? cross(t, V3{1, 0, .02f}) : cross(t, up)); x0 = x; V3 z = cross(x, t);
        for (int j = 0; j <= seg; j++) { float a = 2 * PI * j / seg, c = std::cos(a), s = std::sin(a); m.add(p[i] + (x * c + z * (s * flat)) * rad[i], norm(x * (c * flat) + z * s), float(j) / seg, float(i) / (n - 1)); } }
    for (int i = 0; i + 1 < n; i++) for (int j = 0; j < seg; j++) { int a = i * (seg + 1) + j; m.quad(a, a + 1, a + seg + 2, a + seg + 1); }
    for (int e = 0; e < 2; e++) { int i = e ? n - 1 : 0; if (rad[i] < 1e-5f) continue; V3 t = norm(e ? p[n - 1] - p[n - 2] : p[0] - p[1]); int c = m.add(p[i], t, .5f, float(e)); int b = i * (seg + 1); for (int j = 0; j < seg; j++) e ? m.tri(c, b + j, b + j + 1) : m.tri(c, b + j + 1, b + j); }
    // make winding agree with normals
    for (auto& f : m.F) if (dot(cross(m.P[f.b] - m.P[f.a], m.P[f.c] - m.P[f.a]), m.N[f.a] + m.N[f.b] + m.N[f.c]) < 0) std::swap(f.b, f.c); return m;
}
Mesh ball(V3 c, V3 r, int seg) { std::vector<std::pair<float, float>> q; for (int i = 0; i <= seg / 2; i++) { float a = PI * i / (seg / 2) - PI / 2; q.push_back({std::cos(a), std::sin(a)}); } Mesh u = lathe(q, seg), m; for (size_t i = 0; i < u.P.size(); i++) u.N[i] = u.On[i] = u.P[i]; M4 x = S(r); x.t = c; m.append(u, x); return m; }
Mesh grid(int nx, int ny, const std::function<V3(float, float)>& f) {
    Mesh m; for (int j = 0; j <= ny; j++) for (int i = 0; i <= nx; i++) { float u = float(i) / nx, v = float(j) / ny, e = 1e-3f; V3 p = f(u, v), du = f(u + e, v) - f(u - e, v), dv = f(u, v + e) - f(u, v - e); m.add(p, norm(cross(du, dv)), u, v); }
    for (int j = 0; j < ny; j++) for (int i = 0; i < nx; i++) { int a = j * (nx + 1) + i; m.quad(a, a + 1, a + nx + 2, a + nx + 1); } return m;
}
Mesh sdfMesh(const std::function<float(V3)>& f, V3 lo, V3 hi, float vx) {
    int nx = int((hi.x - lo.x) / vx) + 2, ny = int((hi.y - lo.y) / vx) + 2, nz = int((hi.z - lo.z) / vx) + 2; auto P = [&](float x, float y, float z) { return lo + V3{x, y, z} * vx; };
    std::vector<float> d(size_t(nx) * ny * nz, 1e3f); auto I = [&](int x, int y, int z) { return (size_t(z) * ny + y) * nx + x; };
    // coarse pass skips empty blocks (assumes |gradient| <= ~1.6)
    const int B = 8; std::vector<std::array<int, 3>> bl; for (int z = 0; z < nz; z += B) for (int y = 0; y < ny; y += B) for (int x = 0; x < nx; x += B) bl.push_back({x, y, z});
    #pragma omp parallel for schedule(dynamic, 4)
    for (size_t b = 0; b < bl.size(); b++) { auto [x0, y0, z0] = bl[b]; float c = f(P(x0 + B * .5f, y0 + B * .5f, z0 + B * .5f)); bool far = std::fabs(c) > vx * B * 1.45f;
        for (int z = z0; z < std::min(nz, z0 + B); z++) for (int y = y0; y < std::min(ny, y0 + B); y++) for (int x = x0; x < std::min(nx, x0 + B); x++) d[I(x, y, z)] = far ? c : f(P(x, y, z)); }
    Mesh m; std::vector<int> id(d.size(), -1);
    for (int z = 0; z + 1 < nz; z++) for (int y = 0; y + 1 < ny; y++) for (int x = 0; x + 1 < nx; x++) { float v[8]; int in = 0; for (int k = 0; k < 8; k++) in += (v[k] = d[I(x + (k & 1), y + (k >> 1 & 1), z + (k >> 2))]) < 0; if (!in || in == 8) continue;
        V3 s; int n = 0; for (int a = 0; a < 8; a++) for (int e = 0; e < 3; e++) { int b = a | 1 << e; if (b == a || (v[a] < 0) == (v[b] < 0)) continue; float t = v[a] / (v[a] - v[b]); V3 q{float(a & 1), float(a >> 1 & 1), float(a >> 2)}; q[e] += t; s += q; n++; }
        s = s * (1.f / n); id[I(x, y, z)] = m.add(P(x + s.x, y + s.y, z + s.z), {}); }
    for (int z = 1; z + 1 < nz; z++) for (int y = 1; y + 1 < ny; y++) for (int x = 1; x + 1 < nx; x++) { bool a = d[I(x, y, z)] < 0; for (int e = 0; e < 3; e++) { int q[3] = {x, y, z}; q[e]++; bool b = d[I(q[0], q[1], q[2])] < 0; if (a == b) continue; int U = (e + 1) % 3, W = (e + 2) % 3; auto c = [&](int i, int j) { int r[3] = {x, y, z}; r[U] -= i; r[W] -= j; return id[I(r[0], r[1], r[2])]; };
            int k[4] = {c(1, 1), c(0, 1), c(0, 0), c(1, 0)}; if (std::min({k[0], k[1], k[2], k[3]}) < 0) continue; a ? m.quad(k[0], k[1], k[2], k[3]) : m.quad(k[0], k[3], k[2], k[1]); } }
    #pragma omp parallel for
    for (size_t i = 0; i < m.P.size(); i++) { float e = vx * .5f; for (int k = 0; k < 2; k++) { V3 p = m.P[i], g; for (int a = 0; a < 3; a++) { V3 q = p; q[a] += e; float h = f(q); q[a] -= 2 * e; g[a] = h - f(q); } V3 n = norm(g); m.N[i] = n; if (!k) m.P[i] = p - n * clampf(f(p), -vx, vx); } }
    m.rest(); return m;
}
// ============================================================ BVH
struct alignas(32) Node8 { float lo[3][8], hi[3][8]; int ch[8]; };
struct alignas(32) Leaf8 { float v[3][8], e1[3][8], e2[3][8]; int mask[8], mesh[8], tri[8]; };
struct Hit { float t = 1e9f, u = 0, v = 0; int mesh = -1, tri = -1; };
struct Bvh {
    std::vector<Node8> n; std::vector<Leaf8> l; int root = -1; bool empty = true;
    struct Ref { V3 lo, hi, c; int mesh, tri; };
    std::vector<Ref> r; const std::vector<Mesh>* ms = nullptr;
    struct Bx { V3 lo{1e9f, 1e9f, 1e9f}, hi{-1e9f, -1e9f, -1e9f}; void add(V3 a, V3 b) { for (int k = 0; k < 3; k++) lo[k] = std::min(lo[k], a[k]), hi[k] = std::max(hi[k], b[k]); } float area() const { V3 d = hi - lo; return d.x < 0 ? 0 : d.x * d.y + d.y * d.z + d.z * d.x; } };
    int split(int s, int e) {
        Bx c; for (int i = s; i < e; i++) c.add(r[i].c, r[i].c); const int K = 16; float best = 1e30f; int ba = -1, bk = 0;
        for (int a = 0; a < 3; a++) { float ex = c.hi[a] - c.lo[a]; if (ex < 1e-7f) continue; Bx b[K]; int ct[K] = {}; for (int i = s; i < e; i++) { int k = std::min(K - 1, int((r[i].c[a] - c.lo[a]) / ex * K)); b[k].add(r[i].lo, r[i].hi); ct[k]++; }
            float ra[K]; int rc[K]; Bx q; int n = 0; for (int k = K - 1; k > 0; k--) { q.add(b[k].lo, b[k].hi); n += ct[k]; ra[k] = q.area(); rc[k] = n; } q = Bx(); n = 0; for (int k = 0; k + 1 < K; k++) { q.add(b[k].lo, b[k].hi); n += ct[k]; if (!n || !rc[k + 1]) continue; float co = q.area() * ((n + 7) / 8) + ra[k + 1] * ((rc[k + 1] + 7) / 8); if (co < best) best = co, ba = a, bk = k; } }
        if (ba < 0) return (s + e) / 2; float ex = c.hi[ba] - c.lo[ba], lo = c.lo[ba]; int m = int(std::partition(r.begin() + s, r.begin() + e, [&](const Ref& q) { return std::min(K - 1, int((q.c[ba] - lo) / ex * K)) <= bk; }) - r.begin()); return m == s || m == e ? (s + e) / 2 : m;
    }
    int build(int s, int e) {
        if (e - s <= 8) { Leaf8 L; memset(&L, 0, sizeof L); for (int k = 0; k < 8 && s + k < e; k++) { auto& q = r[s + k]; auto& m = (*ms)[q.mesh]; auto f = m.F[q.tri]; V3 a = m.P[f.a], u = m.P[f.b] - a, v = m.P[f.c] - a; for (int x = 0; x < 3; x++) L.v[x][k] = a[x], L.e1[x][k] = u[x], L.e2[x][k] = v[x]; L.mask[k] = m.mask; L.mesh[k] = q.mesh; L.tri[k] = q.tri; }
            int i;
            #pragma omp critical(bl)
            { i = int(l.size()); l.push_back(L); }
            return ~i; }
        int cs[8], ce[8], k = 1; cs[0] = s; ce[0] = e;
        while (k < 8) { int w = -1, sz = 8; for (int i = 0; i < k; i++) if (ce[i] - cs[i] > sz) sz = ce[i] - cs[i], w = i; if (w < 0) break; int m = split(cs[w], ce[w]); cs[k] = m; ce[k] = ce[w]; ce[w] = m; k++; }
        Node8 N; int ch[8];
        for (int i = 0; i < k; i++) {
            #pragma omp task shared(ch, cs, ce) if (e - s > 4000)
            ch[i] = build(cs[i], ce[i]);
        }
        #pragma omp taskwait
        for (int i = 0; i < 8; i++) { Bx b; if (i < k) for (int j = cs[i]; j < ce[i]; j++) b.add(r[j].lo, r[j].hi); for (int x = 0; x < 3; x++) N.lo[x][i] = b.lo[x] - 1e-5f, N.hi[x][i] = b.hi[x] + 1e-5f; N.ch[i] = i < k ? ch[i] : 0x7fffffff; }
        int i;
        #pragma omp critical(bn)
        { i = int(n.size()); n.push_back(N); }
        return i;
    }
    void make(const std::vector<Mesh>& m) {
        ms = &m; n.clear(); l.clear(); r.clear(); for (int i = 0; i < int(m.size()); i++) for (int t = 0; t < int(m[i].F.size()); t++) { auto f = m[i].F[t]; Bx b; for (int q : {f.a, f.b, f.c}) b.add(m[i].P[q], m[i].P[q]); r.push_back({b.lo, b.hi, (b.lo + b.hi) * .5f, i, t}); }
        empty = r.empty(); if (empty) return;
        #pragma omp parallel
        #pragma omp single
        root = build(0, int(r.size()));
    }
    bool trace(V3 o, V3 d, float t0, Hit& h, int rm, bool any) const {
        if (empty) return false; __m256 O[3], D[3], I[3], T0 = _mm256_set1_ps(t0); for (int x = 0; x < 3; x++) { float q = d[x]; if (std::fabs(q) < 1e-9f) q = 1e-9f; O[x] = _mm256_set1_ps(o[x]); D[x] = _mm256_set1_ps(d[x]); I[x] = _mm256_set1_ps(1 / q); }
        struct E { int n; float t; } st[192]; int sp = 0; st[sp++] = {root, t0}; bool got = false; const __m256i RM = _mm256_set1_epi32(rm), HB = _mm256_set1_epi32(HULL);
        while (sp) { E e = st[--sp]; if (e.t > h.t) continue;
            if (e.n < 0) { const Leaf8& L = l[~e.n]; __m256 a[3], b[3], v[3]; for (int x = 0; x < 3; x++) a[x] = _mm256_load_ps(L.e1[x]), b[x] = _mm256_load_ps(L.e2[x]), v[x] = _mm256_sub_ps(O[x], _mm256_load_ps(L.v[x]));
                auto cr = [](__m256* p, __m256* q, __m256* r) { for (int x = 0; x < 3; x++) { int y = (x + 1) % 3, z = (x + 2) % 3; r[x] = _mm256_fmsub_ps(p[y], q[z], _mm256_mul_ps(p[z], q[y])); } }; auto dt = [](__m256* p, __m256* q) { return _mm256_fmadd_ps(p[0], q[0], _mm256_fmadd_ps(p[1], q[1], _mm256_mul_ps(p[2], q[2]))); };
                __m256 pv[3], qv[3]; cr(D, b, pv); __m256 det = dt(a, pv), inv = _mm256_div_ps(_mm256_set1_ps(1), det), u = _mm256_mul_ps(dt(v, pv), inv); cr(v, a, qv); __m256 w = _mm256_mul_ps(dt(D, qv), inv), t = _mm256_mul_ps(dt(b, qv), inv), z = _mm256_setzero_ps();
                __m256i mk = _mm256_load_si256((const __m256i*)L.mask); __m256 vis = _mm256_castsi256_ps(_mm256_cmpgt_epi32(_mm256_and_si256(mk, RM), _mm256_setzero_si256())), hull = _mm256_castsi256_ps(_mm256_cmpgt_epi32(_mm256_and_si256(mk, HB), _mm256_setzero_si256())), front = _mm256_cmp_ps(det, z, _CMP_GT_OQ);
                __m256 ok = _mm256_and_ps(_mm256_andnot_ps(_mm256_and_ps(hull, front), vis), _mm256_and_ps(_mm256_and_ps(_mm256_cmp_ps(u, z, _CMP_GE_OQ), _mm256_cmp_ps(w, z, _CMP_GE_OQ)), _mm256_and_ps(_mm256_cmp_ps(_mm256_add_ps(u, w), _mm256_set1_ps(1), _CMP_LE_OQ), _mm256_and_ps(_mm256_cmp_ps(t, T0, _CMP_GT_OQ), _mm256_cmp_ps(t, _mm256_set1_ps(h.t), _CMP_LT_OQ)))));
                int m = _mm256_movemask_ps(ok); if (!m) continue; if (any) return true; alignas(32) float tt[8], uu[8], ww[8]; _mm256_store_ps(tt, t); _mm256_store_ps(uu, u); _mm256_store_ps(ww, w); for (; m; m &= m - 1) { int k = __builtin_ctz(m); if (tt[k] < h.t) h = {tt[k], uu[k], ww[k], L.mesh[k], L.tri[k]}, got = true; } continue; }
            const Node8& N = n[e.n]; __m256 tn = T0, tf = _mm256_set1_ps(h.t); for (int x = 0; x < 3; x++) { __m256 u = _mm256_mul_ps(_mm256_sub_ps(_mm256_load_ps(N.lo[x]), O[x]), I[x]), v = _mm256_mul_ps(_mm256_sub_ps(_mm256_load_ps(N.hi[x]), O[x]), I[x]); tn = _mm256_max_ps(tn, _mm256_min_ps(u, v)); tf = _mm256_min_ps(tf, _mm256_max_ps(u, v)); }
            int m = _mm256_movemask_ps(_mm256_cmp_ps(tn, tf, _CMP_LE_OQ)), s0 = sp; alignas(32) float tt[8]; _mm256_store_ps(tt, tn); for (; m; m &= m - 1) { int k = __builtin_ctz(m); if (N.ch[k] == 0x7fffffff) continue; E q{N.ch[k], tt[k]}; int j = sp++; while (j > s0 && st[j - 1].t < q.t) st[j] = st[j - 1], j--; st[j] = q; } }
        return got;
    }
};
// ============================================================ sampling
static uint32_t rev(uint32_t x) { x = __builtin_bswap32(x); x = ((x >> 4) & 0x0f0f0f0fu) | ((x & 0x0f0f0f0fu) << 4); x = ((x >> 2) & 0x33333333u) | ((x & 0x33333333u) << 2); return ((x >> 1) & 0x55555555u) | ((x & 0x55555555u) << 1); }
static uint32_t owen(uint32_t x, uint32_t s) { x = rev(x); x ^= x * 0x3d20adeau; x += s; x *= (s >> 16) | 1; x ^= x * 0x05526c56u; x ^= x * 0x53a22864u; return rev(x); }
struct Smp { uint32_t i, seed; int d = 0; void two(float& a, float& b) { uint32_t s = hash32(seed + 0x9e3779b9u * ++d), j = owen(i, s), y = 0; for (uint32_t v = 1u << 31, k = j; k; k >>= 1, v ^= v >> 1) if (k & 1) y ^= v; a = (owen(rev(j), hash32(s ^ 1)) >> 8) * (1.f / 16777216); b = (owen(y, hash32(s ^ 2)) >> 8) * (1.f / 16777216); } };
static V3 sphereDir(float a, float b) { float z = 1 - 2 * a, r = std::sqrt(std::max(0.f, 1 - z * z)); return {r * std::cos(2 * PI * b), r * std::sin(2 * PI * b), z}; }
static void inkShader(Surf&) {}
static Bvh gFix, gMov;
struct Tracer {
    World& w;
    bool hit(V3 o, V3 d, float t0, Hit& h, int mask, int& set) const { bool a = gFix.trace(o, d, t0, h, mask, false), b = gMov.trace(o, d, t0, h, mask, false); set = b ? 1 : 0; return a || b; }
    bool blocked(V3 o, V3 d, float t0, float t1, int m = SHADOW) const { Hit h; h.t = t1; return gFix.trace(o, d, t0, h, m, true) || gMov.trace(o, d, t0, h, m, true); }
    void surf(V3 o, V3 d, const Hit& h, int set, Surf& s) const { const Mesh& m = (set ? w.moving : w.fixed)[h.mesh]; auto f = m.F[h.tri]; float a = 1 - h.u - h.v; auto L = [&](const std::vector<V3>& q) { return q[f.a] * a + q[f.b] * h.u + q[f.c] * h.v; };
        s.d = d; s.p = o + d * h.t; s.gn = norm(cross(m.P[f.b] - m.P[f.a], m.P[f.c] - m.P[f.a])); s.n = norm(L(m.N)); if (dot(s.gn, d) > 0) { s.gn = -s.gn; s.n = -s.n; } if (dot(s.n, s.gn) < 0) s.n = -s.n; s.o = L(m.O); s.on = norm(L(m.On)); s.c = L(m.C); s.u = m.U[f.a] * a + m.U[f.b] * h.u + m.U[f.c] * h.v; s.v = m.V[f.a] * a + m.V[f.b] * h.u + m.V[f.c] * h.v; s.prm = m.prm.empty() ? nullptr : m.prm.data(); s.alb = s.c; if (m.sh) m.sh(s); }
    V3 sky(V3 d) const { return w.sky ? w.sky(d, w.t) : V3{}; }
    // sample one light: direction, distance, irradiance at normal incidence (includes the light's own cosine)
    static V3 toLight(const Light& l, V3 p, float a, float b, V3& dir, float& dist) {
        if (l.ty == Light::SUN) { V3 r = sphereDir(a, b); dir = norm(-l.n + r * l.r); dist = 1e4f; return l.e; }
        if (l.ty == Light::SPHERE) { V3 q = l.c + sphereDir(a, b) * (l.r * .95f) - p; float D = len(l.c - p); dir = norm(q); dist = std::max(1e-3f, D - l.r * 1.05f); return l.e * (PI * l.r * l.r / std::max(l.r * l.r, D * D)); }
        V3 q = l.c + l.u * (2 * a - 1) + l.v * (2 * b - 1) - p; float d2 = dot(q, q); dist = std::sqrt(d2); dir = q * (1 / dist); float c = std::max(0.f, -dot(dir, l.n)); return l.e * (c * 4 * len(l.u) * len(l.v) / std::max(d2, 1e-3f)); }
    V3 direct(V3 p, V3 n, V3 gn, float a, float b, float c, float t0, bool skipKey, bool halfWrap = false, int m = SHADOW) const {   // irradiance / pi, one shadow ray
        V3 E[16], D[16]; float dist[16], wt[16], s = 0; int k = std::min<int>(16, w.lights.size());
        for (int i = 0; i < k; i++) { wt[i] = 0; if ((skipKey && w.lights[i].key) || lum(w.lights[i].e) <= 0) continue; E[i] = toLight(w.lights[i], p, a, b, D[i], dist[i]); float g = dot(D[i], n); if (halfWrap) g = g * .5f + .5f; g = dot(D[i], gn) <= 0 && !halfWrap ? 0 : std::max(0.f, g); E[i] = E[i] * (g / PI); s += wt[i] = lum(E[i]); }
        if (s <= 1e-7f) return {}; c *= s; int i = 0; while (i < k - 1 && c >= wt[i]) c -= wt[i++]; if (wt[i] <= 0) return {};
        return blocked(p + gn * 1e-3f, D[i], t0, dist[i] - 2e-3f, m) ? V3{} : E[i] * (s / wt[i]); }
};
// ============================================================ frame
static Mesh hullOf(const Mesh& m, const Camera& c, float pxAngle) {      // inverted-hull ink line, constant width on screen
    Mesh h; h.F = m.F; size_t n = m.P.size(); h.P.resize(n); h.N = m.N; h.O = m.O; h.On = m.On; h.C.assign(n, {}); h.U = m.U; h.V = m.V; h.sh = inkShader; h.mask = CAM | HULL;
    for (size_t i = 0; i < n; i++) { float d = std::max(.05f, len(m.P[i] - c.p)); h.P[i] = m.P[i] + m.N[i] * (m.ink * (m.inkW.empty() ? 1 : m.inkW[i]) * pxAngle * d); } return h; }
static float aces(float x) { return clampf(x * (2.51f * x + .03f) / (x * (2.43f * x + .59f) + .14f)); }
static void blurBox(std::vector<V3>& a, int w, int h, int r) { std::vector<V3> t(a.size()); float k = 1.f / (2 * r + 1);
    #pragma omp parallel for
    for (int y = 0; y < h; y++) { V3 s; for (int i = -r; i <= r; i++) s += a[y * w + std::clamp(i, 0, w - 1)]; for (int x = 0; x < w; x++) { t[y * w + x] = s * k; s += a[y * w + std::min(w - 1, x + r + 1)] - a[y * w + std::max(0, x - r)]; } }
    #pragma omp parallel for
    for (int x = 0; x < w; x++) { V3 s; for (int i = -r; i <= r; i++) s += t[std::clamp(i, 0, h - 1) * w + x]; for (int y = 0; y < h; y++) { a[y * w + x] = s * k; s += t[std::min(h - 1, y + r + 1) * w + x] - t[std::max(0, y - r) * w + x]; } } }
void renderFrame(World& w, int W, int H, int spp, int frame, std::vector<uint8_t>& out, bool rebuild) {
    static std::vector<Mesh> fx; World::now = w.t; if (!w.blur) w.cam1 = w.cam;
    float pxA = 2 * std::tan(w.cam.fov * PI / 360) / 800.f;               // one pixel at 1920 wide
    if (rebuild) gFix.make(w.fixed);
    size_t nm = w.moving.size(); for (size_t i = 0; i < nm; i++) if (w.moving[i].ink > 0 && (w.moving[i].mask & CAM)) w.moving.push_back(hullOf(w.moving[i], w.cam, pxA));
    gMov.make(w.moving); Tracer tr{w}; const Look& lk = w.look;
    double tt0 = omp_get_wtime(); int N = W * H; std::vector<V3> irr(N), alb(N), nrm(N), rest(N), vol(N), tmp(N), img(N); std::vector<float> var(N), coc(N), zed(N), mvx(N), mvy(N);
    float pxs = H / (2 * std::tan(w.cam.fov * PI / 360)); auto focusOf = [](const Camera& c) { return c.focus > 0 ? c.focus : len(c.at - c.p); };
    V3 F1 = norm(w.cam1.at - w.cam1.p), R1 = norm(cross(F1, w.cam1.up)), U1 = cross(R1, F1), F0 = norm(w.cam.at - w.cam.p), R0 = norm(cross(F0, w.cam.up)), U0 = cross(R0, F0);
    std::vector<int> vl; for (int i = 0; i < int(w.lights.size()); i++) if (w.lights[i].vol) vl.push_back(i);
    #pragma omp parallel for schedule(dynamic, 1)
    for (int ty = 0; ty < (H + 15) / 16; ty++) for (int y = ty * 16; y < std::min(H, ty * 16 + 16); y++) for (int x = 0; x < W; x++) {
        int pi = y * W + x; V3 sI, sA, sN, sR, sV; float m1 = 0, m2 = 0, sc = 0, sz = 0, sx = 0, sy = 0; int ns = spp; float a1 = 0, a2 = 0, r1 = 0, r2 = 0, d1 = 0, d2 = 0;
        for (int s = 0; s < ns; s++) {
            if (s == 4 && spp >= 6) {                                       // flat, evenly lit pixel: four samples and the denoiser are enough
                float am = a1 / 4, av = a2 / 4 - am * am, rm = r1 / 4, rv = r2 / 4 - rm * rm, im = d1 / 4, iv = d2 / 4 - im * im, nn = dot(sN, sN) / 16;
                if (av < 4e-5f + .0009f * am * am && rv < 2e-5f + .0025f * rm * rm && nn > .985f && iv < .03f * im * im + 2e-5f && sc < 4 * 2.5f) { ns = 4; break; } }
            if (s == spp - 1 && ns == spp && spp >= 6) { float n = float(s), im = d1 / n, iv = d2 / n - im * im, rm = r1 / n, rv = r2 / n - rm * rm; if (iv > .06f * im * im + 2e-4f || rv > .01f + .3f * rm * rm) ns = spp * 2; }   // shadow edges, steam, glints: double
            const V3 A0 = sA, R0s = sR;
            struct Acc { const V3 &A, &R, &A0, &R0; float &a1, &a2, &r1, &r2; ~Acc() { float a = lum(A - A0), r = lum(R - R0); a1 += a; a2 += a * a; r1 += r; r2 += r * r; } } acc{sA, sR, A0, R0s, a1, a2, r1, r2};
            Smp r{uint32_t(s), hash32(pi * 9781u + frame * 6271u)}; float u1, u2, l1, l2, tm, e, a, b, c, c2; r.two(u1, u2); r.two(l1, l2); r.two(tm, e); r.two(a, b); r.two(c, c2);
            V3 cp = w.cam.p, F = F0, Rr = R0, U = U0; float fv = w.cam.fov, fc = focusOf(w.cam), ap = w.cam.ap;
            if (w.blur) { cp = mix(cp, w.cam1.p, tm); F = norm(mix(w.cam.at, w.cam1.at, tm) - cp); Rr = norm(cross(F, mix(w.cam.up, w.cam1.up, tm))); U = cross(Rr, F); fv = mixf(fv, w.cam1.fov, tm); fc = mixf(fc, focusOf(w.cam1), tm); }
            float th = std::tan(fv * PI / 360), px = (2 * (x + u1) / W - 1) * th * W / H, py = (1 - 2 * (y + u2) / H) * th; V3 pd = F + Rr * px + U * py; float lr = std::sqrt(l1) * ap, la = 2 * PI * l2; V3 o = cp + Rr * (lr * std::cos(la)) + U * (lr * std::sin(la)), d = norm(cp + pd * fc - o);
            Hit h; int set; bool got = tr.hit(o, d, 1e-3f, h, CAM, set); float dist = got ? h.t : 60.f;
            if (!vl.empty() && lk.haze > 0) { const Light& L = w.lights[vl[s % vl.size()]]; float D = std::min(dist, 40.f), t = D * (std::fmod(s * .618034f, 1.f) * .999f + e * .12f); V3 p = o + d * t, ld; float ldist; V3 E = Tracer::toLight(L, p, a, b, ld, ldist); if (lum(E) > 1e-6f && !tr.blocked(p, ld, 1e-3f, ldist - 2e-3f)) { float g = .55f, cs = dot(d, ld), ph = (1 - g * g) / (4 * PI * std::pow(1 + g * g - 2 * g * cs, 1.5f)) + .03f; sV += E * (lk.haze * D * ph * float(vl.size()) * std::exp(-lk.haze * t)); } }
            if (!got) { V3 q = tr.sky(d); sR += q; sN += -d; sz += 1e3f; sc += ap * pxs / fc; if (w.blur) { V3 f = d * 1e4f; float z0 = dot(f, F0), z1 = dot(f, F1); sx += (dot(f, R1) / z1 - dot(f, R0) / z0) * pxs; sy -= (dot(f, U1) / z1 - dot(f, U0) / z0) * pxs; } continue; }
            const Mesh& M = (set ? w.moving : w.fixed)[h.mesh]; V3 hp = o + d * h.t; float z = std::max(.02f, dot(hp - cp, F)); sz += z; sc += ap * std::fabs(1 / fc - 1 / z) * pxs; float fog = lk.fog > 0 ? 1 - std::exp(-lk.fog * h.t) : 0; sR += lk.fogCol * fog; float cl = 1 - fog;
            if (w.blur) { V3 q0 = hp - w.cam.p, q1 = hp - w.cam1.p; float z0 = std::max(.05f, dot(q0, F0)), z1 = std::max(.05f, dot(q1, F1)); sx += (dot(q1, R1) / z1 - dot(q0, R0) / z0) * pxs; sy -= (dot(q1, U1) / z1 - dot(q0, U0) / z0) * pxs; }
            if (M.mask & HULL) { sR += lk.ink * cl; sN += -d; continue; }
            Surf q; tr.surf(o, d, h, set, q); V3 I, sp; V3 go = q.p + q.gn * 1e-3f;
            // light arriving by one bounce
            V3 bn = norm(q.n + sphereDir(a, b) * .999f); if (dot(bn, q.gn) < 0) bn = bn - q.gn * (2 * dot(bn, q.gn)); float e1, e2; r.two(e1, e2); Hit h2; int set2; h2.t = 1e4f;
            V3 bounce; if (tr.hit(go, bn, q.sbias, h2, GI, set2)) { Surf g; tr.surf(go, bn, h2, set2, g); bounce = g.alb * tr.direct(g.p, g.n, g.gn, e1, e2, c2, 1e-3f, false) + g.emi + g.alb * tr.sky(g.n) * (.18f * w.skyLight); } else bounce = tr.sky(bn) * w.skyLight;
            { float m = std::max({bounce.x, bounce.y, bounce.z}); if (m > 6) bounce = bounce * (6 / m); }
            if (q.toon) { // anime: step the key lights, keep everything else soft
                V3 amb = bounce + tr.direct(q.p, q.n, q.gn, a, b, c, q.sbias, true, true, SELF) , keyE; float rimv = 0;
                for (auto& L : w.lights) if (L.key) { V3 ld; float D; V3 E = Tracer::toLight(L, q.p, a, b, ld, D) * (1 / PI); if (lum(E) < 1e-5f) continue; float nl = dot(q.n, ld) + q.bias, k = smooth(-q.edge, q.edge, nl); if (k > 0 && tr.blocked(go, ld, q.sbias, D - 2e-3f, SELF)) k = 0; keyE += E * k; I += E * q.shade * ((1 - k) * w.keyLeak);
                    if (q.rim > 0) { float fr = std::pow(1 - std::fabs(dot(q.n, d)), 3.f) * smooth(-.25f, .55f, dot(d, ld)); if (fr > .02f && !tr.blocked(go, ld, q.sbias, D - 2e-3f, SELF)) rimv += fr, sp += E * (fr * q.rim); } }
                I += keyE + amb * mix(q.shade, V3{1, 1, 1}, .45f);
            } else { I = bounce + tr.direct(q.p, q.n, q.gn, a, b, c, q.sbias, true);              // fills share one ray; every key light gets its own, so cast shadows stay crisp
                float k1, k2; r.two(k1, k2); for (auto& L : w.lights) if (L.key) { V3 ld; float D; V3 E = Tracer::toLight(L, q.p, k1, k2, ld, D); float g = dot(ld, q.n); if (g > 0 && dot(ld, q.gn) > 0 && lum(E) > 1e-5f && !tr.blocked(go, ld, q.sbias, D - 2e-3f)) I += E * (g / PI); } }
            float cs = std::max(0.f, -dot(d, q.n)), fr = 0;
            if (q.f0 > 0) { fr = q.f0 + (1 - q.f0) * std::pow(1 - cs, 5.f) * (1 - q.rough); V3 nn = norm(q.n + sphereDir(e1, e2) * (q.rough * q.rough * .5f)), rd = d - nn * (2 * dot(d, nn)); if (dot(rd, q.gn) < 0) rd = rd - q.gn * (2 * dot(rd, q.gn)); float pr = std::min(1.f, fr * 5); if (e < pr) { Hit h3; int s3; h3.t = 1e4f; V3 L; float lt = 1e4f; bool lit = false;
                    for (auto& Lg : w.lights) { if (Lg.ty == Light::RECT) { float cc = dot(rd, Lg.n); if (cc > -1e-4f) continue; float t = dot(Lg.c - go, Lg.n) / cc; V3 v = go + rd * t - Lg.c; if (t > 0 && t < lt && std::fabs(dot(v, Lg.u)) < dot(Lg.u, Lg.u) && std::fabs(dot(v, Lg.v)) < dot(Lg.v, Lg.v)) lt = t, L = Lg.e, lit = true; } else if (Lg.ty == Light::SPHERE) { V3 v = Lg.c - go; float bb = dot(v, rd), cc = dot(v, v) - bb * bb; if (bb > 0 && cc < Lg.r * Lg.r && bb < lt) lt = bb, L = Lg.e, lit = true; } }
                    h3.t = lt; V3 R; if (tr.hit(go, rd, 1e-3f, h3, GI, s3)) { Surf g; tr.surf(go, rd, h3, s3, g); R = g.alb * (tr.direct(g.p, g.n, g.gn, a, b, c2, 1e-3f, false) + tr.sky(g.n) * (.4f * w.skyLight)) + g.emi; } else R = lit ? L : tr.sky(rd); float mx = std::max({R.x, R.y, R.z}); if (mx > 12) R = R * (12 / mx); sp += R * (fr / pr); } }
            V3 A = q.alb * (cl * (1 - fr)); sI += I; sA += A; { float q1 = std::max(0.f, lum(I - bounce)); d1 += q1; d2 += q1 * q1; } sN += q.n; float lu = I.x + I.y + I.z; m1 += lu; m2 += lu * lu; sR += (sp + q.emi) * cl;
        }
        float k = 1.f / ns; irr[pi] = sI * k; alb[pi] = sA * k; nrm[pi] = sN * k; rest[pi] = sR * k; vol[pi] = sV * k; m1 *= k; var[pi] = std::sqrt(std::max(0.f, m2 * k - m1 * m1) * k) + .015f * m1 + 1e-4f; coc[pi] = std::min(60.f, sc * k); zed[pi] = sz * k; mvx[pi] = clampf(sx * k, -120, 120); mvy[pi] = clampf(sy * k, -120, 120);
    }
    { std::vector<float> v2(N);                                            // a pixel that got lucky with low variance must not refuse its neighbours
        #pragma omp parallel for
        for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { float m = 0, s = 0; int n = 0; for (int j = -2; j <= 2; j++) for (int i = -2; i <= 2; i++) { int X = x + i, Y = y + j; if (X < 0 || Y < 0 || X >= W || Y >= H) continue; float v = var[Y * W + X]; m = std::max(m, v); s += v; n++; } v2[y * W + x] = std::max(var[y * W + x], .5f * (m + s / n)); }
        var.swap(v2); }
    double tt1 = omp_get_wtime();
    for (int it = 0; it < 4; it++) { int st = 1 << it;                     // edge-aware denoise of light only; colour, lines and highlights untouched
        #pragma omp parallel for
        for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { int c = y * W + x; V3 A = irr[c], s = A; float ww = 1, lc = A.x + A.y + A.z, sd = 1 / (var[c] * (it ? 1.5f : 2.6f)); for (int j = -1; j <= 1; j++) for (int i = -1; i <= 1; i++) { int X = x + i * st, Y = y + j * st; if ((!i && !j) || X < 0 || Y < 0 || X >= W || Y >= H) continue; int q = Y * W + X; V3 dn = nrm[q] - nrm[c], B = irr[q], da = alb[q] - alb[c]; float dl = (B.x + B.y + B.z - lc) * sd, dz = (zed[q] - zed[c]) / (zed[c] * .03f * st + 1e-3f), g = std::exp(-dot(dn, dn) * 18 - dl * dl * .5f - dot(da, da) * 6 - dz * dz * .5f) * ((i && j) ? .5f : .75f); s += B * g; ww += g; } tmp[c] = s * (1 / ww); }
        irr.swap(tmp); }
    if (lk.haze > 0 && !vl.empty()) for (int k = 0; k < 3; k++) blurBox(vol, W, H, std::max(1, 5 * W / 1920));
    for (int i = 0; i < N; i++) img[i] = irr[i] * alb[i] + rest[i];
    for (int pass = 0; pass < 3; pass++) {                                 // reconstruct known lens / camera-motion blur
        std::vector<float> sg(N); float all = 0; for (int i = 0; i < N; i++) { sg[i] = pass ? coc[i] * .36f : std::hypot(mvx[i], mvy[i]) * .16f; all = std::max(all, sg[i]); } if (all < .4f) continue;
        const int B = 32; int bw = (W + B - 1) / B, bh = (H + B - 1) / B; std::vector<float> bm(bw * bh); for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { float& m = bm[y / B * bw + x / B]; m = std::max(m, sg[y * W + x]); }
        #pragma omp parallel for schedule(dynamic, 8)
        for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { int c = y * W + x; float mx = 0; for (int j = -1; j <= 1; j++) for (int i = -1; i <= 1; i++) { int X = x / B + i, Y = y / B + j; if (X >= 0 && Y >= 0 && X < bw && Y < bh) mx = std::max(mx, bm[Y * bw + X]); } if (mx < .35f) { tmp[c] = img[c]; continue; }
            float l = std::hypot(mvx[c], mvy[c]), dx = pass == 1, dy = pass == 2; if (!pass) dx = l > 1e-3f ? mvx[c] / l : 1, dy = l > 1e-3f ? mvy[c] / l : 0; float w0 = 1 / std::max(sg[c], .3f), ww = w0; V3 s = img[c] * w0; int R = int(std::min(40.f, std::ceil((pass ? mx : std::min(mx, sg[c] * 1.6f)) * 2.2f)));
            for (int k = -R; k <= R; k++) { if (!k) continue; int X = int(std::lround(x + dx * k)), Y = int(std::lround(y + dy * k)); if (X < 0 || Y < 0 || X >= W || Y >= H) continue; int q = Y * W + X; if (pass && zed[q] > zed[c] * 1.08f && sg[c] < sg[q]) continue; float sq = std::max(sg[q], .3f), g = std::exp(-.5f * k * k / (sq * sq)) / sq; s += img[q] * g; ww += g; } tmp[c] = s * (1 / ww); }
        img.swap(tmp); }
    for (int i = 0; i < N; i++) img[i] = (img[i] + vol[i]) * lk.expo;
    int bw = W / 4, bh = H / 4; std::vector<V3> hi(bw * bh), so(bw * bh), sum(bw * bh); for (int y = 0; y < bh; y++) for (int x = 0; x < bw; x++) { V3 a, b; for (int j = 0; j < 4; j++) for (int i = 0; i < 4; i++) { V3 c = img[(y * 4 + j) * W + x * 4 + i]; float l = std::max({c.x, c.y, c.z}); c = c * std::min(1.f, 8 / (l + 1e-6f)); b += c; a += c * smooth(lk.bloomAt * .7f, lk.bloomAt * 1.8f, l); } hi[y * bw + x] = a * (1 / 16.f); so[y * bw + x] = b * (1 / 16.f); }
    for (int l = 0; l < 4; l++) { int r = std::max(1, (2 << l) * W / 1920); for (int k = 0; k < 2; k++) blurBox(hi, bw, bh, r); for (int i = 0; i < bw * bh; i++) sum[i] += hi[i] * (lk.bloom * .25f); } for (int k = 0; k < 2; k++) blurBox(so, bw, bh, std::max(1, 6 * W / 1920));
    out.resize(N * 3);
    #pragma omp parallel for
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { float gx = clampf((x + .5f) / 4 - .5f, 0, bw - 1.001f), gy = clampf((y + .5f) / 4 - .5f, 0, bh - 1.001f); int ix = int(gx), iy = int(gy); gx -= ix; gy -= iy; auto bi = [&](const std::vector<V3>& a) { return mix(mix(a[iy * bw + ix], a[iy * bw + ix + 1], gx), mix(a[(iy + 1) * bw + ix], a[(iy + 1) * bw + ix + 1], gx), gy); };
        V3 c = img[y * W + x] + bi(sum), g = bi(so); for (int k = 0; k < 3; k++) c[k] = mixf(c[k], std::max(c[k], g[k]), lk.diffusion * 2.5f) ; float nx = 2.f * x / W - 1, ny = 2.f * y / H - 1, vg = 1 - lk.vignette * smooth(.5f, 1.9f, nx * nx + ny * ny); c = c * lk.tint * vg; uint32_t hs = hash32(uint32_t(y * W + x) * 3u + frame * 7919u); float gr = hashf(hs) + hashf(hs + 1) - 1;
        for (int k = 0; k < 3; k++) c[k] = std::pow(aces(std::max(0.f, c[k]) * .8f), 1 / 2.2f); float L = .3f * c.x + .6f * c.y + .1f * c.z; for (int k = 0; k < 3; k++) { float v = L + (c[k] - L) * lk.sat; v = (v - .5f) * lk.contrast + .5f + lk.lift[k] * (1 - v); v = (v + gr * lk.grain * (.4f + v)) * lk.fade; out[(y * W + x) * 3 + k] = uint8_t(clampf(v * 255 + hashf(hs + 2 + k), 0, 255)); } }
    w.moving.resize(nm); if (getenv("TIMING")) printf("  trace %.2f post %.2f\n", tt1 - tt0, omp_get_wtime() - tt1);
}
int filmMain(int argc, char** argv, const std::vector<ShotDef>& shots) {
    if (argc < 6) { fprintf(stderr, "film <outdir> <width> <spp> <f0> <f1> [step]\n"); for (size_t i = 0; i < shots.size(); i++) fprintf(stderr, "  %zu %-14s frames %d-%d\n", i + 1, shots[i].name, int(std::lround(shots[i].t0 * 24)), int(std::lround(shots[i].t1 * 24)) - 1); return 1; }
    std::string dir = argv[1]; int W = atoi(argv[2]), H = int(W / 2.4f + .5f) / 2 * 2, spp = atoi(argv[3]), f0 = atoi(argv[4]), f1 = atoi(argv[5]), st = argc > 6 ? atoi(argv[6]) : 1, cur = -1; static World w; std::vector<uint8_t> rgb;
    for (int f = f0; f < f1; f += st) { float t = f / 24.f; int s = -1; for (size_t i = 0; i < shots.size(); i++) if (f >= std::lround(shots[i].t0 * 24) && f < std::lround(shots[i].t1 * 24)) s = int(i); if (s < 0) continue; double a = omp_get_wtime(); bool nw = s != cur; if (nw) { w.clear(); shots[s].setup(w); cur = s; }
        w.moving.clear(); w.blur = false; w.t = t; World::now = t; shots[s].frame(w, t - shots[s].t0, t); renderFrame(w, W, H, spp, f, rgb, nw);
        char nm[600]; snprintf(nm, sizeof nm, "%s/f%04d.ppm", dir.c_str(), f); std::string p = std::string(nm) + ".part"; FILE* o = fopen(p.c_str(), "wb"); if (!o) return 2; fprintf(o, "P6 %d %d 255\n", W, H); fwrite(rgb.data(), 1, rgb.size(), o); fclose(o); rename(p.c_str(), nm); printf("f%d %s %.2fs\n", f, shots[s].name, omp_get_wtime() - a); fflush(stdout); }
    return 0;
}
