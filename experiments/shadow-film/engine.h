// SHADOW film engine: CPU ray tracer with anime shading. No third-party libraries.
// Units: metres. Y up. Right-handed. Colours: linear.
#pragma once
#include <immintrin.h>
#include <omp.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <string>
#include <vector>
constexpr float PI = 3.14159265358979f;
struct V3 { float x = 0, y = 0, z = 0; float& operator[](int i) { return (&x)[i]; } float operator[](int i) const { return (&x)[i]; } };
inline V3 operator+(V3 a, V3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
inline V3 operator-(V3 a, V3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
inline V3 operator-(V3 a) { return {-a.x, -a.y, -a.z}; }
inline V3 operator*(V3 a, V3 b) { return {a.x * b.x, a.y * b.y, a.z * b.z}; }
inline V3 operator*(V3 a, float s) { return {a.x * s, a.y * s, a.z * s}; }
inline V3 operator*(float s, V3 a) { return a * s; }
inline V3& operator+=(V3& a, V3 b) { return a = a + b; }
inline float dot(V3 a, V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline V3 cross(V3 a, V3 b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
inline float len(V3 a) { return std::sqrt(dot(a, a)); }
inline V3 norm(V3 a) { return a * (1.f / std::max(1e-12f, len(a))); }
inline float clampf(float x, float a = 0, float b = 1) { return x < a ? a : x > b ? b : x; }
inline float mixf(float a, float b, float t) { return a + (b - a) * t; }
inline V3 mix(V3 a, V3 b, float t) { return a + (b - a) * t; }
inline float smooth(float a, float b, float x) { x = clampf((x - a) / (b - a)); return x * x * (3 - 2 * x); }
inline float ease(float x) { x = clampf(x); return x * x * x * (x * (x * 6 - 15) + 10); }
inline float lum(V3 c) { return .2126f * c.x + .7152f * c.y + .0722f * c.z; }
inline V3 hex(uint32_t h) { auto f = [](int v) { return std::pow(v / 255.f, 2.2f); }; return {f(h >> 16 & 255), f(h >> 8 & 255), f(h & 255)}; }  // sRGB hex -> linear
// ---- deterministic noise
inline uint32_t hash32(uint32_t x) { x ^= x >> 16; x *= 0x7feb352du; x ^= x >> 15; x *= 0x846ca68bu; x ^= x >> 16; return x; }
inline float hashf(uint32_t x) { return (hash32(x) >> 8) * (1.f / 16777216.f); }
inline float hash3(int x, int y, int z) { return hashf(uint32_t(x) * 73856093u ^ uint32_t(y) * 19349663u ^ uint32_t(z) * 83492791u); }
inline float vnoise(V3 p) {                                             // value noise, 0..1 (eight lattice corners hashed at once)
    float fx = std::floor(p.x), fy = std::floor(p.y), fz = std::floor(p.z), a = p.x - fx, b = p.y - fy, c = p.z - fz; int X = int(fx), Y = int(fy), Z = int(fz);
    uint32_t x0 = uint32_t(X) * 73856093u, x1 = x0 + 73856093u, y0 = uint32_t(Y) * 19349663u, y1 = y0 + 19349663u, z0 = uint32_t(Z) * 83492791u, z1 = z0 + 83492791u;
    __m256i h = _mm256_setr_epi32(x0 ^ y0 ^ z0, x1 ^ y0 ^ z0, x0 ^ y1 ^ z0, x1 ^ y1 ^ z0, x0 ^ y0 ^ z1, x1 ^ y0 ^ z1, x0 ^ y1 ^ z1, x1 ^ y1 ^ z1);
    h = _mm256_xor_si256(h, _mm256_srli_epi32(h, 16)); h = _mm256_mullo_epi32(h, _mm256_set1_epi32(0x7feb352d)); h = _mm256_xor_si256(h, _mm256_srli_epi32(h, 15)); h = _mm256_mullo_epi32(h, _mm256_set1_epi32(int(0x846ca68bu))); h = _mm256_xor_si256(h, _mm256_srli_epi32(h, 16));
    __m256 f = _mm256_mul_ps(_mm256_cvtepi32_ps(_mm256_srli_epi32(h, 8)), _mm256_set1_ps(1.f / 16777216.f));
    a = a * a * (3 - 2 * a); b = b * b * (3 - 2 * b); c = c * c * (3 - 2 * c);
    __m128 lo = _mm256_castps256_ps128(f), hi = _mm256_extractf128_ps(f, 1), q = _mm_add_ps(lo, _mm_mul_ps(_mm_sub_ps(hi, lo), _mm_set1_ps(c)));   // along z
    __m128 r = _mm_add_ps(q, _mm_mul_ps(_mm_sub_ps(_mm_movehl_ps(q, q), q), _mm_set1_ps(b))); float u = _mm_cvtss_f32(r), v = _mm_cvtss_f32(_mm_shuffle_ps(r, r, 1)); return u + (v - u) * a;   // y, then x
}
inline float fbm(V3 p, int o = 4) { float s = 0, a = .5f, n = 0; for (; o--; p = p * 2.03f + V3{17.1f, 3.7f, 9.2f}, a *= .5f) s += a * vnoise(p), n += a; return s / n; }
// ---- transforms
struct M4 { V3 x{1, 0, 0}, y{0, 1, 0}, z{0, 0, 1}, t;                      // basis columns + translation
    V3 dir(V3 v) const { return x * v.x + y * v.y + z * v.z; } V3 pt(V3 v) const { return dir(v) + t; }
    V3 idir(V3 v) const { return {dot(v, x), dot(v, y), dot(v, z)}; } V3 ipt(V3 v) const { return idir(v - t); } };   // inverse for rigid transforms
inline M4 operator*(const M4& a, const M4& b) { return {a.dir(b.x), a.dir(b.y), a.dir(b.z), a.pt(b.t)}; }
inline M4 T(V3 t) { M4 m; m.t = t; return m; }
inline M4 S(V3 s) { return {{s.x, 0, 0}, {0, s.y, 0}, {0, 0, s.z}, {}}; }
inline M4 R(V3 axis, float a) { axis = norm(axis); float c = std::cos(a), s = std::sin(a); auto r = [&](V3 v) { return v * c + cross(axis, v) * s + axis * (dot(axis, v) * (1 - c)); }; return {r({1, 0, 0}), r({0, 1, 0}), r({0, 0, 1}), {}}; }
inline M4 Rx(float a) { return R({1, 0, 0}, a); } inline M4 Ry(float a) { return R({0, 1, 0}, a); } inline M4 Rz(float a) { return R({0, 0, 1}, a); }
inline M4 frameTo(V3 p, V3 dir, V3 up = {0, 1, 0}) { V3 y = norm(dir), x = norm(std::fabs(dot(y, norm(up))) > .999f ? cross(y, V3{1, 0, .01f}) : cross(y, up)), z = cross(x, y); return {x, y, z, p}; }   // local Y points along dir

// ---- surfaces and materials
struct Surf {
    V3 p, n, gn, o, on, d; float u = 0, v = 0; V3 c;                    // in: world pos, shading & geometric normal, REST-pose pos & normal, view dir, uv, vertex colour
    const float* prm = nullptr;                                         // in: per-mesh parameters (Mesh::prm), e.g. face expression
    V3 alb{.7f, .7f, .7f}, emi; float rough = .6f, f0 = .0f;            // out: albedo, emission, roughness, specular reflectance (0 = no reflection ray)
    bool toon = false; V3 shade{.62f, .55f, .72f}; float edge = .06f;   // out: anime two-tone shading, shadow tint (multiplies albedo), terminator softness
    float bias = 0; float rim = 0; float sbias = 2e-3f;                 // out: terminator shift (-.5..+.5 = more shadow..more light), rim-light strength, shadow-ray start offset
};
using Shader = void (*)(Surf&);
enum : int { CAM = 1, SHADOW = 2 /* casts onto sets */, GI = 4, HULL = 8, SELF = 16 /* casts onto toon characters */, ALL = 23 };
struct Mesh {
    std::vector<V3> P, N, O, On, C; std::vector<float> U, V;            // world pos/normal, rest pos/normal, colour, uv
    struct Tri { int a, b, c; }; std::vector<Tri> F;
    Shader sh = nullptr; int mask = ALL; float ink = 0;                 // ink > 0: outline width in PIXELS at 1920 wide
    std::vector<float> inkW;                                            // optional per-vertex ink width multiplier
    std::vector<float> prm;
    std::vector<uint8_t> Bi; std::vector<float> Bw;                     // skin: 4 bone ids + 4 weights per vertex
    int add(V3 p, V3 n, float u = 0, float v = 0, V3 c = {1, 1, 1}) { P.push_back(p); N.push_back(n); O.push_back(p); On.push_back(n); C.push_back(c); U.push_back(u); V.push_back(v); return int(P.size()) - 1; }
    void tri(int a, int b, int c) { F.push_back({a, b, c}); }
    void quad(int a, int b, int c, int d) { tri(a, b, c); tri(a, c, d); }
    void append(const Mesh& m, const M4& x = {}) {                       // instance m into this mesh (rest pos stays m's own)
        int k = int(P.size()); M4 it = x; V3 c = cross(x.x, x.y); float det = dot(c, x.z); it.x = cross(x.y, x.z); it.y = cross(x.z, x.x); it.z = c; if (det < 0) it.x = -it.x, it.y = -it.y, it.z = -it.z;
        for (size_t i = 0; i < m.P.size(); i++) { P.push_back(x.pt(m.P[i])); N.push_back(norm(it.dir(m.N[i]))); O.push_back(m.O[i]); On.push_back(m.On[i]); C.push_back(m.C[i]); U.push_back(m.U[i]); V.push_back(m.V[i]); }
        for (auto f : m.F) det < 0 ? F.push_back({f.a + k, f.c + k, f.b + k}) : F.push_back({f.a + k, f.b + k, f.c + k});
    }
    void rest() { O = P; On = N; }                                       // make the current pose the rest pose (object-space texturing in world units)
    void smoothNormals() { std::fill(N.begin(), N.end(), V3{}); for (auto f : F) { V3 g = cross(P[f.b] - P[f.a], P[f.c] - P[f.a]); N[f.a] += g; N[f.b] += g; N[f.c] += g; } for (auto& n : N) n = norm(n); }
};
// ---- modelling helpers. All produce outward-facing (counter-clockwise) triangles.
Mesh box(V3 lo, V3 hi, float bevel = 0);
Mesh lathe(const std::vector<std::pair<float, float>>& rY, int seg = 32);                 // profile (radius, y), bottom to top
Mesh tube(const std::vector<V3>& path, const std::vector<float>& rad, int seg = 10, float flat = 1, V3 up = {0, 1, 0});   // swept, tapered; flat < 1 squashes along the binormal
Mesh ball(V3 c, V3 r, int seg = 24);
Mesh grid(int nx, int ny, const std::function<V3(float, float)>& f);                      // surface f(u,v), u,v in 0..1; normal = du x dv
Mesh sdfMesh(const std::function<float(V3)>& f, V3 lo, V3 hi, float voxel);               // surface-nets isosurface, normals from the gradient
// ---- SDF toolkit
inline float smin(float a, float b, float k) { float h = std::max(k - std::fabs(a - b), 0.f) / k; return std::min(a, b) - h * h * k * .25f; }
inline float smax(float a, float b, float k) { return -smin(-a, -b, k); }
inline float sdSphere(V3 p, float r) { return len(p) - r; }
inline float sdEll(V3 p, V3 r) { V3 a{p.x / r.x, p.y / r.y, p.z / r.z}, b{a.x / r.x, a.y / r.y, a.z / r.z}; float k = len(a), l = len(b); return l < 1e-6f ? -std::min({r.x, r.y, r.z}) : k * (k - 1) / l; }
inline float sdCap(V3 p, V3 a, V3 b, float ra, float rb) { V3 q = p - a, d = b - a; float h = clampf(dot(q, d) / dot(d, d)); return len(q - d * h) - mixf(ra, rb, h); }   // tapered capsule
inline float sdBox(V3 p, V3 h, float r = 0) { V3 q{std::fabs(p.x) - h.x + r, std::fabs(p.y) - h.y + r, std::fabs(p.z) - h.z + r}; return len({std::max(q.x, 0.f), std::max(q.y, 0.f), std::max(q.z, 0.f)}) + std::min(std::max({q.x, q.y, q.z}), 0.f) - r; }

// ---- lights, camera, look
struct Light { enum Ty { SUN, RECT, SPHERE } ty = SUN; V3 c, u, v, n, e; float r = .02f; bool key = false, vol = false; };
// SUN: n = direction the light travels, e = irradiance facing it, r = angular radius (rad). RECT: centre, half-vectors u,v, n = facing, e = radiance. SPHERE: centre, r, e = radiance.
// key: anime shading steps on this light. vol: scatters in the haze (light shafts).
inline Light sun(V3 travel, V3 e, float r = .01f) { Light l; l.n = norm(travel); l.e = e; l.r = r; l.key = true; return l; }
inline Light rect(V3 c, V3 to, float hw, float hh, V3 e) { Light l; l.ty = Light::RECT; l.c = c; l.n = norm(to - c); V3 a = norm(cross(std::fabs(l.n.y) > .99f ? V3{1, 0, 0} : V3{0, 1, 0}, l.n)); l.u = a * hw; l.v = cross(l.n, a) * hh; l.e = e; return l; }
inline Light bulb(V3 c, float r, V3 e) { Light l; l.ty = Light::SPHERE; l.c = c; l.r = r; l.e = e; return l; }
struct Camera { V3 p{0, 1.5f, 4}, at{0, 1.4f, 0}, up{0, 1, 0}; float fov = 35 /* VERTICAL degrees */, focus = 0 /* 0 = distance to at */, ap = 0 /* lens radius, m */; };
struct Look {
    V3 fogCol{.5f, .6f, .8f}; float fog = 0;                            // distance fog density per metre
    float haze = 0;                                                     // scattering density per metre for vol lights (light shafts)
    float expo = 1, bloom = .5f, bloomAt = 1.0f, diffusion = .12f;      // diffusion: soft anime glow over everything
    float sat = 1.08f, contrast = 1.06f, vignette = .25f, grain = .012f; V3 lift, tint{1, 1, 1}; float fade = 1;   // fade 0 = black
    V3 ink{.012f, .009f, .022f};
};
struct World {
    std::vector<Mesh> fixed, moving;                                    // fixed: built once per shot (setup). moving: cleared and refilled every frame.
    std::vector<Light> lights; Camera cam, cam1; bool blur = false;     // set cam1 + blur=true for camera motion blur (cam -> cam1 over the shutter)
    Look look; V3 (*sky)(V3 dir, float t) = nullptr; float skyLight = 1, keyLeak = .22f;  // skyLight scales the sky's contribution to lighting only
    float t = 0;                                                        // film time in seconds, for shaders that need it: use World::now
    static inline float now = 0;
    void clear() { *this = World(); }
};
struct ShotDef { const char* name; float t0, t1; void (*setup)(World&); void (*frame)(World&, float local, float global); };
void renderFrame(World& w, int W, int H, int spp, int frame, std::vector<uint8_t>& rgb, bool rebuildFixed);
int filmMain(int argc, char** argv, const std::vector<ShotDef>& shots);   // film <outdir> <width> <spp> <f0> <f1> [step]   (24 fps, aspect 2.4)
