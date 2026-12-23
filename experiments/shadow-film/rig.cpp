// SHADOW film: the rig. Skeleton, IK, walk cycle, SDF-sculpted bodies and clothes, dual-quaternion skinning, cel shaders with drawn folds.
//
// Two poses matter here. The CANONICAL pose (every Pose::rot = 0) has arms and legs hanging straight down, all bone frames aligned with character space.
// The BIND pose is the A-pose the meshes are sculpted in. Skinning maps bind -> posed; Pose rotations are measured from canonical.
#include "character.h"
namespace {
constexpr float DEG = PI / 180;
// ============================================================ skeleton
// extra skin-only bones: twist spreaders and third phalanges
enum { UP0 = BONES, FO1, FO2, TH0, THUMB3, IDX3, MID3, RNG3, PNK3, XSIDE = 9, NB = BONES + 18 };
inline int xb(int b, int s) { return b + XSIDE * s; }                    // extra bone b on side s
constexpr int ARMN = CLAV_R - CLAV_L, LEGN = THIGH_R - THIGH_L;
inline int ab(int b, int s) { return b + ARMN * s; } inline int lb(int b, int s) { return b + LEGN * s; }
const int PARENT[BONES] = {-1, HIPS, SPINE, CHEST, NECK,
    CHEST, CLAV_L, UPARM_L, FOREARM_L, HAND_L, THUMB1_L, HAND_L, INDEX1_L, HAND_L, MIDDLE1_L, HAND_L, RING1_L, HAND_L, PINKY1_L,
    CHEST, CLAV_R, UPARM_R, FOREARM_R, HAND_R, THUMB1_R, HAND_R, INDEX1_R, HAND_R, MIDDLE1_R, HAND_R, RING1_R, HAND_R, PINKY1_R,
    HIPS, THIGH_L, SHIN_L, FOOT_L, HIPS, THIGH_R, SHIN_R, FOOT_R};
// hand landmarks in left-hand space: fingers -Y, palm -X, thumb +Z (metres, Yassine's size)
struct Finger { V3 base; float l[3], r[4], fan; };
const Finger FING[4] = {{{.001f, -.0865f, .0285f}, {.0415f, .0250f, .0185f}, {.0100f, .0088f, .0078f, .0062f}, -7.5f * DEG},
    {{.003f, -.0905f, .0088f}, {.0455f, .0285f, .0195f}, {.0102f, .0090f, .0079f, .0063f}, -1.5f * DEG},
    {{.002f, -.0865f, -.0108f}, {.0425f, .0265f, .0190f}, {.0096f, .0085f, .0075f, .0060f}, 5.f * DEG},
    {{-.001f, -.0785f, -.0285f}, {.0335f, .0200f, .0170f}, {.0086f, .0074f, .0066f, .0053f}, 13.f * DEG}};
const V3 TH_B[4] = {{-.006f, -.020f, .019f}, {-.013f, -.053f, .0455f}, {-.0165f, -.0815f, .0610f}, {-.0185f, -.1060f, .0690f}};    // bind: open thumb
const V3 TH_R[4] = {{-.006f, -.020f, .019f}, {-.021f, -.055f, .0400f}, {-.0290f, -.0865f, .0460f}, {-.0340f, -.1130f, .0440f}};    // relaxed
const V3 TH_F[4] = {{-.006f, -.020f, .019f}, {-.0175f, -.055f, .0445f}, {-.0475f, -.0665f, .0425f}, {-.0565f, -.0725f, .0180f}};    // wrapped over the fist
struct Skel { V3 J[BONES]; float up, fo, th, sh, hs, ank, A, splay; M4 bind[NB]; V3 armS, armD, armO; };
M4 euler(V3 r) { return Ry(r.y) * Rx(r.x) * Rz(r.z); }
M4 minRot(V3 a, V3 b) { a = norm(a); b = norm(b); V3 c = cross(a, b); float s = len(c), d = dot(a, b); if (s < 1e-6f) return d > 0 ? M4{} : Rx(PI); return R(c, std::atan2(s, d)); }
M4 rotOnly(M4 m) { m.t = {}; return m; }
const Skel& skel(Who w) {
    static Skel K[2]; static bool ok = [] {
        for (int w = 0; w < 2; w++) { Skel& k = K[w]; bool y = w == YASSINE;
            float hip = y ? .930f : .835f, sx = y ? .166f : .137f, sy = y ? 1.364f : 1.226f, hx = y ? .086f : .082f;
            k.up = y ? .285f : .255f; k.fo = y ? .258f : .232f; k.th = y ? .437f : .385f; k.sh = y ? .408f : .370f; k.hs = y ? 1.f : .93f; k.ank = y ? .085f : .080f; k.A = 38 * DEG; k.splay = 4 * DEG;
            V3* J = k.J; J[HIPS] = {0, hip + .03f, 0}; J[SPINE] = {0, y ? 1.045f : .950f, -.012f}; J[CHEST] = {0, y ? 1.19f : 1.08f, -.018f}; J[NECK] = {0, y ? 1.445f : 1.312f, -.022f}; J[HEAD] = {0, y ? 1.560f : 1.413f, .004f};
            for (int s = 0; s < 2; s++) { float q = s ? -1 : 1; J[ab(CLAV_L, s)] = {q * .03f, sy + .012f, .005f}; J[ab(UPARM_L, s)] = {q * sx, sy, -.010f}; J[ab(FOREARM_L, s)] = {q * sx, sy - k.up, -.010f}; V3 h{q * sx, sy - k.up - k.fo, -.010f}; J[ab(HAND_L, s)] = h;
                auto m = [&](V3 v) { return h + V3{q * v.x, v.y, v.z} * k.hs; }; J[ab(THUMB1_L, s)] = m(TH_B[0]); J[ab(THUMB2_L, s)] = m(TH_B[1]);
                for (int f = 0; f < 4; f++) J[ab(INDEX1_L + 2 * f, s)] = m(FING[f].base), J[ab(INDEX2_L + 2 * f, s)] = m(FING[f].base + V3{0, -FING[f].l[0], 0});
                J[lb(THIGH_L, s)] = {q * hx, hip, 0}; J[lb(SHIN_L, s)] = {q * hx, hip - k.th, 0}; J[lb(FOOT_L, s)] = {q * hx, hip - k.th - k.sh, 0}; J[lb(TOE_L, s)] = {q * hx, .022f, y ? .118f : .108f}; }
            M4* B = k.bind; for (int i = 0; i < BONES; i++) { int p = PARENT[i]; M4 r; for (int s = 0; s < 2; s++) { float q = s ? -1 : 1; if (i == ab(UPARM_L, s)) r = Rz(q * k.A); if (i == lb(THIGH_L, s)) r = Rz(q * k.splay); if (i == lb(FOOT_L, s)) r = Rz(-q * k.splay); for (int f = 0; f < 4; f++) if (i == ab(INDEX1_L + 2 * f, s)) r = Rx(FING[f].fan); }
                B[i] = p < 0 ? T(J[i]) * r : B[p] * T(J[i] - J[p]) * r; }
            for (int s = 0; s < 2; s++) { float q = s ? -1 : 1; B[xb(UP0, s)] = B[ab(UPARM_L, s)]; B[xb(FO1, s)] = B[xb(FO2, s)] = B[ab(FOREARM_L, s)]; B[xb(TH0, s)] = B[lb(THIGH_L, s)];
                B[xb(THUMB3, s)] = B[ab(HAND_L, s)] * T(V3{q * TH_B[2].x, TH_B[2].y, TH_B[2].z} * k.hs); for (int f = 0; f < 4; f++) B[xb(IDX3 + f, s)] = B[ab(INDEX2_L + 2 * f, s)] * T({0, -FING[f].l[1] * k.hs, 0}); }
            k.armS = B[UPARM_L].t; k.armD = -B[UPARM_L].y; k.armO = B[UPARM_L].x; }
        return true; }(); (void)ok; return K[w];
}
// ============================================================ solve
struct Full { M4 b[NB]; float bend[4] = {0, 0, 0, 0}; };                 // elbow L,R and knee L,R flexion in radians
float softReach(float d, float L, float soft) { float m = L * .999f, s = L * soft, a = m - s; return d <= a ? d : a + s * (1 - std::exp(-(d - a) / s)); }
// two-bone IK. knee = true: the joint folds like a knee, else like an elbow. Returns frames whose -Y runs down the limb.
void ik2(V3 S, V3 target, V3 pole, float l1, float l2, bool knee, M4& A, M4& B, V3& end) {
    V3 D = target - S; float d0 = std::max(len(D), 1e-4f), d = std::max(softReach(d0, l1 + l2, knee ? .015f : .035f), std::fabs(l1 - l2) * 1.02f + .06f); D = D * (1 / d0); V3 p = pole - S; p = p - D * dot(p, D); if (len(p) < 1e-4f) p = knee ? V3{0, 0, 1} : V3{0, 0, -1}; p = norm(p - D * dot(p, D));
    float c = clampf((l1 * l1 + d * d - l2 * l2) / (2 * l1 * d), -1, 1), s = std::sqrt(1 - c * c); V3 E = S + D * (l1 * c) + p * (l1 * s); end = S + D * d; V3 u = norm(E - S), f = norm(end - E);
    V3 x = norm(knee ? cross(p, D) : cross(D, p)); A.x = x; A.y = -u; A.z = cross(x, A.y); A.t = S; B.x = x; B.y = -f; B.z = cross(x, B.y); B.t = E;
}
float twistY(const M4& m) { return std::atan2(m.z.x - m.x.z, m.x.x + m.z.z); }   // rotation about Y closest to m
Full solveAll(Who who, const Pose& p) {
    const Skel& K = skel(who); Full F; M4* b = F.b; const V3* J = K.J; auto child = [&](int i, V3 r) { b[i] = b[PARENT[i]] * T(J[i] - J[PARENT[i]]) * euler(r); };
    b[HIPS] = p.root * T(J[HIPS] + p.hips) * euler(p.rot[HIPS]); child(SPINE, p.rot[SPINE]); child(CHEST, p.rot[CHEST]); child(NECK, p.rot[NECK]); child(HEAD, p.rot[HEAD]);
    if (p.lookOn && p.lookAmt > 0) { const M4& C = b[CHEST]; V3 from = b[HEAD].pt({0, .06f, .02f}), d = C.idir(norm(p.look - from)); float yaw = clampf(std::atan2(d.x, d.z), -78 * DEG, 78 * DEG) * p.lookAmt, pit = clampf(-std::atan2(d.y, std::hypot(d.x, d.z)), -48 * DEG, 52 * DEG) * p.lookAmt;
        M4 want = C * Ry(yaw) * Rx(pit) * euler(p.rot[HEAD]); want.t = {}; b[NECK] = C * T(J[NECK] - J[CHEST]) * Ry(yaw * .35f) * Rx(pit * .35f) * euler(p.rot[NECK]); M4 h = want; h.t = b[NECK].pt(J[HEAD] - J[NECK]); b[HEAD] = h; }
    for (int s = 0; s < 2; s++) { float q = s ? -1 : 1; int cl = ab(CLAV_L, s), ua = ab(UPARM_L, s), fa = ab(FOREARM_L, s), ha = ab(HAND_L, s); child(cl, p.rot[cl]); const auto& A = p.arm[s];
        if (A.on) { M4 chest = b[CHEST]; V3 S0 = b[cl].pt(J[ua] - J[cl]), d = chest.idir(A.target - S0); float L = K.up + K.fo, r = len(d) / L; d = norm(d);      // the collarbone helps high and far reaches
                b[cl] = b[cl] * Ry(-q * 14 * DEG * smooth(.80f, 1.05f, r) * std::max(0.f, d.z)) * Rz(q * (36 * DEG * smooth(-.1f, 1.05f, d.y) + 5 * DEG * smooth(.9f, 1.1f, r) * (1 - std::fabs(d.y))));
                V3 end; ik2(b[cl].pt(J[ua] - J[cl]), A.target, A.pole, K.up, K.fo, false, b[ua], b[fa], end); b[ha] = A.useOrient ? rotOnly(A.orient) : rotOnly(b[fa]) * euler(p.rot[ha]); b[ha].t = end; }
        else { child(ua, p.rot[ua]); child(fa, p.rot[fa]); child(ha, p.rot[ha]); }
        F.bend[s] = std::acos(clampf(dot(b[ua].y, b[fa].y), -1, 1));
        { M4 rel; M4 c = rotOnly(b[cl]), u = rotOnly(b[ua]); M4 c0 = c * Rz(q * 38 * DEG); M4 sw = minRot(c0.y, u.y) * c0; rel.x = sw.idir(u.x); rel.y = sw.idir(u.y); rel.z = sw.idir(u.z); float tw = twistY(rel); b[xb(UP0, s)] = u * Ry(-tw * .8f); b[xb(UP0, s)].t = b[ua].t; }
        { M4 f = rotOnly(b[fa]), h = rotOnly(b[ha]), rel; M4 sw = minRot(f.y, h.y) * f; rel.x = sw.idir(h.x); rel.y = sw.idir(h.y); rel.z = sw.idir(h.z); float tw = twistY(rel); b[xb(FO1, s)] = f * Ry(tw * .45f); b[xb(FO2, s)] = f * Ry(tw * .9f); b[xb(FO1, s)].t = b[xb(FO2, s)].t = b[fa].t; }
        // fingers
        float c = clampf(p.curl[s]), sp = p.spread[s], bell = 4 * c * (1 - c);
        for (int f = 0; f < 4; f++) { int i1 = ab(INDEX1_L + 2 * f, s), i2 = i1 + 1; float o = (f - 1.2f) * bell; float a = (85 * c + 5 * o) * DEG, e = (108 * c + 6 * o + 2) * DEG, g = (72 * c + 3 * o + 2) * DEG; const float par[4] = {-1.2f, 0, 1.6f, 4.f}; float fan = FING[f].fan * sp * 1.9f + par[f] * DEG * (1 - c) + (f - 1.3f) * -3.f * c * DEG;
            b[i1] = b[ha] * T(J[i1] - J[ha]) * Rx(fan) * Rz(-q * a) * euler(p.rot[i1]); b[i2] = b[i1] * T({0, -FING[f].l[0] * K.hs, 0}) * Rz(-q * e) * euler(p.rot[i2]); b[xb(IDX3 + f, s)] = b[i2] * T({0, -FING[f].l[1] * K.hs, 0}) * Rz(-q * g); }
        { auto P = [&](int i) { V3 v = c < .25f ? mix(TH_B[i], TH_R[i], smooth(0, .25f, c) * (1 - sp * .8f)) : mix(TH_R[i], TH_F[i], smooth(.25f, .95f, c)); v.x *= q; return v * K.hs; }; auto Bn = [&](int i) { V3 v = TH_B[i]; v.x *= q; return v * K.hs; }; float roll = -q * 38 * DEG * smooth(.3f, 1, c); int t1 = ab(THUMB1_L, s), t2 = t1 + 1, t3 = xb(THUMB3, s); M4 H = b[ha]; V3 at = H.pt(Bn(0));
            for (int i = 0; i < 3; i++) { V3 bd = Bn(i + 1) - Bn(i), pd = P(i + 1) - P(i); M4 r = R(pd, roll * (i + 1) / 3.f) * minRot(bd, pd); int k = i == 0 ? t1 : i == 1 ? t2 : t3; M4 g = rotOnly(H) * r; if (i < 2) g = g * euler(p.rot[k]); g.t = at; b[k] = g; at = g.pt(bd); } }
    }
    for (int s = 0; s < 2; s++) { int t = lb(THIGH_L, s), k = t + 1, f = t + 2, o = t + 3; const auto& A = p.leg[s];
        if (A.on) { V3 end; ik2(b[HIPS].pt(J[t] - J[HIPS]), A.target, A.pole, K.th, K.sh, true, b[t], b[k], end); b[f] = A.useOrient ? rotOnly(A.orient) : rotOnly(p.root) * euler(p.rot[f]); b[f].t = end; }
        else { child(t, p.rot[t]); child(k, p.rot[k]); child(f, p.rot[f]); }
        child(o, p.rot[o]); F.bend[2 + s] = std::acos(clampf(dot(b[t].y, b[k].y), -1, 1));
        M4 h = rotOnly(b[HIPS]), u = rotOnly(b[t]), rel, sw = minRot(h.y, u.y) * h; rel.x = sw.idir(u.x); rel.y = sw.idir(u.y); rel.z = sw.idir(u.z); float tw = twistY(rel); b[xb(TH0, s)] = u * Ry(-tw * .7f); b[xb(TH0, s)].t = b[t].t; }
    return F;
}
// ============================================================ drawn + sculpted folds
// A stroke is a tapered curve lying on the garment in bind space. The sculpt cuts a groove along it; the shader inks a crisp shadow wedge.
struct Stroke { V3 p[7], c; float R, w, line, side; };
using Strokes = std::vector<Stroke>;
Stroke bez(V3 a, V3 b, V3 c, float w, float line = 0) { Stroke s; for (int i = 0; i < 7; i++) { float t = i / 6.f; s.p[i] = mix(mix(a, b, t), mix(b, c, t), t); } s.c = (a + c) * .5f; s.R = 0; for (V3 q : s.p) s.R = std::max(s.R, len(q - s.c)); s.R += w * 2.5f; s.w = w * 1.2f; s.line = line; s.side = 1; return s; }
float strokeW(float t) { return std::pow(std::max(0.f, 1 - t), .85f) * smooth(-.02f, .16f, t); }
void nearest(const Stroke& s, V3 p, const V3* n, float& d, float& t) { d = 1e9f; t = 0; for (int i = 0; i < 6; i++) { V3 a = s.p[i], e = s.p[i + 1] - a, q = p - a; if (n) { q = q - *n * dot(q, *n); e = e - *n * dot(e, *n); } float h = clampf(dot(q, e) / std::max(1e-9f, dot(e, e))), l = len(q - e * h); if (l < d) d = l, t = (i + h) / 6; } }
float groove(const Strokes& S, V3 p, float depth) { float g = 0; for (auto& s : S) { V3 q = p - s.c; if (dot(q, q) > (s.R + .03f) * (s.R + .03f)) continue; float d, t; nearest(s, p, nullptr, d, t); float w = s.w * 1.35f + .004f; g += std::min(1.f, s.w / .010f) * std::exp(-d * d / (w * w)) * smooth(1, .55f, t) * smooth(-.05f, .15f, t); } return depth * std::min(g, 1.4f); }
void drawStrokes(const Strokes& S, V3 p, V3 n, float& wedge, float& line) { for (auto& s : S) { V3 q = p - s.c; if (dot(q, q) > s.R * s.R) continue; float d, t; nearest(s, p, &n, d, t); float off = std::fabs(dot(p - s.p[std::min(6, int(t * 6 + .5f))], n)); if (off > .035f) continue; float w = s.w * strokeW(t); wedge = std::max(wedge, smooth(.0008f, -.0008f, d - w)); if (s.line > 0) line = std::max(line, smooth(.0006f, -.0006f, d - s.line * strokeW(t))); } }
template <class Fn> V3 snap(const Fn& f, V3 p, V3 dir) { dir = norm(dir); V3 q = p + dir * .25f; for (int i = 0; i < 60; i++) { float d = f(q); if (d < .0004f) break; q = q - dir * (d * .6f); if (dot(q - p, dir) < -.12f) break; } return q; }
// lofted torso: elliptical cross sections interpolated over y
struct Prof { std::vector<std::array<float, 4>> k; float n = 2.3f;       // y, rx, rz, centre z
    std::array<float, 4> at(float y) const { int m = int(k.size()); if (y <= k[0][0]) return k[0]; if (y >= k[m - 1][0]) return k[m - 1]; int i = 0; while (y > k[i + 1][0]) i++; std::array<float, 4> r; float h = k[i + 1][0] - k[i][0], t = (y - k[i][0]) / h; r[0] = y;
        for (int c = 1; c < 4; c++) { auto sl = [&](int j) { return j <= 0 || j >= m - 1 ? (k[std::min(m - 1, j + 1)][c] - k[std::max(0, j - 1)][c]) / (k[std::min(m - 1, j + 1)][0] - k[std::max(0, j - 1)][0]) : (k[j + 1][c] - k[j - 1][c]) / (k[j + 1][0] - k[j - 1][0]); }; float a = k[i][c], b = k[i + 1][c], t2 = t * t, t3 = t2 * t; r[c] = a * (2 * t3 - 3 * t2 + 1) + sl(i) * h * (t3 - 2 * t2 + t) + b * (-2 * t3 + 3 * t2) + sl(i + 1) * h * (t3 - t2); } return r; }
    float d(V3 p, float grow = 0, float scale = 1) const { auto a = at(p.y); float rx = a[1] * scale + grow, rz = a[2] * scale + grow, X = std::fabs(p.x), Z = std::fabs(p.z - a[3]); float e = std::pow(std::pow(X / rx, n) + std::pow(Z / rz, n), 1 / n), l = std::hypot(X, Z); return e < 1e-3f ? -rz : std::max(l * (1 - 1 / e), -rz) * .85f; } };
struct ArmC { float a, o, f, r; int s; V3 q; };                          // along the arm, outward, forward, radius, side
ArmC armC(const Skel& K, V3 p) { ArmC c; c.s = p.x < 0; V3 q{std::fabs(p.x), p.y, p.z}; c.q = q; q = q - K.armS; c.a = dot(q, K.armD); c.o = dot(q, K.armO); c.f = q.z; c.r = std::hypot(c.o, c.f); return c; }
V3 onArm(const Skel& K, float a, float phi, float r, int s) { V3 p = K.armS + K.armD * a + (K.armO * std::cos(phi) + V3{0, 0, 1} * std::sin(phi)) * r; if (s) p.x = -p.x; return p; }   // phi: 0 outer, 90 front, 180 inner, 270 back
struct Ring { float a, tilt, phi, w, amp; };                             // a bunched roll of cloth round a limb
float rings(const Ring* r, int n, float a, float ang) { float s = 0; for (int i = 0; i < n; i++) { float q = (a - r[i].a - r[i].tilt * std::cos(ang - r[i].phi)) / r[i].w; if (std::fabs(q) < 3) s += r[i].amp * std::exp(-q * q) * (.45f + .55f * std::cos(ang - r[i].phi)); } return s; }
// ============================================================ weights
struct WS { int b[12]; float w[12]; int n = 0; void add(int k, float v) { if (v <= 1e-4f) return; for (int i = 0; i < n; i++) if (b[i] == k) { w[i] += v; return; } if (n < 12) b[n] = k, w[n++] = v; } void addAll(const WS& o, float s) { for (int i = 0; i < o.n; i++) add(o.b[i], o.w[i] * s); } };
WS torsoW(const Skel& K, V3 p) { WS w; float ys = K.J[SPINE].y, yc = K.J[CHEST].y, h = 1 - smooth(ys - .09f, ys + .04f, p.y), c = smooth(yc - .11f, yc + .07f, p.y); w.add(HIPS, h); w.add(CHEST, c); w.add(SPINE, std::max(0.f, 1 - h - c)); return w; }
WS foreW(const Skel& K, float a, int s) { WS w; float e = smooth(K.up - .045f, K.up + .045f, a), u = (a - K.up) / K.fo, w2 = smooth(.40f, .92f, u), w1 = smooth(.02f, .5f, u) * (1 - w2), u0 = 1 - smooth(.02f, .16f, a); w.add(xb(UP0, s), (1 - e) * u0); w.add(ab(UPARM_L, s), (1 - e) * (1 - u0)); w.add(ab(FOREARM_L, s), e * (1 - w1 - w2)); w.add(xb(FO1, s), e * w1); w.add(xb(FO2, s), e * w2); return w; }
float armAmount(const Skel& K, const ArmC& c, float g0, float g1) { return smooth(-.055f, .055f, c.a) * smooth(g1, g0, -c.o); }
WS upperW(const Skel& K, V3 p, float g0, float g1) { ArmC c = armC(K, p); float aw = armAmount(K, c, g0, g1), cl = smooth(.065f, .165f, std::fabs(p.x)) * smooth(K.J[UPARM_L].y - .14f, K.J[UPARM_L].y - .02f, p.y) * .85f; WS w; w.addAll(foreW(K, c.a, c.s), aw); w.add(ab(CLAV_L, c.s), (1 - aw) * cl); w.addAll(torsoW(K, p), (1 - aw) * (1 - cl)); return w; }
WS neckW(const Skel& K, V3 p) { WS w; float yn = K.J[NECK].y, yh = K.J[HEAD].y, n = smooth(yn - .035f, yn + .04f, p.y), h = smooth(yh - .055f, yh + .02f, p.y); w.add(CHEST, 1 - n); w.add(NECK, n * (1 - h)); w.add(HEAD, n * h); return w; }
WS legW(const Skel& K, V3 p) { int s = p.x < 0; V3 h = K.bind[lb(THIGH_L, s)].t, d = -K.bind[lb(THIGH_L, s)].y; float a = dot(p - h, d) - .075f * smooth(.01f, -.08f, p.z) * smooth(.30f, .10f, dot(p - h, d)), t = smooth(-.01f, .13f, a + .30f * (std::fabs(h.x) - std::fabs(p.x))), a1 = dot(p - h, d), kn = smooth(K.th - .055f, K.th + .055f, a1), side = smooth(-.022f, .022f, std::fabs(p.x)) * .5f + .5f, u0 = 1 - smooth(.04f, .22f, a), ft = smooth(K.th + K.sh - .05f, K.th + K.sh + .01f, a1) * .4f; WS w; w.add(HIPS, 1 - t);
    for (int k = 0; k < 2; k++) { float m = t * (k ? 1 - side : side); int q = k ? 1 - s : s; w.add(xb(TH0, q), m * (1 - kn) * u0); w.add(lb(THIGH_L, q), m * (1 - kn) * (1 - u0)); w.add(lb(SHIN_L, q), m * kn * (1 - ft)); w.add(lb(FOOT_L, q), m * kn * ft); } return w; }
WS footW(const Skel& K, V3 p) { int s = p.x < 0; V3 f = K.bind[lb(FOOT_L, s)].t; float t = smooth(K.J[TOE_L].z - .025f, K.J[TOE_L].z + .02f, p.z), sh = smooth(-.01f, .035f, p.y - f.y), hi = smooth(K.J[SHIN_L].y - .055f, K.J[SHIN_L].y + .055f, p.y); WS w; w.add(lb(TOE_L, s), t * (1 - sh)); w.add(lb(FOOT_L, s), (1 - t) * (1 - sh)); w.add(lb(SHIN_L, s), sh * (1 - hi)); w.add(lb(THIGH_L, s), sh * hi); return w; }
WS handW(const Skel& K, V3 q, int s, float aArm) {                       // q: canonical left-hand space
    WS w; if (q.y > .02f) { WS f = foreW(K, aArm, s); return f; }
    float hand = smooth(.022f, -.018f, q.y); WS out; if (hand < 1) out.addAll(foreW(K, aArm, s), 1 - hand); float used = 0, best[4], tot = 0;
    for (int f = 0; f < 4; f++) { const Finger& F = FING[f]; M4 b = T(F.base) * Rx(F.fan); V3 l = b.ipt(q); float y = clampf(-l.y, 0, F.l[0] + F.l[1] + F.l[2]); float d = len(l + V3{0, y, 0}); best[f] = std::pow(std::max(d, 1e-4f), -7.f); tot += best[f]; }
    V3 td = TH_B[1] - TH_B[0]; float L1 = len(td), ts = dot(q - TH_B[0], td) / L1, dt = 1e9f; for (int i = 0; i < 3; i++) { V3 e = TH_B[i + 1] - TH_B[i], r = q - TH_B[i]; float h = clampf(dot(r, e) / dot(e, e)); dt = std::min(dt, len(r - e * h)); }
    { V3 d2 = norm(TH_B[2] - TH_B[1]), d3 = norm(TH_B[3] - TH_B[2]); float j2 = smooth(-.007f, .007f, dot(q - TH_B[1], norm(norm(td) + d2))), j3 = smooth(-.006f, .006f, dot(q - TH_B[2], norm(d2 + d3))), m = smooth(.024f, .012f, dt) * smooth(0, .026f, ts) * smooth(.004f, .018f, q.z + .25f * (ts - .02f)); if (dot(q - TH_B[1], norm(td)) > 0 && dt < .014f) m = 1;
        w.add(ab(THUMB1_L, s), m * (1 - j2)); w.add(ab(THUMB2_L, s), m * j2 * (1 - j3)); w.add(xb(THUMB3, s), m * j2 * j3); used = m; }
    for (int f = 0; f < 4; f++) { const Finger& F = FING[f]; M4 b = T(F.base) * Rx(F.fan); V3 l = b.ipt(q); float a = -l.y, m = (1 - used) * best[f] / tot, k1 = smooth(-.011f, .008f, a), k2 = smooth(-.007f, .007f, a - F.l[0]), k3 = smooth(-.006f, .006f, a - F.l[0] - F.l[1]); int i = ab(INDEX1_L + 2 * f, s); w.add(ab(HAND_L, s), m * (1 - k1)); w.add(i, m * k1 * (1 - k2)); w.add(i + 1, m * k1 * k2 * (1 - k3)); w.add(xb(IDX3 + f, s), m * k1 * k2 * k3); }
    out.addAll(w, hand); return out;
}
// ============================================================ skinned parts
struct Q4 { float w, x, y, z; };
Q4 toQ(const M4& m) { float a = m.x.x, b = m.y.y, c = m.z.z; Q4 q; float t = a + b + c; if (t > 0) { float s = std::sqrt(t + 1) * 2; q = {s / 4, (m.y.z - m.z.y) / s, (m.z.x - m.x.z) / s, (m.x.y - m.y.x) / s}; } else if (a > b && a > c) { float s = std::sqrt(1 + a - b - c) * 2; q = {(m.y.z - m.z.y) / s, s / 4, (m.y.x + m.x.y) / s, (m.z.x + m.x.z) / s}; } else if (b > c) { float s = std::sqrt(1 + b - a - c) * 2; q = {(m.z.x - m.x.z) / s, (m.y.x + m.x.y) / s, s / 4, (m.z.y + m.y.z) / s}; } else { float s = std::sqrt(1 + c - a - b) * 2; q = {(m.x.y - m.y.x) / s, (m.z.x + m.x.z) / s, (m.z.y + m.y.z) / s, s / 4}; } return q; }
struct DQ { float r[4], d[4]; };
DQ toDQ(const M4& m) { Q4 q = toQ(m); V3 t = m.t; DQ o; o.r[0] = q.w; o.r[1] = q.x; o.r[2] = q.y; o.r[3] = q.z; o.d[0] = -.5f * (t.x * q.x + t.y * q.y + t.z * q.z); o.d[1] = .5f * (t.x * q.w + t.y * q.z - t.z * q.y); o.d[2] = .5f * (-t.x * q.z + t.y * q.w + t.z * q.x); o.d[3] = .5f * (t.x * q.y - t.y * q.x + t.z * q.w); return o; }
struct Part { Mesh m; std::vector<int8_t> sh; std::vector<uint8_t> Bi; std::vector<float> Bw; std::vector<V3> B, Bn, Bg; std::vector<float> fold; std::vector<int8_t> foldJ; float ink = 1; const char* name = ""; };   // B/Bn: bind position and normal; Bg: normal from faces; fold: extra bulge when joint foldJ bends
void finish(Part& a) { Mesh& m = a.m; a.B = m.P; a.Bn = m.N; Mesh t; t.P = m.P; t.N = m.N; t.F = m.F; t.smoothNormals(); a.Bg = t.N; a.Bi.swap(m.Bi); a.Bw.swap(m.Bw); a.sh.assign(m.P.size(), -1); for (size_t i = 0; i < m.P.size(); i++) { float t[2] = {}, q[2] = {}; for (int k = 0; k < 4; k++) { int b = a.Bi[i * 4 + k]; for (int s = 0; s < 2; s++) if (b == xb(UP0, s) || b == ab(UPARM_L, s)) t[s] += a.Bw[i * 4 + k]; else q[s] += a.Bw[i * 4 + k]; } for (int s = 0; s < 2; s++) if (t[s] > .004f && q[s] > .004f && std::fabs(a.B[i].x) < .36f) a.sh[i] = int8_t(s); } if (a.fold.empty()) a.fold.assign(m.P.size(), 0), a.foldJ.assign(m.P.size(), -1); }
void setW(Mesh& m, size_t i, const WS& s) { if (m.Bi.empty()) m.Bi.resize(m.P.size() * 4), m.Bw.resize(m.P.size() * 4); int id[12]; for (int k = 0; k < s.n; k++) id[k] = k; std::sort(id, id + s.n, [&](int a, int b) { return s.w[a] > s.w[b]; }); float t = 0; int n = std::min(4, s.n); for (int k = 0; k < n; k++) t += s.w[id[k]]; for (int k = 0; k < 4; k++) m.Bi[i * 4 + k] = k < n ? uint8_t(s.b[id[k]]) : 0, m.Bw[i * 4 + k] = k < n ? s.w[id[k]] / t : 0; }
template <class Fn> void weigh(Part& a, const Fn& f) { a.m.Bi.resize(a.m.P.size() * 4); a.m.Bw.resize(a.m.P.size() * 4);
    #pragma omp parallel for
    for (size_t i = 0; i < a.m.P.size(); i++) setW(a.m, i, f(i)); }
void geoNormals(const std::vector<V3>& P, const std::vector<Mesh::Tri>& F, std::vector<V3>& N) { std::fill(N.begin(), N.end(), V3{}); for (auto f : F) { V3 a = P[f.a], g = cross(P[f.b] - a, P[f.c] - a); N[f.a] += g; N[f.b] += g; N[f.c] += g; } }
template <class Post> Mesh skin(const Part& a, const DQ* dq, const M4* lm, const float* lift, const float* bend, const Post& post) {
    Mesh m = a.m; int n = int(m.P.size()); std::vector<V3> gs(n);
    #pragma omp parallel for schedule(static, 512)
    for (int i = 0; i < n; i++) { const uint8_t* bi = &a.Bi[i * 4]; const float* bw = &a.Bw[i * 4]; float r[4] = {}, d[4] = {}; const DQ& q0 = dq[bi[0]];
        for (int k = 0; k < 4 && bw[k] > 0; k++) { const DQ& q = dq[bi[k]]; float dt = q.r[0] * q0.r[0] + q.r[1] * q0.r[1] + q.r[2] * q0.r[2] + q.r[3] * q0.r[3], w = dt < 0 ? -bw[k] : bw[k]; for (int x = 0; x < 4; x++) r[x] += q.r[x] * w, d[x] += q.d[x] * w; }
        float il = 1 / std::sqrt(r[0] * r[0] + r[1] * r[1] + r[2] * r[2] + r[3] * r[3]); for (int x = 0; x < 4; x++) r[x] *= il, d[x] *= il; V3 v{r[1], r[2], r[3]}, e{d[1], d[2], d[3]}; auto rot = [&](V3 p) { return p + cross(v, cross(v, p) + p * r[0]) * 2; };
        V3 p = a.B[i]; if (a.foldJ[i] >= 0) p = p + a.Bn[i] * (a.fold[i] * bend[a.foldJ[i]]); m.P[i] = rot(p) + (e * r[0] - v * d[0] + cross(v, e)) * 2; if (a.sh[i] >= 0 && lift[a.sh[i]] > 0) { V3 l; for (int k = 0; k < 4 && bw[k] > 0; k++) l += lm[bi[k]].pt(p) * bw[k]; m.P[i] = mix(m.P[i], l, lift[a.sh[i]]); } m.N[i] = rot(a.Bn[i]); gs[i] = rot(a.Bg[i]); post(i, m.P[i]); }
    std::vector<V3> gp(n); geoNormals(m.P, m.F, gp);
    #pragma omp parallel for schedule(static, 512)
    for (int i = 0; i < n; i++) m.N[i] = norm(m.N[i] + (norm(gp[i]) - gs[i]));       // sculpted normal + how much the face normal turned
    return m;
}
Mesh mirrorX(const Mesh& a) { Mesh m = a; for (auto& p : m.P) p.x = -p.x; for (auto& n : m.N) n.x = -n.x; for (auto& f : m.F) std::swap(f.b, f.c); return m; }
// ============================================================ shaders
// Mesh::prm layout
enum { P_WHO, P_PALE, P_DRAIN0, P_DRAIN1, P_ELB0, P_ELB1, P_KNEE0, P_KNEE1, P_SEAT, P_N };
Strokes gJacket, gTrouser, gBodice, gSeat;
void grade(Surf& s, bool arm) {                                          // colour draining up the arm, then overall pallor
    const float* q = s.prm; if (!q) return; float k = 0;
    if (arm && s.v != 0) { float d = q[s.v > 0 ? P_DRAIN0 : P_DRAIN1]; if (d > .001f) { float e = d * 1.18f - .06f - s.u + (fbm(s.o * 26 + V3{s.v * 9, 0, 0}, 3) - .5f) * .16f; k = smooth(-.035f, .035f, e); } }
    if (k > 0) { float l = lum(s.alb); s.alb = mix(s.alb, V3{.70f, .82f, 1.0f} * (.10f + l * .78f), k * .93f); s.shade = mix(s.shade, V3{.52f, .58f, .78f}, k); s.rim *= 1 - .6f * k; }
    float p = q[P_PALE]; if (p > 0) { float l = lum(s.alb); s.alb = mix(s.alb, V3{.80f, .86f, 1.0f} * l, .62f * p) * (1 - .28f * p); s.shade = mix(s.shade, V3{.55f, .56f, .74f}, p * .7f); s.rim *= 1 - .5f * p; }
}
void toon(Surf& s, V3 alb, V3 shade, float rim, float edge = .035f) { s.toon = true; s.alb = alb; s.shade = shade; s.rim = rim; s.edge = edge; s.sbias = 7e-3f; }
float lineAt(float d, float w) { return smooth(w + .0006f, w - .0002f, std::fabs(d)); }
void ink(Surf& s, float k, V3 c, float a = .85f) { s.alb = mix(s.alb, c, k * a); }
V3 dusty(V3 c, float g, float k) { return mix(c, V3{1.02f, 1, 1.0f} * lum(c), g) * k; }
void shJacket(Surf& s) {
    const Skel& K = skel(YASSINE); V3 o = s.o; ArmC c = armC(K, o); const V3 base = dusty(pal::jacket, .34f, .88f) * V3{1.05f, .97f, 1.09f}, dark = base * V3{.30f, .28f, .42f}, trim = pal::jacketTrim, foldT{.56f, .55f, .74f}; float L = K.up + K.fo;
    float arm = armAmount(K, c, .075f, .11f); V3 a = base * mix(V3{.90f, .92f, .97f}, V3{1.06f, 1.04f, 1.0f}, smooth(.88f, 1.4f, o.y)); bool cuff = arm > .5f && c.a > L - .052f, hem = arm < .5f && o.y < .944f;
    // two cream stripes from the collar over the shoulder to the cuff
    float out = arm > .3f ? s.on.x * (c.s ? -1 : 1) * K.armO.x + s.on.y * K.armO.y : s.on.y; float z = o.z + .010f; if (out > .15f && std::fabs(o.x) > .055f && !cuff && !hem && (arm > .92f || o.y > K.armS.y - .01f)) { float q = std::fabs(z); float st = smooth(.0163f, .0155f, q) * smooth(.0052f, .0060f, q); a = mix(a, trim, st); }
    if (cuff || hem) { float t = cuff ? std::atan2(c.f, c.o) * 7.f : std::atan2(o.x, o.z) * 16.f; float r = std::fabs(t - std::floor(t) - .5f) * 2; a = base * .72f; a = mix(a, a * V3{.62f, .60f, .74f}, smooth(.62f, .80f, r)); }
    float wedge = 0, line = 0; if (!cuff && !hem) drawStrokes(gJacket, o, s.on, wedge, line);
    if (cuff ? false : arm > .5f) { float el = s.prm ? s.prm[P_ELB0 + c.s] : 0, k = smooth(.5f, 1.6f, el); if (k > 0 && c.f > -.02f) { float ang = std::atan2(c.o, c.f), d = std::fabs(c.a - K.up); for (int i = -1; i <= 1; i++) { float w = .0085f * k * std::max(0.f, 1 - std::fabs(ang) / (1.5f - .25f * std::abs(i))); wedge = std::max(wedge, smooth(.0008f, -.0008f, std::fabs(c.a - K.up - i * .030f * (1 + .4f * std::fabs(ang)) - .006f * std::sin(ang * 2 + i)) - w)); } (void)d; } }
    a = a * mix(V3{1, 1, 1}, foldT, wedge); s.alb = a; ink(s, line, dark);
    // seams: zip, pockets, armhole, bands
    if (arm < .5f && o.z > 0 && s.on.z > .2f && !hem) { if (o.y < 1.262f) { ink(s, lineAt(o.x, .0021f), trim * .55f, .9f); ink(s, lineAt(std::fabs(o.x) - .0036f, .0008f), dark); float tab = std::max(std::fabs(o.x) - .0045f, std::fabs(o.y - 1.238f) - .013f); ink(s, smooth(.0006f, -.0006f, tab), hex(0xd9d4c8), 1); }
        float px = std::fabs(o.x) - .100f - (o.y - 1.0f) * .30f, py = std::fabs(o.y - 1.0f); if (py < .058f) ink(s, lineAt(px, .0013f), dark), ink(s, lineAt(px + .0075f, .0006f) * smooth(.02f, .016f, std::fabs(std::fmod(py, .008f))), dark, .5f); }
    if (arm < .98f || c.a < .05f) { float sm = c.a - .012f - .35f * std::max(0.f, -c.o - .02f); if (c.o > -.060f && !hem) ink(s, lineAt(sm, .0009f * smooth(-.060f, -.02f, c.o)), dark, .7f); }
    if (!cuff && arm > .5f) ink(s, lineAt(c.a - (L - .053f), .0010f), dark); if (arm < .5f) ink(s, lineAt(o.y - .945f, .0012f), dark);
    V3 alb = s.alb; toon(s, alb, {.60f, .56f, .86f}, .55f); s.bias = -.02f; grade(s, true);
}
void shCollar(Surf& s) { V3 o = s.o; V3 a = dusty(pal::jacket, .34f, .90f) * V3{1.05f, .97f, 1.09f}; float yl = o.y + .28f * o.z; ink(s, 0, a); float top = smooth(1.4615f, 1.4625f, yl); a = mix(a, pal::jacketTrim, top * smooth(1.4685f, 1.4675f, yl)); if (dot(s.on, V3{o.x, 0, o.z + .02f}) < 0) a = dusty(pal::jacket, .30f, .80f) * V3{.62f, .60f, .74f}; toon(s, a, {.60f, .56f, .86f}, .5f); s.sbias = 5e-3f; grade(s, false); }
void shTee(Surf& s) { V3 o = s.o; float yl = o.y + .42f * o.z; V3 a = pal::tee; s.alb = a; ink(s, lineAt(yl - 1.4435f, .0010f), a * V3{.55f, .48f, .52f}); float f = std::fabs(std::fabs(o.x + .012f) - .018f - (1.41f - o.y) * .22f) - .0035f * smooth(1.30f, 1.36f, o.y); if (o.y < 1.392f) ink(s, smooth(.0008f, -.0008f, f), a * V3{.80f, .74f, .80f}, 1); a = s.alb; toon(s, a, {.80f, .70f, .82f}, .3f); grade(s, false); }
void shTrouser(Surf& s) {
    const Skel& K = skel(YASSINE); V3 o = s.o; V3 base = pal::trousers * 1.45f, dark = base * V3{.30f, .28f, .40f}; s.alb = base * mix(V3{.92f, .92f, .98f}, V3{1.08f, 1.05f, 1.02f}, smooth(.1f, .9f, o.y)); float wedge = 0, line = 0; drawStrokes(gTrouser, o, s.on, wedge, line);
    int sd = o.x < 0; V3 h = K.bind[lb(THIGH_L, sd)].t, d = -K.bind[lb(THIGH_L, sd)].y; float a = dot(o - h, d), k = s.prm ? smooth(.6f, 1.7f, s.prm[P_KNEE0 + sd]) : 0; V3 r = o - h - d * a; float ang = std::atan2(r.x * (sd ? -1 : 1), -r.z);
    if (k > 0) for (int i = -1; i <= 1; i++) { float w = .010f * k * std::max(0.f, 1 - std::fabs(ang) / 1.7f); wedge = std::max(wedge, smooth(.0008f, -.0008f, std::fabs(a - K.th - i * .034f * (1 + .35f * std::fabs(ang))) - w)); }
    s.alb = s.alb * mix(V3{1, 1, 1}, V3{.58f, .56f, .74f}, wedge); ink(s, line, dark); if (a > .06f) ink(s, lineAt(r.z, .0009f) * (r.x * (sd ? -1 : 1) > 0), dark, .6f);
    ink(s, lineAt(o.y - .098f, .0009f), dark, .7f); V3 alb = s.alb; toon(s, alb, {.60f, .56f, .84f}, .6f); s.bias = -.02f; grade(s, false);
}
void shShoe(Surf& s) { V3 o = s.o; V3 a = pal::shoe, dark = hex(0x6d6470); s.alb = a; bool sole = o.y < .0265f; if (sole) s.alb = hex(0xf6f2ea); ink(s, lineAt(o.y - .0265f, .0011f), dark); if (sole) { ink(s, lineAt(o.y - .010f, .0008f), dark, .5f); }
    else { float t = o.z - .148f + o.x * o.x * 9; ink(s, lineAt(t, .0009f), dark, .7f); float ax = std::fabs(o.x + .004f * smooth(0, .1f, o.z)); if (o.z > .035f && o.z < .130f && s.on.y > .25f) { ink(s, lineAt(ax - .0155f, .0009f), dark, .7f); float u = std::fmod(o.z, .0150f) - .0075f + (ax - .008f) * .25f; if (ax < .0165f) { ink(s, 1, hex(0xd9d3cc), .8f); ink(s, smooth(.0040f, .0032f, std::fabs(u)), hex(0xfffcf4), 1); ink(s, lineAt(std::fabs(u) - .0042f, .0006f), dark, .8f); } }
        float q = o.z - .004f - (o.y - .03f) * .55f; if (o.y < .072f && s.on.y < .62f) { float b = std::fabs(std::fabs(q - .02f) - .0095f); ink(s, smooth(.0045f, .0038f, b), dusty(pal::jacket, .30f, .85f), 1); } if (o.z < -.040f && o.y > .055f) s.alb = dusty(pal::jacket, .30f, .85f); }
    a = s.alb; toon(s, a, {.70f, .64f, .84f}, .4f); s.sbias = 5e-3f; grade(s, false); }
V3 skinShadeOf(V3 skin) { return {pal::skinShade.x / skin.x * .98f, pal::skinShade.y / skin.y, pal::skinShade.z / skin.z * 1.1f}; }
void shNeck(Surf& s) { bool y = !s.prm || int(s.prm[P_WHO]) == YASSINE; V3 a = y ? pal::skinY : pal::skinM; V3 o = s.o; s.alb = a; float yn = skel(y ? YASSINE : MOTHER).J[NECK].y, ax = std::fabs(o.x); if (o.z > 0) { float q = ax - .009f - (o.y - yn + .012f) * .42f; if (o.y > yn - .012f && o.y < yn + .055f) ink(s, lineAt(q, .0013f * smooth(yn + .055f, yn, o.y)), a * V3{.78f, .58f, .56f}, .7f); if (!y) { float c = o.y - yn + .040f - ax * .16f; if (ax > .016f) ink(s, lineAt(c, .0016f * smooth(.09f, .03f, ax)), a * V3{.78f, .58f, .56f}, .7f); } } a = s.alb; toon(s, a, skinShadeOf(y ? pal::skinY : pal::skinM), .5f); s.sbias = 5e-3f; grade(s, false); }
void shHand(Surf& s) {                                                    // s.o: canonical left-hand space
    bool y = !s.prm || int(s.prm[P_WHO]) == YASSINE; V3 sk = y ? pal::skinY : pal::skinM, crease = sk * V3{.70f, .46f, .42f}, warm = sk * V3{1.03f, .86f, .82f}; V3 q = s.o; s.alb = sk; float nail = 0, rim = 0, cr = 0, tip = 0;
    auto digit = [&](const M4& b, float l0, float l1, float l2, float r) { V3 l = b.ipt(q); float a = -l.y; if (a < -.012f || a > l0 + l1 + l2 + .02f || std::hypot(l.x, l.z) > .017f) return; V3 n = b.idir(s.on); float tipy = l0 + l1 + l2; tip = std::max(tip, smooth(tipy - .010f, tipy + .004f, a) * .6f);
        if (n.x > .15f) { float u = (a - (tipy - .0015f)) / .0068f, v = l.z / (r * .74f), e = std::pow(std::pow(std::fabs(u), 2.6f) + std::pow(std::fabs(v), 2.6f), 1 / 2.6f); nail = std::max(nail, smooth(1.03f, .95f, e)); rim = std::max(rim, smooth(.10f, .03f, std::fabs(e - 1.04f)) * .8f); for (float j : {l0, l0 + l1}) { float w = .0075f * (j > l0 ? .7f : 1); for (float o : {-.0016f, .0016f}) cr = std::max(cr, lineAt(a - j - o - l.z * l.z * 30 * (o > 0 ? 1 : -1), .00042f) * smooth(w, w * .6f, std::fabs(l.z)) * .55f); } }
        if (n.x < -.15f) for (float j : {.004f, l0, l0 + l1}) cr = std::max(cr, lineAt(a - j, .00055f) * smooth(.0085f, .006f, std::fabs(l.z)) * .6f); };
    for (auto& F : FING) digit(T(F.base) * Rx(F.fan), F.l[0], F.l[1], F.l[2], F.r[3]);
    { V3 d = norm(TH_B[3] - TH_B[2]); M4 b = minRot({0, -1, 0}, d); b = b * Ry(-52 * DEG); b.t = TH_B[2] - d * len(TH_B[2] - TH_B[1]); digit(b, len(TH_B[2] - TH_B[1]), 0, len(TH_B[3] - TH_B[2]), .0088f); }
    if (s.on.x > .25f && q.y > -.105f && q.y < -.03f) for (auto& F : FING) { float dy = q.y - F.base.y - .001f, dz = q.z - F.base.z, a = std::hypot(dy * 1.15f, dz) - .0062f; cr = std::max(cr, lineAt(a, .00052f * smooth(.004f, -.004f, dy)) * (dy < .001f) * .75f); }
    if (s.on.x < -.2f && q.y < -.01f && q.y > -.10f) { float z = q.z, yy = q.y; float life = std::hypot(z - .034f, (yy + .040f) * .72f) - .0265f; if (z < .031f) cr = std::max(cr, lineAt(life, .00065f * smooth(-.012f, -.03f, yy)) * .8f); float hd = yy + .058f - (z) * .28f; if (z > -.03f && z < .026f) cr = std::max(cr, lineAt(hd, .0006f * smooth(-.032f, -.012f, z)) * .8f); float he = yy + .0745f + std::pow((z + .032f) / .055f, 2.f) * .010f; if (z < .016f) cr = std::max(cr, lineAt(he, .0006f * smooth(.018f, .0f, z)) * .8f); }
    s.alb = mix(s.alb, warm, std::max(tip, smooth(.55f, .95f, -s.on.x) * .25f)); ink(s, cr, crease, .8f); s.alb = mix(s.alb, mix(sk, V3{1, .86f, .82f}, .45f), nail); ink(s, rim, crease, .55f);
    V3 a = s.alb; toon(s, a, skinShadeOf(sk), .5f, .05f); s.sbias = 3.5e-3f; grade(s, true);
}
// ---- mother
const V3 embA = hex(0xe9c27a), embB = hex(0xd9795f);
float drapeF(float th, float y) { float w = .6f * std::sin(y * 5.f); return .55f * std::cos(th * 9 + w) + .30f * std::cos(th * 14 + 1.7f - w) + .25f * std::cos(th * 5 + .6f); }   // skirt drape: ridges > 0, valleys < 0
void dressCloth(Surf& s, V3 a) { V3 q = s.o * 46.f; float cx = std::floor(q.x + (int(std::floor(q.y)) & 1) * .5f), cy = std::floor(q.y); (void)cx; (void)cy; toon(s, a, {.64f, .50f, .76f}, .55f); s.bias = -.02f; }
void shBodice(Surf& s) {
    const Skel& K = skel(MOTHER); V3 o = s.o; ArmC c = armC(K, o); float arm = armAmount(K, c, .06f, .095f); V3 base = dusty(pal::dress, .30f, .86f), dark = base * V3{.34f, .26f, .40f}; s.alb = base; float wedge = 0, line = 0; drawStrokes(gBodice, o, s.on, wedge, line); s.alb = base * mix(V3{1, 1, 1}, V3{.60f, .52f, .74f}, wedge); ink(s, line, dark);
    if (arm < .5f && o.z > 0) { float ax = std::fabs(o.x), v = o.y - 1.262f - .40f * std::max(0.f, ax - .008f) ; // embroidered neckline follows the V of the cut
        float n = ax * .92f - (o.y - 1.232f) * .60f, lim = smooth(1.17f, 1.175f, o.y); (void)v; float band = n; if (band < .026f && band > -.02f && o.y > 1.165f) { ink(s, lineAt(band - .0045f, .0012f), embA, 1); ink(s, lineAt(band - .0215f, .0010f), embA, 1); float along = (o.y * .85f + ax * .5f) * 105.f, u = along - std::floor(along) - .5f, w = (band - .013f) / .0068f; float dia = std::fabs(u) * 2.2f + std::fabs(w); ink(s, smooth(1.f, .9f, dia), embA, 1); ink(s, smooth(.45f, .36f, dia), embB, 1); } (void)lim;
        if (n > .026f && ax < .006f && o.y < 1.20f && o.y > 1.02f) { float u = std::fabs(std::fmod(o.y, .036f) - .018f); ink(s, smooth(.0046f, .0040f, std::hypot(u, o.x)), embA, 1); ink(s, lineAt(std::hypot(u, o.x) - .0046f, .0006f), dark, 1); } }
    if (arm > .5f) { float e = K.up + .118f - c.a; ink(s, lineAt(e - .013f, .0022f), embA, 1); ink(s, lineAt(e - .020f, .0009f), embA, 1); if (e < .002f && c.r < .038f) s.alb = base * .35f; float el = s.prm ? s.prm[P_ELB0 + c.s] : 0, k = smooth(.5f, 1.6f, el); float ang = std::atan2(c.o, c.f); if (k > 0) for (int i = -1; i <= 1; i++) { float w = .008f * k * std::max(0.f, 1 - std::fabs(ang) / 1.4f); s.alb = s.alb * mix(V3{1, 1, 1}, V3{.60f, .52f, .74f}, smooth(.0008f, -.0008f, std::fabs(c.a - K.up - i * .027f * (1 + .4f * std::fabs(ang))) - w)); } }
    dressCloth(s, s.alb); grade(s, true);
}
void shBelt(Surf& s) { V3 a = dusty(pal::dress, .30f, .86f) * V3{.60f, .52f, .66f}; float t = std::fabs(s.o.y - .955f + .03f * s.o.z); s.alb = a; ink(s, lineAt(t - .0145f, .0011f), embA, 1); toon(s, s.alb, {.64f, .50f, .76f}, .5f); grade(s, false); }
void shSkirt(Surf& s) {
    V3 o = s.o; V3 base = dusty(pal::dress, .30f, .86f), dark = base * V3{.34f, .26f, .40f}; s.alb = base * mix(V3{.86f, .84f, .94f}, V3{1.04f, 1.02f, 1.0f}, smooth(.25f, .85f, o.y)); bool seat = s.prm && s.prm[P_SEAT] > .5f;
    if (seat) { float wedge = 0, line = 0; drawStrokes(gSeat, o, s.on, wedge, line); s.alb = base * mix(V3{1, 1, 1}, V3{.60f, .52f, .74f}, wedge); ink(s, line, dark); }
    else { float th = std::atan2(o.x, o.z), f = drapeF(th, o.y), hang = smooth(.90f, .28f, o.y), thr = mixf(-1.35f, -.42f, std::pow(hang, .8f)); float e = .010f; s.alb = s.alb * mix(V3{1, 1, 1}, V3{.60f, .52f, .74f}, smooth(thr + e, thr - e, f)); { float g = th * 9.5f + .8f * std::sin(th * 3), id = std::floor(g), u = g - id - .5f, L = .10f + .09f * hash3(int(id), 3, 7), d = (.945f - o.y) / L; if (d > 0 && d < 1) { float w = .15f * std::pow(1 - d, .8f) * smooth(0, .15f, d + .08f); s.alb = s.alb * mix(V3{1, 1, 1}, V3{.60f, .52f, .74f}, smooth(w + .012f, w - .012f, std::fabs(u + .25f * d * std::sin(id * 2.4f)))); } } float in = s.on.x * o.x + s.on.z * o.z; if (in < -.02f && o.y < .36f) s.alb = base * V3{.34f, .28f, .42f}; else { float h = o.y - .285f; ink(s, lineAt(h - .021f, .0022f), embA, 1); ink(s, lineAt(h - .029f, .0010f), embA, 1); } }
    dressCloth(s, s.alb); grade(s, false);
}
void shFootM(Surf& s) { V3 o = s.o; V3 sk = pal::skinM; bool slip = o.z > .038f + .35f * std::max(0.f, o.y - .03f) || o.y < .017f; V3 line = sk * V3{.6f, .4f, .4f}; if (slip) { s.alb = o.y < .017f ? hex(0xb98a5e) : hex(0xb4503f); ink(s, lineAt(o.y - .017f, .0010f), hex(0x4a2230)); float e = o.z - .038f - .35f * std::max(0.f, o.y - .03f); if (o.y > .017f) ink(s, lineAt(e - .005f, .0016f), embA, 1); V3 a = s.alb; toon(s, a, {.62f, .48f, .68f}, .4f); } else { s.alb = sk; (void)line; V3 a = s.alb; toon(s, a, skinShadeOf(sk), .5f); } s.sbias = 5e-3f; grade(s, false); }
void shGold(Surf& s) { V3 g = pal::gold; float k = std::fabs(dot(s.n, norm(V3{.25f, .85f, .35f} - s.d * .8f))); s.alb = g * mixf(.55f, 1.1f, smooth(.2f, .8f, s.n.y * .5f + .5f)); s.emi = g * (.05f + .18f * smooth(.5f, .9f, k)) + V3{1, .86f, .52f} * (2.4f * smooth(.968f, .990f, k)); s.f0 = .30f; s.rough = .15f; if (s.prm && s.prm[P_PALE] > 0) s.emi = s.emi * (1 - .4f * s.prm[P_PALE]); }
// ============================================================ sculpting: Yassine
const Ring SLV[] = {{.300f, .010f, 1.5f, .013f, .0075f}, {.262f, -.012f, 1.9f, .012f, .0055f}, {.335f, .008f, 1.2f, .012f, .0050f}, {.425f, .012f, .6f, .014f, .0050f}, {.455f, -.010f, 3.4f, .012f, .0065f}, {.478f, .008f, 1.4f, .011f, .0075f}, {.380f, .016f, 4.0f, .015f, .0040f}, {.110f, .02f, 3.2f, .018f, .0060f}, {.160f, -.02f, 3.0f, .017f, .0050f}};
const Ring LEG[] = {{.775f, .010f, .4f, .012f, .0095f}, {.745f, -.014f, 2.6f, .012f, .0085f}, {.715f, .012f, 5.0f, .013f, .0070f}, {.680f, -.010f, 1.2f, .013f, .0050f}, {.440f, .012f, 3.2f, .015f, .0070f}, {.405f, -.014f, 3.0f, .014f, .0060f}, {.475f, .014f, 3.4f, .014f, .0055f}, {.360f, .02f, .2f, .02f, .0035f}};
const Prof& jacketProf() { static Prof p{{{.87f, .151f, .121f, -.008f}, {.937f, .151f, .120f, -.008f}, {.977f, .168f, .133f, -.007f}, {1.05f, .164f, .125f, -.004f}, {1.15f, .169f, .123f, -.004f}, {1.26f, .178f, .125f, -.006f}, {1.34f, .164f, .111f, -.012f}, {1.40f, .108f, .086f, -.018f}, {1.435f, .078f, .072f, -.02f}, {1.46f, .062f, .062f, -.02f}}}; return p; }
float jacketBase(V3 p, bool sleeves = true) {
    const Skel& K = skel(YASSINE); ArmC c = armC(K, p); V3 q = c.q; const Prof& P = jacketProf(); float body = smax(P.d(p), std::max(.934f - p.y, p.y - 1.452f), .03f); V3 S = K.armS;
    body = smin(body, sdCap(q, {.040f, S.y + .040f, -.020f}, {S.x - .010f, S.y - .010f, -.012f}, .040f, .057f), .08f);
    if (!sleeves) return body; float L = K.up + K.fo; V3 e = S + K.armD * K.up, w = S + K.armD * (L - .068f); float arm = sdCap(q, S + V3{-.012f, -.012f, 0}, e, .0605f, .0560f); arm = smin(arm, sdCap(q, e, w, .0560f, .0480f), .02f); return smin(body, arm, .045f);
}
Part makeJacket() {
    const Skel& K = skel(YASSINE); float L = K.up + K.fo; auto base = [](V3 p) { return jacketBase(p); };
    if (gJacket.empty()) { auto arm = [&](int s, float a0, float p0, float a1, float p1, float a2, float p2, float w, float l) { auto P = [&](float a, float ph) { V3 c = onArm(K, a, ph * DEG, 0, s), d = onArm(K, a, ph * DEG, 1, s) - c; return snap(base, c, d); }; gJacket.push_back(bez(P(a0, p0), P(a1, p1), P(a2, p2), w, l)); };
        auto tor = [&](float x0, float y0, float x1, float y1, float x2, float y2, float side, float w, float l) { auto P = [&](float x, float y) { return snap(base, {x, y, 0}, {x * 1.2f, 0, side * .12f}); }; gJacket.push_back(bez(P(x0, y0), P(x1, y1), P(x2, y2), w, l)); };
        for (int s = 0; s < 2; s++) { float m = s ? -1 : 1, j = s ? .008f : 0;
            // inner elbow star, outer elbow, forearm bunching, armpit pull
            arm(s, .288f + j, 100, .262f, 50, .225f + j, 15, .0085f, .0012f); arm(s, .300f, 120, .335f + j, 165, .375f, 200, .0075f, .0010f); arm(s, .305f - j, 80, .325f, 40, .365f - j, 5, .0075f, 0); arm(s, .280f, 285, .255f + j, 320, .215f, 345, .0065f, .0010f); arm(s, .325f + j, 275, .350f, 235, .395f, 205, .0060f, 0);
            arm(s, .462f, 60, .448f + j, 100, .418f, 150, .0065f, .0010f); arm(s, .470f - j, 250, .452f, 215, .420f, 175, .0065f, 0); arm(s, .440f, 330, .425f + j, 360, .392f, 390, .0055f, 0); arm(s, .480f, 170, .470f, 130, .455f, 95, .0045f, 0);
            arm(s, .100f, 150, .070f + j, 110, .035f, 75, .0080f, .0012f); arm(s, .125f, 140, .115f, 95, .090f + j, 55, .0065f, 0); arm(s, .100f, 215, .075f + j, 255, .040f, 290, .0080f, .0010f); arm(s, .150f, 160, .165f, 110, .185f - j, 70, .0055f, 0);
            // torso: armpit to chest, waist blousing
            tor(m * .165f, 1.262f, m * .130f, 1.245f, m * (.080f + j), 1.215f, 1, .0085f, .0012f); tor(m * .170f, 1.235f, m * .150f, 1.195f, m * .115f, 1.150f - j, 1, .0070f, 0); tor(m * .160f, .964f, m * .150f, 1.000f, m * (.128f - j), 1.040f, 1, .0085f, .0010f); tor(m * .070f, .957f, m * .080f, .975f, m * (.100f + j), 1.010f, 1, .0070f, 0); tor(m * .115f, .956f, m * .105f, .965f, m * .085f, .985f, 1, .0055f, 0); tor(m * .020f, .957f, m * .028f, .980f, m * .045f, 1.015f + j, 1, .0055f, 0);
            tor(m * .165f, 1.262f, m * .120f, 1.255f, m * .060f, 1.225f + j, -1, .0090f, .0012f); tor(m * .165f, 1.225f, m * .130f, 1.180f, m * .075f, 1.130f, -1, .0080f, 0); tor(m * .150f, .962f, m * .135f, 1.000f, m * .105f, 1.060f + j, -1, .0090f, .0010f); tor(m * .080f, .957f, m * .070f, .990f, m * .040f, 1.030f, -1, .0070f, 0); tor(m * .025f, .957f, m * .030f, .970f, m * .050f, .995f, -1, .0055f, 0); }
    }
    auto f = [&](V3 p) {
        float d = jacketBase(p); if (d < .05f) { ArmC c = armC(K, p); float ang = std::atan2(c.f, c.o); if (ang < 0) ang += 2 * PI; if (c.a > .06f && c.o > -.085f) d -= rings(SLV, 9, c.a + (c.s ? .009f : 0), ang) * smooth(.06f, .11f, c.a); if (c.a < .2f || c.o < -.07f) { float y = p.y, th = std::atan2(p.x, p.z); d -= .0055f * smooth(1.07f, .97f, y) * smooth(.942f, .962f, y) * std::sin(th * 9 + 2 * std::sin(th * 2.f)) ; } d += groove(gJacket, p, .0060f); }
        // open front above the zip
        float wd = .058f * std::pow(clampf((p.y - 1.255f) / .19f), .85f), cut = std::max(std::fabs(p.x) - wd, -(p.z - .005f)); if (p.y > 1.24f) d = smax(d, -cut, .010f); else if (p.y > 1.2f) d = smax(d, -std::max(cut, 1.255f - p.y), .010f);
        ArmC c = armC(K, p); V3 q = c.q; float hem = smax(jacketProf().d(p, -.002f), std::fabs(p.y - .915f) - .030f, .012f); d = smin(d, hem, .006f); V3 w0 = K.armS + K.armD * (L - .056f), w1 = K.armS + K.armD * (L - .016f); d = smin(d, smax(sdCap(q, w0, w1, .0375f, .0355f), c.a - (L - .006f), .006f), .006f); return d; };
    Part a; a.name = "jacket"; a.m = sdfMesh(f, {-.62f, .86f, -.18f}, {.62f, 1.49f, .18f}, .0078f); Mesh& m = a.m; m.sh = shJacket; size_t n = m.P.size(); a.fold.assign(n, 0); a.foldJ.assign(n, -1);
    float total = L + .19f; for (size_t i = 0; i < n; i++) { ArmC c = armC(K, m.P[i]); float w = armAmount(K, c, .075f, .11f); m.U[i] = mixf(1.6f, (L - c.a + .19f) / total, w); m.V[i] = c.s ? -1 : 1; float e = c.a - K.up; if (w > .9f && std::fabs(e) < .085f) { float front = .5f + .5f * c.f / std::max(.01f, c.r); a.foldJ[i] = c.s; a.fold[i] = front * front * (.0035f * std::cos(e * 115.f) - .0045f) * smooth(.085f, .04f, std::fabs(e)) - (1 - front) * .0035f * smooth(.06f, 0, std::fabs(e)); } }
    weigh(a, [&](size_t i) { return upperW(K, m.P[i], .075f, .112f); }); finish(a); return a;
}
Part makeCollar() { const Skel& K = skel(YASSINE); auto f = [](V3 p) { V3 q = p - V3{0, 0, -.020f}; float yl = p.y + .28f * p.z - 1.418f, r = .069f + .20f * yl + .35f * std::max(0.f, q.z) * std::max(0.f, yl) * 4, d = std::fabs(std::hypot(q.x, q.z * 1.02f) - r) - .0058f; d = smax(d, std::fabs(yl - .016f) - .036f, .008f); float wd = .040f + .28f * yl; return smax(d, -std::max(std::fabs(p.x) - wd, -q.z), .008f); };
    Part a; a.name = "collar"; a.m = sdfMesh(f, {-.13f, 1.36f, -.13f}, {.13f, 1.52f, .12f}, .0054f); a.m.sh = shCollar; weigh(a, [&](size_t i) { V3 p = a.m.P[i]; WS w; float n = .35f * smooth(1.42f, 1.47f, p.y); w.add(NECK, n); w.addAll(torsoW(K, p), 1 - n); return w; }); finish(a); return a; }
Part makeTee() { const Skel& K = skel(YASSINE); auto f = [&](V3 p) { float d = jacketBase(p, false) + .0125f, yl = p.y + .42f * p.z - 1.455f; d = smax(d, yl, .006f); return smax(d, std::max({1.16f - p.y, -.02f - p.z, std::fabs(p.x) - .095f}), .01f); }; Part a; a.name = "tee"; a.m = sdfMesh(f, {-.2f, 1.13f, -.06f}, {.2f, 1.48f, .16f}, .010f); a.m.sh = shTee; weigh(a, [&](size_t i) { return upperW(K, a.m.P[i], .075f, .112f); }); finish(a); return a; }
Part makeNeck(Who who) { const Skel& K = skel(who); bool y = who == YASSINE; float n = K.J[NECK].y, h = K.J[HEAD].y; auto f = [&](V3 p) { V3 q{std::fabs(p.x), p.y, p.z}; float r0 = y ? .055f : .049f, r1 = y ? .049f : .0445f; float d = sdCap(p, {0, n - .05f, -.026f}, {0, h + .012f, -.006f}, r0, r1); d = smin(d, sdEll(p - V3{0, n - (y ? .070f : .060f), -.012f}, y ? V3{.125f, .050f, .053f} : V3{.128f, .058f, .072f}), .06f); d = smin(d, sdCap(q, {.040f, h - .01f, -.022f}, {.012f, n - .012f, y ? .020f : .030f}, .012f, .008f), .022f); return smax(d, std::max(n - .125f - p.y, p.y - h - .03f), .012f); };
    Part a; a.name = "neck"; a.m = sdfMesh(f, {-.16f, n - .15f, -.11f}, {.16f, h + .05f, .10f}, .0076f); a.m.sh = shNeck; weigh(a, [&](size_t i) { V3 p = a.m.P[i]; WS w = neckW(K, p); return w; }); finish(a); return a; }
float trouserBase(V3 p) { const Skel& K = skel(YASSINE); static const Prof P{{{.78f, .120f, .100f, -.004f}, {.84f, .148f, .102f, -.002f}, {.90f, .152f, .107f, -.002f}, {.96f, .146f, .106f, -.002f}, {1.0f, .138f, .1f, 0}}}; V3 q{std::fabs(p.x), p.y, p.z}; float d = smax(P.d(p), std::max(.835f - p.y, p.y - .99f), .05f); d = smin(d, sdEll(q - V3{.064f, .850f, -.036f}, {.078f, .092f, .064f}), .06f); d = smax(d, jacketProf().d(p, -.0125f) - .8f * std::max(0.f, .868f - p.y), .022f);
    M4 b = K.bind[THIGH_L]; V3 h = b.t, D = -b.y, kn = h + D * K.th, an = h + D * (K.th + K.sh); float t = sdCap(q, h + V3{0, -.02f, -.008f}, h + D * .22f + V3{0, 0, -.006f}, .087f, .0765f); t = smin(t, sdCap(q, h + D * .22f + V3{0, 0, -.006f}, kn, .0765f, .0615f), .02f); t = smin(t, sdCap(q, kn, kn + D * .14f + V3{0, 0, -.010f}, .0605f, .0565f), .02f); t = smin(t, sdCap(q, kn + D * .14f + V3{0, 0, -.010f}, an + D * .05f, .0565f, .0450f), .02f); t = smax(t, .066f - p.y, .006f); return smin(d, t, .035f); }
Part makeTrouser() {
    const Skel& K = skel(YASSINE); auto base = [](V3 p) { return trouserBase(p); }; M4 lb0 = K.bind[THIGH_L];
    if (gTrouser.empty()) for (int s = 0; s < 2; s++) { float j = s ? .010f : 0; auto P = [&](float a, float ph) { ph *= DEG; V3 c = lb0.t - lb0.y * a, d = lb0.x * std::cos(ph) + V3{0, 0, 1} * std::sin(ph); if (s) c.x = -c.x, d.x = -d.x; return snap(base, c, d); }; auto leg = [&](float a0, float p0, float a1, float p1, float a2, float p2, float w, float l) { gTrouser.push_back(bez(P(a0, p0), P(a1, p1), P(a2, p2), w, l)); };
        // crotch pull, knee star, shin, ankle stack. phi 0 outer, 90 front, 180 inner, 270 back
        leg(.060f, 165, .070f, 120, .040f + j, 70, .0085f, .0012f); leg(.080f, 160, .110f, 115, .115f + j, 70, .0075f, 0); leg(.100f, 175, .150f, 140, .205f, 110, .0060f, 0);
        leg(.395f + j, 160, .370f, 120, .325f, 85, .0080f, .0010f); leg(.440f, 165, .465f + j, 130, .510f, 100, .0080f, .0010f); leg(.420f, 20, .395f, 50, .350f + j, 75, .0065f, 0); leg(.450f, 15, .480f, 45, .530f, 65, .0065f, 0); leg(.425f, 215, .405f, 260, .390f + j, 310, .0090f, .0012f); leg(.455f, 320, .470f, 280, .480f, 235, .0080f, 0);
        leg(.700f, 150, .690f + j, 100, .655f, 55, .0080f, .0010f); leg(.735f, 30, .725f, 80, .700f + j, 130, .0085f, .0010f); leg(.765f, 140, .755f, 95, .735f, 50, .0075f, 0); leg(.705f, 330, .690f, 280, .655f, 230, .0080f, 0); leg(.745f, 210, .735f, 255, .710f, 310, .0080f, .0010f); leg(.660f, 160, .620f, 135, .565f, 118, .0060f, 0);
        leg(.075f, 220, .055f, 255, .050f + j, 300, .0080f, .0010f); leg(.095f, 215, .135f, 250, .160f, 280, .0065f, 0); }
    auto f = [&](V3 p) { float d = trouserBase(p); if (d < .05f) { V3 q{std::fabs(p.x), p.y, p.z}; V3 r = q - lb0.t; float a = -dot(r, lb0.y), o = dot(r, lb0.x), ang = std::atan2(r.z, o); if (ang < 0) ang += 2 * PI; if (a > .2f) d -= rings(LEG, 8, a + (p.x < 0 ? .011f : 0), ang) * smooth(.2f, .3f, a); d += groove(gTrouser, p, .0060f); V3 an = lb0.t - lb0.y * (K.th + K.sh); d = smax(d, -smax(std::hypot(q.x - an.x, q.z - an.z) - .029f, p.y - .078f, .008f), .005f); } return d; };
    Part a; a.name = "trousers"; a.m = sdfMesh(f, {-.27f, .05f, -.17f}, {.27f, 1.01f, .16f}, .008f); Mesh& m = a.m; m.sh = shTrouser; size_t n = m.P.size(); a.fold.assign(n, 0); a.foldJ.assign(n, -1);
    for (size_t i = 0; i < n; i++) { V3 p = m.P[i], q{std::fabs(p.x), p.y, p.z}, r = q - lb0.t; float e = -dot(r, lb0.y) - K.th; if (std::fabs(e) < .10f) { float back = .5f - .5f * r.z / std::max(.01f, std::hypot(dot(r, lb0.x), r.z)); a.foldJ[i] = 2 + (p.x < 0); a.fold[i] = back * back * (.0040f * std::cos(e * 95) - .0050f) * smooth(.10f, .05f, std::fabs(e)) - (1 - back) * .0020f * smooth(.07f, 0, std::fabs(e)); } }
    weigh(a, [&](size_t i) { return legW(K, m.P[i]); }); finish(a); return a;
}
float tab(const float (*t)[2], int n, float x) { if (x <= t[0][0]) return t[0][1]; for (int i = 1; i < n; i++) if (x < t[i][0]) { float u = (x - t[i - 1][0]) / (t[i][0] - t[i - 1][0]); return mixf(t[i - 1][1], t[i][1], u * u * (3 - 2 * u)); } return t[n - 1][1]; }
float soleOutline(V3 p) { static const float W[][2] = {{-.062f, .018f}, {-.045f, .031f}, {0, .0315f}, {.05f, .0335f}, {.115f, .0465f}, {.155f, .0415f}, {.185f, .026f}, {.197f, .012f}}, C[][2] = {{-.06f, 0}, {.04f, .003f}, {.12f, .001f}, {.19f, -.010f}}; float d = std::fabs(p.x - tab(C, 4, p.z)) - tab(W, 8, p.z); return smax(d * .9f, std::max(-.062f - p.z, p.z - .197f), .02f); }
Part makeShoes() {
    const Skel& K = skel(YASSINE); auto f = [](V3 p) { float sole = smax(soleOutline(p), std::fabs(p.y - .0145f + .010f * smooth(.13f, .2f, p.z) * -1) - .0135f, .006f);
        float u = sdEll(p - V3{-.003f, .034f, .125f}, {.0455f, .0335f, .069f}); u = smin(u, sdCap(p, {0, .043f, .105f}, {0, .073f, .020f}, .035f, .036f), .03f); u = smin(u, sdEll(p - V3{0, .050f, -.022f}, {.0345f, .055f, .0385f}), .025f); u = smin(u, sdCap(p, {0, .07f, -.008f}, {0, .098f, -.010f}, .036f, .035f), .015f); u = smax(u, soleOutline(p) + .002f, .012f); u = smax(u, .012f - p.y, .004f); u = smax(u, p.y - .098f - .15f * -p.z, .008f); return smin(u, sole, .004f); };
    Mesh s = sdfMesh(f, {-.07f, -.01f, -.085f}, {.07f, .125f, .215f}, .0058f); s.O = s.P; Part a; a.name = "shoes"; V3 at = K.bind[FOOT_L].t; at.y = 0; Mesh l = s; for (auto& p : l.P) p += at; Mesh r = mirrorX(l); a.m.append(l); a.m.append(r); a.m.sh = shShoe; weigh(a, [&](size_t i) { return footW(K, a.m.P[i]); }); finish(a); return a;
}
// ============================================================ hands (both characters)
float handSdf(V3 q, bool longArm, float armLen, float soft) {
    float d = 1e9f; const V3 W[4] = {{.000f, -.004f, .0125f}, {.002f, -.003f, .004f}, {.002f, -.003f, -.005f}, {0, -.004f, -.0125f}};
    for (int i = 0; i < 4; i++) d = std::min(d, 1e9f), d = i ? smin(d, sdCap(q, W[i], FING[i].base + V3{.0005f, .004f, 0}, .0130f, i == 3 ? .0098f : .0112f), .014f) : sdCap(q, W[i], FING[i].base + V3{.0005f, .004f, 0}, .0130f, .0112f);
    d = smin(d, sdEll(q - V3{-.0105f, -.045f, .022f}, {.0140f, .031f, .0150f}), .014f); d = smin(d, sdEll(q - V3{-.0090f, -.046f, -.0215f}, {.0115f, .034f, .0125f}), .014f);
    d = smax(d, -(sdEll(q - V3{-.0235f, -.052f, .000f}, {.0085f, .026f, .012f})), .012f);
    // wrist and forearm: oval, thickening toward the elbow
    { float y = q.y, t = clampf((y - .015f) / .19f), rx = mixf(.0165f, .034f, smooth(0, 1, t)) * soft, rz = mixf(.0228f, .038f, smooth(0, .85f, t)) * soft; float e = std::hypot(q.x / rx, q.z / rz), l = std::hypot(q.x, q.z); float w = (e < 1e-3f ? -rx : l * (1 - 1 / e)) * .9f; w = smax(w, std::max(-.004f - y, y - armLen), .012f); d = smin(d, w, .022f); if (longArm) (void)0; }
    float fg = 1e9f; for (auto& F : FING) { M4 b = T(F.base) * Rx(F.fan); V3 l = b.ipt(q); float a1 = F.l[0], a2 = a1 + F.l[1], a3 = a2 + F.l[2]; if (l.y > .03f || std::fabs(l.z) > .05f) { fg = std::min(fg, len(l) - .02f); continue; }
        float k = soft; float e = sdCap(l, {0, .004f, 0}, {0, -a1, 0}, F.r[0] * k, F.r[1] * k); e = smin(e, sdCap(l, {0, -a1, 0}, {-.0004f, -a2, 0}, F.r[1] * k, F.r[2] * k), .003f); e = smin(e, sdCap(l, {-.0004f, -a2, 0}, {-.0012f, -a3 + .001f, 0}, F.r[2] * k, F.r[3] * k), .003f);
        e -= .0006f * std::exp(-std::pow((l.y + a1) / .005f, 2.f)) * smooth(-.2f, .8f, l.x / .008f); e += .0007f * std::exp(-std::pow((l.y + (a1 + a2) * .5f) / .010f, 2.f)); fg = std::min(fg, e); }
    d = smin(d, fg, .009f);
    float t = sdCap(q, TH_B[0], TH_B[1], .0145f * soft, .0112f * soft); t = smin(t, sdCap(q, TH_B[1], TH_B[2], .0108f * soft, .0096f * soft), .004f); t = smin(t, sdCap(q, TH_B[2], TH_B[3] + (TH_B[3] - TH_B[2]) * -.02f, .0096f * soft, .0068f * soft), .003f); d = smin(d, t, .013f);
    return d;
}
Part makeHands(Who who) {
    const Skel& K = skel(who); bool y = who == YASSINE; float armL = y ? .075f : (K.fo - .080f) / K.hs, soft = y ? 1 : 1.02f; Part a; a.name = "hands"; Mesh h = sdfMesh([&](V3 q) { return handSdf(q, !y, armL, soft); }, {-.045f, -.215f, -.062f}, {.045f, armL + .012f, .095f}, y ? .0028f : .0030f); if (!y) { }
    std::vector<V3> can = h.P, cn = h.N; float L = K.up + K.fo, total = L + .19f;
    for (int s = 0; s < 2; s++) { Mesh m = s ? mirrorX(h) : h; const M4& b = K.bind[ab(HAND_L, s)]; for (size_t i = 0; i < m.P.size(); i++) m.P[i] = b.pt(m.P[i] * K.hs), m.N[i] = b.dir(m.N[i]), m.O[i] = can[i], m.On[i] = cn[i], m.U[i] = (can[i].y + .19f) / total, m.V[i] = s ? -1 : 1; a.m.append(m); }
    a.m.sh = shHand; size_t n = can.size(); weigh(a, [&](size_t i) { int s = i >= n; V3 q = can[i % n]; return handW(K, q, s, L - q.y * K.hs); }); finish(a); return a;
}
// ============================================================ sculpting: mother
const Prof& bodiceProf() { static Prof p{{{.90f, .150f, .118f, 0}, {.955f, .131f, .104f, 0}, {1.02f, .137f, .107f, .002f}, {1.10f, .150f, .114f, .004f}, {1.18f, .147f, .109f, -.002f}, {1.24f, .118f, .090f, -.012f}, {1.285f, .078f, .070f, -.018f}, {1.315f, .062f, .060f, -.02f}}}; return p; }
float bodiceBase(V3 p) { const Skel& K = skel(MOTHER); ArmC c = armC(K, p); V3 q = c.q, S = K.armS; float d = smax(bodiceProf().d(p), std::max(.935f - p.y, p.y - 1.322f), .012f); d = smin(d, sdEll(q - V3{.066f, 1.118f, .070f}, {.068f, .066f, .060f}), .055f); d = smin(d, sdCap(q, {.035f, S.y + .046f, -.018f}, {S.x - .010f, S.y - .008f, -.012f}, .030f, .0465f), .07f);
    V3 e = S + K.armD * K.up, w = S + K.armD * (K.up + .128f); float a = sdCap(q, S + V3{-.008f, -.008f, 0}, e, .0530f, .0465f); a = smin(a, sdCap(q, e, w,   .0465f, .0545f), .02f); a = smax(a, c.a - (K.up + .118f), .004f); a = smax(a, -smax(c.r - .0390f, K.up + .098f - c.a, .008f), .003f); return smin(d, a, .042f); }
Part makeBodice() {
    const Skel& K = skel(MOTHER); auto base = [](V3 p) { return bodiceBase(p); };
    if (gBodice.empty()) for (int s = 0; s < 2; s++) { float m = s ? -1 : 1, j = s ? .008f : 0; auto arm = [&](float a0, float p0, float a1, float p1, float a2, float p2, float w, float l) { auto P = [&](float a, float ph) { V3 c = onArm(K, a, ph * DEG, 0, s), d = onArm(K, a, ph * DEG, 1, s) - c; return snap(base, c, d); }; gBodice.push_back(bez(P(a0, p0), P(a1, p1), P(a2, p2), w, l)); }; auto tor = [&](float x0, float y0, float x1, float y1, float x2, float y2, float side, float w, float l) { auto P = [&](float x, float y) { return snap(base, {x, y, 0}, {x * 1.2f, 0, side * .12f}); }; gBodice.push_back(bez(P(x0, y0), P(x1, y1), P(x2, y2), w, l)); };
        arm(.255f, 100, .235f, 55, .200f + j, 20, .0080f, .0010f); arm(.270f, 125, .300f + j, 165, .335f, 200, .0070f, 0); arm(.265f, 275, .235f, 315, .195f, 345, .0065f, 0); arm(.090f, 150, .065f + j, 110, .035f, 75, .0075f, .0010f); arm(.110f, 140, .115f, 100, .105f, 60, .0060f, 0); arm(.090f, 215, .070f, 255, .040f + j, 290, .0075f, 0);
        tor(m * .140f, 1.135f, m * .125f, 1.095f, m * (.110f + j), 1.040f, 1, .0080f, .0010f); tor(m * .115f, .966f, m * .105f, 1.000f, m * .090f, 1.045f + j, 1, .0080f, .0010f); tor(m * .070f, .966f, m * .068f, .995f, m * .060f, 1.030f, 1, .0065f, 0); tor(m * .030f, .966f, m * .032f, .985f, m * .036f, 1.012f, 1, .0055f, 0); tor(m * .130f, 1.13f, m * .10f, 1.10f, m * .055f, 1.08f + j, -1, .0080f, .0010f); tor(m * .10f, .966f, m * .09f, 1.00f, m * .065f, 1.05f, -1, .0080f, 0); tor(m * .04f, .966f, m * .04f, .99f, m * .03f, 1.03f, -1, .0065f, 0); }
    auto f = [&](V3 p) { float d = bodiceBase(p); if (d < .04f) d += groove(gBodice, p, .0050f); float ax = std::fabs(p.x), n = ax * .92f - (p.y - 1.232f) * .60f; if (p.z > -.03f && p.y > 1.2f) d = smax(d, -std::max(n * .9f, -(p.z - .0f)), .006f); d = smax(d, p.y + .10f * p.z - 1.306f, .006f); return d; };
    Part a; a.name = "bodice"; a.m = sdfMesh(f, {-.46f, .915f, -.16f}, {.46f, 1.34f, .17f}, .0074f); Mesh& m = a.m; m.sh = shBodice; float L = K.up + K.fo, total = L + .19f; for (size_t i = 0; i < m.P.size(); i++) { ArmC c = armC(K, m.P[i]); m.U[i] = mixf(1.6f, (L - c.a + .19f) / total, armAmount(K, c, .06f, .095f)); m.V[i] = c.s ? -1 : 1; }
    weigh(a, [&](size_t i) { return upperW(K, m.P[i], .062f, .098f); }); finish(a); return a;
}
Part makeBelt() { const Skel& K = skel(MOTHER); auto f = [](V3 p) { return smax(bodiceProf().d(p, .0065f), std::fabs(p.y - .955f + .03f * p.z) - .019f, .008f); }; Part a; a.name = "belt"; a.m = sdfMesh(f, {-.17f, .92f, -.14f}, {.17f, .99f, .14f}, .0075f); a.m.sh = shBelt; weigh(a, [&](size_t i) { return torsoW(K, a.m.P[i]); }); finish(a); return a; }
const Prof& skirtProf() { static Prof p{{{.26f, .238f, .212f, .006f}, {.45f, .214f, .190f, .003f}, {.65f, .193f, .169f, -.004f}, {.80f, .178f, .152f, -.008f}, {.88f, .160f, .134f, -.006f}, {.955f, .131f, .104f, 0}, {1.0f, .131f, .104f, 0}}}; static bool o = (p.n = 2.05f, true); (void)o; return p; }
Part makeSkirt() {
    const Skel& K = skel(MOTHER); (void)K; auto f = [](V3 p) { float th = std::atan2(p.x, p.z), hang = smooth(.93f, .28f, p.y), am = .030f * std::pow(hang, 1.2f) + .0015f, g = am * drapeF(th, p.y); float o = skirtProf().d(p, g), d = smax(o, std::max(.285f + .004f * std::sin(th * 5) - p.y, p.y - .962f), .006f); return smax(d, -smax(o + .021f, p.y - .345f, .02f), .003f); };
    Part a; a.name = "skirt"; a.m = sdfMesh(f, {-.31f, .26f, -.28f}, {.31f, .98f, .28f}, .0088f); a.m.sh = shSkirt;
    weigh(a, [&](size_t i) { V3 p = a.m.P[i]; float t = smooth(.90f, .52f, p.y) * .80f, L = smooth(-.13f, .13f, p.x), k = smooth(.50f, .36f, p.y) * .55f; WS w; w.add(HIPS, 1 - t); for (int s = 0; s < 2; s++) { float m = t * (s ? 1 - L : L); w.add(lb(THIGH_L, s), m * (1 - k)); w.add(lb(SHIN_L, s), m * k); } return w; }); finish(a); return a;
}
Part makeFeetM() {
    const Skel& K = skel(MOTHER); V3 at = K.bind[FOOT_L].t, kn = K.bind[SHIN_L].t; at.y = 0; V3 k = kn - at; auto f = [&](V3 p) { V3 o = p; o.z *= 1.06f; float sole = smax(soleOutline(o), std::fabs(p.y - .010f) - .009f, .005f), u = sdEll(o - V3{-.003f, .030f, .120f}, {.043f, .027f, .068f}); u = smin(u, sdCap(o, {0, .036f, .105f}, {0, .062f, .018f}, .029f, .030f), .03f); u = smin(u, sdEll(o - V3{0, .042f, -.022f}, {.029f, .040f, .034f}), .02f); u = smax(u, soleOutline(o) + .003f, .012f); u = smax(u, .010f - p.y, .003f);
        float s = sdCap(p, {0, .055f, -.004f}, {k.x * .28f, .17f, -.004f}, .0285f, .0300f); s = smin(s, sdCap(p, {k.x * .28f, .17f, -.004f}, {k.x * .7f, .32f, -.014f}, .0305f, .0440f), .04f); s = smin(s, sdCap(p, {k.x * .7f, .32f, -.014f}, k, .0480f, .0450f), .03f); s = smax(s, p.y - .37f, .01f); return smin(smin(u, s, .02f), sole, .004f); };
    Mesh s = sdfMesh(f, {-.075f, -.01f, -.085f}, {.085f, .40f, .20f}, .0064f); s.O = s.P; Part a; a.name = "feet"; Mesh l = s; for (auto& p : l.P) p += at; a.m.append(l); a.m.append(mirrorX(l)); a.m.sh = shFootM; weigh(a, [&](size_t i) { return footW(K, a.m.P[i]); }); finish(a); return a;
}
// The seated skirt is not skinned: it is draped (sculpted) over the posed legs in root space, and cached while the legs hold still.
const Mesh& seatedSkirt(const M4& root, const Full& F) {
    static Mesh m; static std::vector<int> key; static uint64_t tick = 0; (void)tick; const Skel& K = skel(MOTHER); V3 h[2], k[2], a[2]; M4 H = F.b[HIPS]; M4 hl; hl.x = root.idir(H.x); hl.y = root.idir(H.y); hl.z = root.idir(H.z); hl.t = root.ipt(H.t); std::vector<int> q; auto pk = [&](V3 v, float s) { for (int i = 0; i < 3; i++) q.push_back(int(std::lround(v[i] * s))); };
    for (int s = 0; s < 2; s++) { h[s] = root.ipt(F.b[lb(THIGH_L, s)].t); k[s] = root.ipt(F.b[lb(SHIN_L, s)].t); a[s] = root.ipt(F.b[lb(FOOT_L, s)].t); pk(k[s], 700); pk(a[s], 700); } pk(hl.t, 700); pk(hl.x, 200); pk(hl.y, 200); if (q == key) return m; key = q;
    V3 mid = (k[0] + k[1]) * .5f, fc = (a[0] + a[1]) * .5f; bool up = std::min(k[0].y, k[1].y) > .30f; V3 cen = (mid + hl.t) * .5f; float bot = 1e9f; for (int s = 0; s < 2; s++) bot = std::min({bot, a[s].y - .075f, k[s].y - .09f}); bot = std::max(bot, 0.f);
    auto base = [&](V3 p) { V3 l = hl.ipt(p); float d = sdEll(l - V3{0, -.045f, -.010f}, {.178f, .125f, .150f}); { float y = l.y, t = clampf((y + .03f) / .13f), rx = mixf(.172f, .1290f, t * t * (3 - 2 * t)), rz = mixf(.140f, .1020f, t * t * (3 - 2 * t)); float e = std::hypot(l.x / rx, l.z / rz), r = std::hypot(l.x, l.z); float c = (e < 1e-3f ? -rz : r * (1 - 1 / e)) * .85f; c = smax(c, std::max(-.04f - y, y - .082f), .006f); d = smin(d, c, .04f); d = smax(d, y - .084f, .006f); }
        for (int s = 0; s < 2; s++) { V3 kk = k[s]; d = smin(d, sdCap(p, h[s], kk, .100f, .070f), .06f); d = smin(d, sdCap(p, kk, a[s], .068f, .052f), .05f); }
        V3 u0 = mix(h[0], k[0], .62f), u1 = mix(h[1], k[1], .62f); u0.y -= .035f; u1.y -= .035f; d = smin(d, sdCap(p, u0, u1, .055f, .055f), .11f);                       // the lap, slung between the thighs
        if (!up) { V3 e = p - V3{cen.x, bot + .012f, cen.z + .06f}; float rx = std::fabs(k[0].x - k[1].x) * .5f + .085f, rz = (std::max(a[0].z, a[1].z) - cen.z) + .06f; float th = std::atan2(e.x, e.z), wv = 1 + .045f * std::sin(th * 7) + .03f * std::sin(th * 13 + 1); d = smin(d, sdEll(e, {rx * wv, .030f, rz * wv}), .055f); }
        else { for (int i = 0; i < 5; i++) { float t = .06f + .22f * i; d = smin(d, sdCap(p, mix(k[0], a[0], t), mix(k[1], a[1], t), .050f, .050f), .07f); } { V3 w0 = mix(h[0], k[0], .85f), w1 = mix(h[1], k[1], .85f); d = smin(d, sdCap(p, w0, w1, .055f, .055f), .09f); } V3 c0 = mix(k[0], a[0], .8f), c1 = mix(k[1], a[1], .8f); d = smin(d, sdCap(p, c0, c1, .055f, .055f), .07f); d = smax(d, -(p.y - bot - .050f), .01f); }
        return smax(d, bot + .001f - p.y, .008f); };
    gSeat.clear(); auto S = [&](V3 p0, V3 p1, V3 p2, V3 dir, float w, float l) { gSeat.push_back(bez(snap(base, p0, dir), snap(base, p1, dir), snap(base, p2, dir), w, l)); }; V3 Up{0, 1, .35f};
    for (int s = 0; s < 2; s++) { float m = s ? -1 : 1; V3 kk = k[s], hh = h[s]; V3 along = norm(kk - hh), side = norm(cross(along, V3{0, 1, 0})) * m; auto pt = [&](float t, float o) { return mix(hh, kk, t) + side * o; };
        S(pt(.97f, .02f), pt(.66f, .045f), pt(.34f, .02f), Up, .0100f, .0012f); S(pt(.94f, -.03f), pt(.62f, -.045f), pt(.30f, -.02f), Up, .0085f, 0); S(pt(.10f, .03f), pt(.32f, .055f), pt(.55f, .045f), Up, .0085f, .0010f); S(pt(.05f, -.02f), pt(.25f, -.03f), pt(.45f, 0), Up, .0075f, 0);
        V3 o = V3{m * .8f, .25f, .6f}; V3 lo = kk; lo.y = bot + .02f; S(kk + V3{-m * .01f, .0f, .02f}, mix(kk, lo, .5f) + V3{-m * .05f, 0, .05f}, lo + V3{-m * .09f, 0, .07f}, o, .0090f, .0010f); S(kk + V3{0, -.01f, -.02f}, mix(kk, lo, .6f) + V3{0, 0, -.05f}, lo + V3{-m * .02f, 0, -.10f}, {m * 1.f, .2f, 0}, .0085f, 0); }
    for (int i = 0; i < 3; i++) { float t = .45f + i * .20f; V3 l = mix(h[0], k[0], t), r = mix(h[1], k[1], t - .05f), c = (l + r) * .5f; l = mix(c, l, .72f); r = mix(c, r, .5f - .1f * i); c.y -= .05f; c.z += .04f; S(l, c, r, Up, .0085f - i * .0008f, i == 1 ? .0010f : 0); }
    { V3 f0 = fc; f0.y = bot + .03f; for (int i = 0; i < 4; i++) { float x = -.12f + .08f * i; S(f0 + V3{x * 1.5f, 0, .12f}, f0 + V3{x * 1.2f, .02f, .03f}, f0 + V3{x * .7f, .05f, -.08f}, Up, .0080f, i & 1 ? .0010f : 0); } }
    V3 lo{1e9f, 1e9f, 1e9f}, hi = -lo; for (V3 v : {h[0], h[1], k[0], k[1], a[0], a[1], hl.t}) for (int i = 0; i < 3; i++) lo[i] = std::min(lo[i], v[i] - .19f), hi[i] = std::max(hi[i], v[i] + .19f); lo.y = std::max(lo.y, bot - .01f);
    m = sdfMesh([&](V3 p) { float d = base(p); if (d < .04f) d += groove(gSeat, p, .0075f); return d; }, lo, hi, .0075f); m.sh = shSkirt; (void)K; return m;
}
struct Body { std::vector<Part> parts; };
const Body& body(Who who) { static Body B[2]; static bool ok[2]; if (!ok[who]) { ok[who] = true; auto& p = B[who].parts; if (who == YASSINE) { p.push_back(makeJacket()); p.push_back(makeCollar()); p.push_back(makeTee()); p.push_back(makeTrouser()); p.push_back(makeShoes()); } else { p.push_back(makeBodice()); p.push_back(makeBelt()); p.push_back(makeSkirt()); p.push_back(makeFeetM()); } p.push_back(makeNeck(who)); p.push_back(makeHands(who)); for (auto& a : p) { std::string n = a.name; a.ink = n == "hands" ? .72f : n == "neck" || n == "collar" || n == "tee" ? .8f : n == "shoes" || n == "feet" ? .85f : 1; }
        if (getenv("RIG_STATS")) for (auto& a : p) fprintf(stderr, "%-9s %6zu tris\n", a.name, a.m.F.size()); } return B[who]; }
float capDist(V3 p, V3 a, V3 b, float ra, float rb, V3& g) { V3 q = p - a, d = b - a; float h = clampf(dot(q, d) / dot(d, d)); V3 r = q - d * h; float l = len(r); g = r * (1 / std::max(l, 1e-5f)); return l - mixf(ra, rb, h); }
}  // namespace
// ============================================================ public
Posed solve(Who who, const Pose& p) { Full F = solveAll(who, p); Posed o; for (int i = 0; i < BONES; i++) o.b[i] = F.b[i]; const Skel& K = skel(who); for (int s = 0; s < 2; s++) { o.fingertip[s] = F.b[xb(MID3, s)].pt({0, -(FING[1].l[2] + FING[1].r[3]) * K.hs, 0}); o.palm[s] = F.b[ab(HAND_L, s)].pt(V3{(s ? 1 : -1) * .014f, -.056f, .002f} * K.hs); } return o; }
void emit(World& w, Who who, const Pose& p, const Face& f, const CharOpts& o) {
    const Skel& K = skel(who); const Body& B = body(who); Full F = solveAll(who, p); DQ dq[NB]; M4 lm[NB]; for (int i = 0; i < NB; i++) { const M4& b = K.bind[i]; M4 inv; inv.x = {b.x.x, b.y.x, b.z.x}; inv.y = {b.x.y, b.y.y, b.z.y}; inv.z = {b.x.z, b.y.z, b.z.z}; inv.t = -inv.dir(b.t); lm[i] = F.b[i] * inv; dq[i] = toDQ(lm[i]); } float lift[2]; for (int s = 0; s < 2; s++) { float c = dot(lm[CHEST].idir(lm[ab(UPARM_L, s)].x), V3{1, 0, 0}) + dot(lm[CHEST].idir(lm[ab(UPARM_L, s)].y), V3{0, 1, 0}) + dot(lm[CHEST].idir(lm[ab(UPARM_L, s)].z), V3{0, 0, 1}); lift[s] = .9f * smooth(75 * DEG, 125 * DEG, std::acos(clampf((c - 1) * .5f, -1, 1))); }   // straight skinning under a raised arm
    std::vector<float> prm(P_N); prm[P_WHO] = who; prm[P_PALE] = o.pale; prm[P_DRAIN0] = o.drain[0]; prm[P_DRAIN1] = o.drain[1]; for (int i = 0; i < 4; i++) prm[P_ELB0 + i] = F.bend[i];
    bool cam = o.mask & CAM; auto push = [&](Mesh&& m, float ik) { m.prm = prm; m.mask = o.mask; m.ink = cam ? 1.8f * o.ink * ik : 0; w.moving.push_back(std::move(m)); };
    float flex = 0; for (int s = 0; s < 2; s++) flex = std::max(flex, std::acos(clampf(dot(F.b[HIPS].y, F.b[lb(THIGH_L, s)].y), -1, 1))); bool seat = who == MOTHER && flex > 62 * DEG; prm[P_SEAT] = seat;
    V3 hj[2], kj[2], aj[2]; for (int s = 0; s < 2; s++) hj[s] = F.b[lb(THIGH_L, s)].t, kj[s] = F.b[lb(SHIN_L, s)].t, aj[s] = F.b[lb(FOOT_L, s)].t; float tw = World::now; const M4& root = p.root; V3 wd = norm(o.windDir);
    for (auto& a : B.parts) { std::string n = a.name; if (seat && (n == "skirt" || (n == "feet" && std::min(root.ipt(kj[0]).y, root.ipt(kj[1]).y) < .30f))) continue;
        bool jk = n == "jacket", sk = n == "skirt"; const std::vector<V3>& rest = a.B;
        Mesh m = skin(a, dq, lm, lift, F.bend, [&](int i, V3& q) { V3 r = rest[i];
            if (jk && r.y < 1.14f && std::fabs(r.x) < .24f) { float k = smooth(1.14f, 1.0f, r.y); for (int s = 0; s < 2; s++) { V3 g; float d = capDist(q, hj[s], kj[s], .098f, .074f, g) - .004f; if (d < 0) q += g * (-d * k); } if (o.wind > 0) { float h = smooth(1.12f, .9f, r.y); q += wd * (o.wind * h * h * (.010f + .010f * std::sin(tw * 5.2f + r.x * 9 + r.y * 7))); } }
            if (sk) { bool in = r.y < .37f && a.Bn[i].x * r.x + a.Bn[i].z * r.z < 0; float h = smooth(.88f, .28f, r.y); if (r.y < .60f) for (int s = 0; s < 2; s++) { V3 g; float d = capDist(q, kj[s], aj[s], .054f, .044f, g) - (in ? .001f : .013f); if (d < 0) q += g * -d; } if (r.y < .85f) for (int s = 0; s < 2; s++) { V3 g; float d = capDist(q, hj[s], kj[s], .080f, .056f, g) - (in ? .0f : .012f); if (d < 0) q += g * -d; } if (o.wind > 0) q += wd * (o.wind * h * h * (.035f + .022f * std::sin(tw * 4.1f + r.x * 6 + r.z * 5 - r.y * 8))) + V3{0, .008f * o.wind * h * h * std::sin(tw * 5.3f + r.z * 11), 0}; } });
        push(std::move(m), a.ink); }
    if (seat) { Mesh m = seatedSkirt(p.root, F); for (size_t i = 0; i < m.P.size(); i++) m.P[i] = p.root.pt(m.P[i]), m.N[i] = p.root.dir(m.N[i]); push(std::move(m), 1); }
    if (who == MOTHER && o.bangle) { static const Mesh ring = [] { std::vector<V3> c; std::vector<float> r; Mesh m; const int N = 56, M = 12; for (int i = 0; i <= N; i++) for (int j = 0; j <= M; j++) { float a = 2 * PI * i / N, b = 2 * PI * j / M; V3 e{std::cos(a) * .92f, 0, std::sin(a) * 1.06f}, n = norm(e) * std::cos(b) + V3{0, std::sin(b), 0}; float rr = .0033f + .0005f * std::cos(a * 14); m.add(e * .0315f + V3{n.x * rr, n.y * rr * 1.25f, n.z * rr}, norm(V3{n.x, n.y * .8f, n.z}), float(i) / N, float(j) / M); } for (int i = 0; i < N; i++) for (int j = 0; j < M; j++) { int q = i * (M + 1) + j; m.quad(q, q + 1, q + M + 2, q + M + 1); } return m; }();
        const M4& fr = F.b[xb(FO2, 1)]; const M4& up = fr; V3 dn = up.idir({0, -1, 0}); float along = clampf(-dn.y); M4 x = fr * T({clampf(dn.x, -1, 1) * .0045f, -K.fo + mixf(.050f, .016f, along), clampf(dn.z, -1, 1) * .0030f}) * Rz(9 * DEG) * Rx(7 * DEG); Mesh m; m.append(ring, x); m.sh = shGold; push(std::move(m), .7f); }
    size_t n0 = w.moving.size(); emitHead(w, who, F.b[HEAD], F.b[CHEST], f, o); if (!cam) for (size_t i = n0; i < w.moving.size(); i++) w.moving[i].ink = 0;   // an ink hull would show an invisible body
}
// ============================================================ poses
static void plantFoot(Who who, Pose& p, int s, V3 at, float yaw, float kneeOut = .06f) { const Skel& K = skel(who); float q = s ? -1 : 1; auto& l = p.leg[s]; l.on = true; l.target = p.root.pt({at.x, at.y + K.ank, at.z}); l.orient = rotOnly(p.root) * Ry(yaw); l.useOrient = true; V3 k = V3{at.x + q * kneeOut, .5f, at.z} + Ry(yaw).dir({0, 0, 1.2f}); l.pole = p.root.pt(k); }
static void restArms(Who, Pose& p, float amt = 1) { for (int s = 0; s < 2; s++) { float q = s ? -1 : 1; p.rot[ab(UPARM_L, s)] = V3{4 * DEG, q * 10 * DEG, q * 11 * DEG} * amt; p.rot[ab(FOREARM_L, s)] = {-17 * DEG * amt, -q * 12 * DEG, 0}; p.rot[ab(HAND_L, s)] = {-3 * DEG, -q * 8 * DEG, -q * 3 * DEG}; p.curl[s] = .27f; p.rot[ab(CLAV_L, s)] = {}; } }
Pose stand(Who who, M4 root) {
    Pose p; p.root = root; bool y = who == YASSINE; p.hips = {-.022f, -.012f, .004f}; p.rot[HIPS] = {2 * DEG, 3 * DEG, -3.0f * DEG}; p.rot[SPINE] = {-2 * DEG, -1 * DEG, 2.5f * DEG}; p.rot[CHEST] = {-1 * DEG, -3 * DEG, 2.2f * DEG}; p.rot[NECK] = {7 * DEG, 0, -1 * DEG}; p.rot[HEAD] = {-5 * DEG, 0, -1.5f * DEG};
    restArms(who, p); if (y) { p.rot[UPARM_L].x += 3 * DEG; p.rot[FOREARM_R].x -= 6 * DEG; plantFoot(who, p, 0, {.125f, 0, .035f}, 16 * DEG); plantFoot(who, p, 1, {-.088f, 0, -.02f}, -7 * DEG); }
    else { p.hips.y = -.010f; for (int s = 0; s < 2; s++) p.rot[ab(FOREARM_L, s)].x -= 10 * DEG; plantFoot(who, p, 0, {.092f, 0, .03f}, 12 * DEG); plantFoot(who, p, 1, {-.074f, 0, -.012f}, -8 * DEG); } return p;
}
float walkLength(Who who, float stride) { return (who == YASSINE ? 1.26f : 1.02f) * stride; }
Pose walk(Who who, M4 root, float phase, float stride, float slump) {
    const Skel& K = skel(who); Pose p; p.root = root; float L = walkLength(who, stride), sl = clampf(slump), str = std::sqrt(std::min(1.2f, stride)); phase -= std::floor(phase); const float duty = mixf(.62f, .68f, sl); float w = 2 * PI * phase, heel = -.052f, ball = K.J[TOE_L].z, hx = mixf(.062f, .078f, sl) * (who == YASSINE ? 1 : .9f);
    // phase 0: LEFT heel strikes. Each foot is pinned to the ground while it carries weight (ground runs backwards at L per cycle in character space).
    for (int s = 0; s < 2; s++) { float q = s ? -1 : 1, u = phase + (s ? .5f : 0); u -= std::floor(u); const float yaw = q * mixf(6, 11, sl) * DEG; float land = L * duty * .5f - .030f - .02f * sl; float strike = -mixf(20, 8, sl) * DEG * str, off = mixf(52, 36, sl) * DEG * str;
        auto ankle = [&](float zAnk0, float a) { V3 piv{0, 0, a < 0 ? heel : ball}; V3 r = Rx(a).dir(V3{0, K.ank, 0} - piv) + piv; return V3{0, 0, zAnk0} + Ry(yaw).dir(r); };      // foot pitched by a about its heel or ball
        auto stance = [&](float t, float& a) { a = t < .12f ? strike * (1 - ease(t / .12f)) : off * std::pow(smooth(.52f, 1.02f, t), 1.35f) * 1.02f; return ankle(land - L * duty * t, a); };
        float a, toe = 0; V3 an; if (u < duty) { float t = u / duty; an = stance(t, a); toe = a > 0 ? -a * .92f : 0; }
        else { float t = (u - duty) / (1 - duty), a0, a1; V3 A = stance(1, a0), C = stance(0, a1); float dt = 1 - duty; V3 va{0, .30f * str, .10f}, vc{0, -.10f, -L * dt * .55f}; float t2 = t * t, t3 = t2 * t; V3 h = A * (2 * t3 - 3 * t2 + 1) + va * (t3 - 2 * t2 + t) + C * (-2 * t3 + 3 * t2) + vc * (t3 - t2); h.y += mixf(.030f, .012f, sl) * std::sin(PI * t) * str; a = mixf(a0, a1, smooth(0, .82f, t)) + mixf(14, 5, sl) * DEG * std::sin(PI * t) * (1 - t) ; an = h; toe = -a0 * .92f * smooth(.35f, 0, t); }
        an.x += q * hx; auto& l = p.leg[s]; l.on = l.useOrient = true; l.target = root.pt(an); l.orient = rotOnly(root) * Ry(yaw) * Rx(a); l.pole = root.pt(V3{q * (hx + .05f), .6f, an.z * .3f + 1.5f}); p.rot[lb(TOE_L, s)] = {toe, 0, 0}; }
    float c2 = std::cos(2 * w), sw = std::cos(w);                          // sw = +1: left leg forward
    float side = std::sin(w + .35f);                                     // weight over the left leg just after its strike
    { float want = -mixf(.014f, .052f, sl) - c2 * mixf(.012f, .010f, sl) * stride, R = (K.th + K.sh) * .982f; V3 h = K.J[THIGH_L]; for (int s = 0; s < 2; s++) { V3 a = root.ipt(p.leg[s].target); float dz = a.z - (s ? 1 : -1) * -sw * .012f; want = smin(want, a.y + std::sqrt(std::max(.01f, R * R - dz * dz)) - h.y, .012f); } p.hips.y = want; }
    p.hips.x = side * mixf(.020f, .032f, sl); p.rot[HIPS] = {mixf(3, 9, sl) * DEG, -sw * mixf(7, 4, sl) * DEG * stride, side * -mixf(3.6f, 3.0f, sl) * DEG};
    float cy = sw * mixf(13, 6, sl) * DEG * stride; p.rot[SPINE] = {mixf(1, 9, sl) * DEG, cy * .45f, side * mixf(2.6f, 1.2f, sl) * DEG}; p.rot[CHEST] = {(mixf(1, 12, sl) + c2 * mixf(.8f, 1.6f, sl)) * DEG, cy * .55f, side * mixf(1.8f, -1.2f, sl) * DEG};
    float chestYaw = -sw * mixf(7, 4, sl) * DEG * stride + cy; p.rot[NECK] = {mixf(5, 9, sl) * DEG, -chestYaw * .5f, -side * .4f * DEG}; p.rot[HEAD] = {(mixf(-8, -3, sl) - c2 * mixf(.8f, 2.5f, sl)) * DEG, -chestYaw * .45f, -side * mixf(.4f, 2.f, sl) * DEG};
    for (int s = 0; s < 2; s++) { float q = s ? -1 : 1, a = -q * std::cos(w - .18f), am = mixf(who == YASSINE ? 23 : 16, 7, sl) * stride * DEG, lag = -q * std::cos(w - .75f);    // a = +1: this arm forward (opposite leg)
        p.rot[ab(CLAV_L, s)] = {0, -q * (mixf(0, 10, sl)) * DEG + a * -q * -2 * DEG, -q * mixf(0, 5, sl) * DEG}; p.rot[ab(UPARM_L, s)] = {(-a * am) + mixf(3, -6, sl) * DEG - (who == MOTHER ? 2 * DEG : 0), q * mixf(8, 16, sl) * DEG, q * mixf(10, 9, sl) * DEG};
        p.rot[ab(FOREARM_L, s)] = {-(mixf(22, 12, sl) + mixf(13, 4, sl) * lag * stride) * DEG, -q * mixf(14, 4, sl) * DEG, 0}; p.rot[ab(HAND_L, s)] = {-(3 + 5 * lag) * DEG, -q * 6 * DEG, -q * 2 * DEG}; p.curl[s] = mixf(.33f, .22f, sl); }
    return p;
}
Pose sitFloor(Who who, M4 root, bool kneesUp) {                          // root: the point on the ground under the pelvis; the back is at local z = -.16 (put the wall there)
    const Skel& K = skel(who); Pose p; p.root = root; bool y = who == YASSINE; float seat = y ? .118f : .125f; p.hips = {0, seat - K.J[HIPS].y + .03f, 0};
    auto leg = [&](int s, V3 ank, V3 pole, M4 o) { auto& l = p.leg[s]; l.on = l.useOrient = true; l.target = root.pt(ank); l.pole = root.pt(pole); l.orient = rotOnly(root) * o; };
    auto arm = [&](int s, V3 wrist, V3 pole, M4 o) { auto& l = p.arm[s]; l.on = l.useOrient = true; l.target = root.pt(wrist); l.pole = root.pt(pole); l.orient = rotOnly(root) * o; };
    if (kneesUp) { p.hips.z = .02f; p.rot[HIPS] = {-20 * DEG, 0, 0}; p.rot[SPINE] = {17 * DEG, 0, 0}; p.rot[CHEST] = {13 * DEG, 2 * DEG, 0}; p.rot[NECK] = {14 * DEG, 0, 0}; p.rot[HEAD] = {6 * DEG, 3 * DEG, 2 * DEG};
        float fz = y ? .47f : .42f; leg(0, {.125f, K.ank, fz}, {.20f, 1.5f, .75f}, Ry(9 * DEG)); leg(1, {-.115f, K.ank, fz + .06f}, {-.17f, 1.5f, .8f}, Ry(-7 * DEG)); Full F = solveAll(who, p); float r = y ? .098f : .092f;
        for (int s = 0; s < 2; s++) { float q = s ? -1 : 1; V3 kn = root.ipt(F.b[lb(SHIN_L, s)].t), w = kn + V3{-q * .035f, r + (s ? .008f : 0) - .012f, s ? .115f : .145f}; arm(s, w, {q * .62f, .35f, .02f}, M4{} * Ry(-q * 28 * DEG) * Rx(-(s ? 34 : 42) * DEG) * Ry(-q * 62 * DEG)); p.curl[s] = s ? .36f : .30f; } }
    else { p.rot[HIPS] = {-7 * DEG, 0, 0}; p.rot[SPINE] = {9 * DEG, 0, 0}; p.rot[CHEST] = {7 * DEG, 0, 0}; p.rot[NECK] = {9 * DEG, 0, 0}; p.rot[HEAD] = {-3 * DEG, 0, 0}; float k = y ? 1 : .92f;
        leg(0, V3{-.105f, .072f, .285f} * k, {.62f, .42f, .52f}, Ry(-68 * DEG) * Rz(-62 * DEG) * Rx(24 * DEG)); leg(1, V3{.085f, .066f, .395f} * k, {-.62f, .42f, .52f}, Ry(68 * DEG) * Rz(62 * DEG) * Rx(24 * DEG));
        Full F = solveAll(who, p); for (int s = 0; s < 2; s++) { float q = s ? -1 : 1; V3 h = root.ipt(F.b[lb(THIGH_L, s)].t), kn = root.ipt(F.b[lb(SHIN_L, s)].t), at = mix(h, kn, .64f); arm(s, at + V3{-q * .018f, .112f, -.050f}, {q * .50f, -.10f, -.45f}, Ry(q * 10 * DEG) * Rx(-74 * DEG) * Ry(-q * 86 * DEG)); p.curl[s] = .24f; } }
    return p;
}
