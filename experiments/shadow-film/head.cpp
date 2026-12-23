// Heads of Yassine and his mother. Everything is sculpted (SDF), swept (hair) or drawn in shaders. Contract: character.h
#include "character.h"
namespace {
// ============================================================ parameters passed to the shaders (Mesh::prm)
enum { BX = 0, BY = 3, BZ = 6, BT = 9, OPEN = 12, GX, GY, BROW, SAD, SMILE, MOUTH, TEAR, WET, HOLLOW, BLUSH, PALE, WHO, JAS, NPRM };
inline V3 ax3(const float* q, int i) { return {q[i], q[i + 1], q[i + 2]}; }
inline V3 toW(const float* q, V3 v) { return ax3(q, BX) * v.x + ax3(q, BY) * v.y + ax3(q, BZ) * v.z; }
inline V3 toR(const float* q, V3 v) { return {dot(v, ax3(q, BX)), dot(v, ax3(q, BY)), dot(v, ax3(q, BZ))}; }
struct K { float x, y; };
template <int N> float spl(const K (&k)[N], float x) {                      // smooth interpolation through keys (finite-difference Hermite)
    if (x <= k[0].x) return k[0].y; if (x >= k[N - 1].x) return k[N - 1].y; int i = 0; while (x > k[i + 1].x) i++;
    auto sl = [&](int j) { return j <= 0 || j >= N - 1 ? 0.f : (k[j + 1].y - k[j - 1].y) / (k[j + 1].x - k[j - 1].x); };
    float h = k[i + 1].x - k[i].x, t = (x - k[i].x) / h, s0 = i == 0 ? (k[1].y - k[0].y) / h : sl(i), s1 = i + 1 == N - 1 ? (k[N - 1].y - k[N - 2].y) / h : sl(i + 1), t2 = t * t, t3 = t2 * t;
    return k[i].y * (2 * t3 - 3 * t2 + 1) + k[i + 1].y * (3 * t2 - 2 * t3) + h * (s0 * (t3 - 2 * t2 + t) + s1 * (t3 - t2));
}
inline float gauss(float x, float w) { x /= w; return std::exp(-x * x); }
// ============================================================ skull and face sculpt
// half width / midline front / widest z / roundness, by height
const K wY[] = {{-.050f, .020f}, {-.040f, .0300f}, {-.028f, .0405f}, {-.012f, .0515f}, {.006f, .0588f}, {.025f, .0634f}, {.045f, .0668f}, {.065f, .0690f}, {.09f, .0722f}, {.13f, .074f}};
const K wM[] = {{-.050f, .019f}, {-.040f, .0290f}, {-.028f, .0395f}, {-.012f, .0500f}, {.006f, .0575f}, {.025f, .0628f}, {.045f, .0660f}, {.065f, .0680f}, {.09f, .0710f}, {.13f, .073f}};
const K zF[] = {{-.046f, .0760f}, {-.037f, .0835f}, {-.028f, .0862f}, {-.017f, .0832f}, {-.003f, .0850f}, {.012f, .0862f}, {.035f, .0855f}, {.060f, .0838f}, {.078f, .0855f}, {.095f, .0885f}, {.12f, .0875f}, {.15f, .078f}};
const K zC[] = {{-.050f, .040f}, {-.02f, .022f}, {.01f, .004f}, {.04f, -.004f}, {.09f, -.008f}};
const K zB[] = {{-.03f, .0f}, {0.f, -.03f}, {.04f, -.065f}, {.08f, -.09f}, {.13f, -.10f}};
float cranium(V3 p) { return sdEll(p - V3{0, .1035f, -.0125f}, {.0755f, .0965f, .0985f}); }
V3 earFrame(V3 m) { V3 q = (m - V3{.0705f, .046f, -.014f}) * 1.13f; q = Ry(-.30f).idir(q); q = Rx(-.16f).idir(q); q = Rz(-.10f).idir(q); return {q.x, q.y, q.z / (1 + .22f * clampf(q.y / .03f, -1, 1))}; }
float earBowl(V3 e) { return sdEll(e - V3{.0115f, .004f, -.0045f}, {.0062f, .0215f, .0112f}); }
float headSdf(V3 p, int who, bool extras = true) {
    float ax = std::fabs(p.x), y = p.y, W = who ? spl(wM, y) : spl(wY, y), zf = spl(zF, y), zc = spl(zC, y), zb = spl(zB, y), n = 2.15f;
    float ez = p.z > zc ? zf - zc : zc - zb, a = ax / W, b = std::fabs(p.z - zc) / ez, g = std::pow(std::pow(a, n) + std::pow(b, n) + 1e-6f, 1 / n), gx = std::pow(a / g, n - 1) / W, gz = std::pow(b / g, n - 1) / ez;
    float d = (g - 1) / std::sqrt(gx * gx + gz * gz + 1);
    d = (g - 1) / std::max(8.f, std::sqrt(gx * gx + gz * gz));
    d = smax(d, y - .135f, .03f);
    d = smin(d, cranium(p), .03f);
    { V3 q = p - V3{0, -.0415f, .070f}; float under = q.y * -.858f + q.z * -.513f; d = smax(d, under, who ? .022f : .017f); }   // underside of the jaw
    V3 m{ax, p.y, p.z};
    d = smin(d, sdEll(m - V3{.037f, .027f, .0505f}, {.0225f, .0215f, .0215f}), .022f);                                             // cheek
    d = smax(d, -sdEll(m - V3{.0345f, .062f, .0985f}, {.028f, .0175f, .0245f}), .016f);                                             // eye plane
    if (extras) {
        float ns = sdCap(p, {0, .068f, .0775f}, {0, .0310f, .0970f}, .0042f, .0046f);                                               // nose
        ns = smin(ns, sdEll(p - V3{0, .0283f, .0980f}, {.0062f, .0056f, .0070f}), .006f);
        ns = smin(ns, sdEll(m - V3{.0068f, .0252f, .0900f}, {.0042f, .0042f, .0060f}), .005f);
        d = smin(d, ns, .012f);
        d = smin(d, sdEll(p - V3{0, .0004f, .0812f}, {.0165f, .0045f, .0082f}), .007f);                                             // lips
        d = smin(d, sdEll(p - V3{0, -.0094f, .0800f}, {.0130f, .0042f, .0082f}), .007f);
        // ear
        V3 e = earFrame(m); float ear = sdEll(e - V3{.004f, 0, -.006f}, {.0062f, .0300f, .0180f});
        ear = smax(ear, -earBowl(e), .003f); ear = smin(ear, sdCap(e, {.0065f, .011f, -.010f}, {.0060f, -.010f, -.009f}, .0016f, .0022f), .004f);
        d = smin(d, ear / 1.13f, .007f);
    }
    float r = who ? .0420f : .0475f, nk = sdCap(p, {0, .02f, -.024f}, {0, -.125f, -.034f}, r, r * 1.04f);
    if (!who) nk = smin(nk, sdEll(p - V3{0, -.072f, .010f}, {.009f, .012f, .010f}), .012f);
    d = smin(d, nk, .014f); return smax(d, -.118f - p.y, .004f);
}
V3 grad(const std::function<float(V3)>& f, V3 p) { float e = .0008f; return norm({f(p + V3{e, 0, 0}) - f(p - V3{e, 0, 0}), f(p + V3{0, e, 0}) - f(p - V3{0, e, 0}), f(p + V3{0, 0, e}) - f(p - V3{0, 0, e})}); }
// ============================================================ eye layout: a drawing plane turned outwards, one per eye (mirrored)
struct EyeG { V3 C; float ang, hw, hh, rx, ry; };
const EyeG eyeG[2] = {{{.0325f, .0575f, .0755f}, .36f, .0188f, .0120f, .0108f, .0124f}, {{.0320f, .0570f, .0752f}, .36f, .0172f, .0114f, .0100f, .0114f}};
const K topY[] = {{-1, -.36f}, {-.86f, .12f}, {-.55f, .66f}, {-.12f, .96f}, {.30f, .98f}, {.68f, .72f}, {1, .16f}};
const K topM[] = {{-1, -.28f}, {-.86f, .16f}, {-.55f, .64f}, {-.12f, .90f}, {.30f, .86f}, {.68f, .48f}, {1, -.16f}};
const K botA[] = {{-1, -.36f}, {-.80f, -.60f}, {-.35f, -.84f}, {.15f, -.93f}, {.60f, -.74f}, {1, .10f}};
const K shut[] = {{-1, -.34f}, {-.6f, -.60f}, {0, -.80f}, {.55f, -.66f}, {1, -.16f}};
inline float lidTop(int who, float u, float open) { float c = spl(shut, u), t = who ? spl(topM, u) : spl(topY, u); return c + (t - c) * open; }
inline float lidBot(float u, float open, float smile) { float c = spl(shut, u), b = spl(botA, u) + std::max(0.f, smile) * .42f * (1 - u * u); return mixf(c, std::min(b, 1.f), smooth(0, .45f, open)); }
inline float lashY(int who, float u, float open) { if (u <= 1) return lidTop(who, u, open); return lidTop(who, 1, open) - (u - 1) * (who ? .55f : .30f); }
const K lashT[] = {{-1.04f, .0003f}, {-.8f, .0013f}, {-.3f, .0024f}, {.3f, .0031f}, {.8f, .0038f}, {1.02f, .0028f}, {1.27f, 0}};
inline float lashTh(int who, float u) { return u < -1.04f || u > 1.27f ? 0 : spl(lashT, u) * (who ? .82f : 1.f); }
inline V3 eyeT(int who) { return {std::cos(eyeG[who].ang), 0, -std::sin(eyeG[who].ang)}; }
inline V3 eyeN(int who) { return {std::sin(eyeG[who].ang), 0, std::cos(eyeG[who].ang)}; }
// brow mask in eye-plane metres (X outwards, Y up from the eye centre)
inline float browMask(int who, const float* q, float X, float Y) {
    float s = (X + .0205f) / (who ? .0410f : .0440f); if (s < -.05f || s > 1) return 0; float sad = q[SAD], b = q[BROW];
    float yc = (who ? .0205f : .0203f) + b * .0048f + .0040f * std::sin(PI * std::pow(clampf(s), .85f)) - .0022f * s + sad * (.0058f * (1 - s) * (1 - s) - .0030f * s) + (b < 0 ? b * .0022f * (1 - s) : 0);
    float th = (who ? .0019f : .0035f) * (smooth(-.05f, .22f, s) * .55f + .45f) * (1 - std::pow(clampf(s), 2.6f)); float hair = (vnoise({X * 2600 + Y * 2200, 3.3f, 0}) - .5f) * .0007f * (1.1f - s) + .0006f * smooth(.12f, -.05f, s);
    float dd = std::fabs(Y - yc) - th + hair; return 1 - smooth(-.0003f, .0004f, dd);
}
// front height map of the face, to look "through" the fringe
struct HMap { static constexpr int NX = 81, NY = 121; float z[2][NY][NX]; HMap() { for (int w = 0; w < 2; w++) 
        #pragma omp parallel for
        for (int j = 0; j < NY; j++) for (int i = 0; i < NX; i++) { V3 p{(i - 40) * .002f, -.06f + j * .002f, .13f}; for (int k = 0; k < 60; k++) { float d = headSdf(p, w); p.z -= d * .8f; if (d < 2e-4f || p.z < -.02f) break; } z[w][j][i] = p.z; } }
    float at(int w, float x, float y) const { float a = clampf(x / .002f + 40, 0, NX - 1.01f), b = clampf((y + .06f) / .002f, 0, NY - 1.01f); int i = int(a), j = int(b); a -= i; b -= j; return mixf(mixf(z[w][j][i], z[w][j][i + 1], a), mixf(z[w][j + 1][i], z[w][j + 1][i + 1], a), b); } };
const HMap& hmap() { static HMap h; return h; }
// hairline height by azimuth (0 = front, pi = back)
const K hlY[] = {{0, .1390f}, {.45f, .1390f}, {.80f, .1270f}, {1.02f, .1040f}, {1.13f, .0660f}, {1.25f, .0440f}, {1.38f, .0520f}, {1.60f, .0720f}, {1.85f, .0600f}, {2.1f, .0300f}, {2.4f, .0050f}, {3.15f, -.012f}};
const K hlM[] = {{0, .1385f}, {.45f, .1390f}, {.80f, .1240f}, {1.00f, .1000f}, {1.12f, .0640f}, {1.26f, .0420f}, {1.42f, .0560f}, {1.72f, .0800f}, {2.0f, .0450f}, {2.3f, .0050f}, {3.15f, -.012f}};
inline float azim(V3 o) { return std::atan2(std::fabs(o.x), o.z + .012f); }
// ============================================================ shaders
inline void finish(Surf& s, const float* q) { float p = q[PALE]; if (p > 0) { float l = lum(s.alb); s.alb = mix(s.alb, V3{l * .80f, l * .80f, l * .86f}, p * .75f) * (1 - .30f * p); s.emi = s.emi * (1 - .6f * p); } }
void skinSh(Surf& s) {
    const float* q = s.prm; int who = int(q[WHO]); V3 o = s.o, on = s.on; float ax = std::fabs(o.x), sx = o.x < 0 ? -1.f : 1.f; V3 dr = toR(q, s.d); float hol = q[HOLLOW];
    // one clean terminator: blend the shading normal towards an ellipsoid over the face
    float face = smooth(-.005f, .045f, o.z) * smooth(-.052f, -.030f, o.y) * (1 - smooth(.066f, .072f, ax)); V3 e = norm({o.x / .0066f, (o.y - .058f) / .0170f, (o.z + .012f) / .0105f});
    float nose = gauss(ax, .0100f) * gauss(o.y - .0305f, .016f); V3 nn = norm(mix(on, e, face * (.90f - .55f * nose))); s.n = toW(q, nn); if (dot(s.n, s.gn) < -.2f) s.n = s.gn;
    s.toon = true; s.edge = .045f; s.sbias = mixf(.004f, mixf(.045f, .0010f, smooth(.066f, .092f, o.y)), face); s.rim = .9f; s.rough = .5f;
    V3 c = (who ? pal::skinM : pal::skinY) * mix(V3{1, 1, 1}, V3{1.f, .955f, 1.10f}, smooth(-.10f, -.05f, o.y)), lineC = hex(0x7a3428); s.shade = mix(V3{.74f, .47f, .60f}, V3{.66f, .50f, .68f}, hol);
    auto over = [&](V3 k, float a) { c = mix(c, k, clampf(a)); }; auto mul = [&](V3 k, float a) { c = c * mix(V3{1, 1, 1}, k, clampf(a)); };
    if (hol > 0) { float l = lum(c); c = mix(c, V3{l * 1.10f, l * .99f, l * .90f}, .45f * hol) * (1 - .06f * hol); }
    bool front = o.z > .030f; V3 emi;
    // ears: warm inside, drawn helix
    mul({1.f, .80f, .76f}, .60f * s.c.x); { V3 ef = earFrame({ax, o.y, o.z}); float in = s.c.x * (1 - s.c.y); mul({.72f, .47f, .50f}, in * (.55f + .45f * smooth(-.004f, .014f, ef.y))); mul({.62f, .36f, .38f}, .7f * s.c.x * smooth(.0011f, .0004f, std::fabs(std::hypot((ef.z + .0075f) / .5f, ef.y - .001f) - .0125f)) * smooth(-.012f, -.004f, ef.z) * in); }
    if (front) {
        // flush over cheeks, nose, chin
        float bl = q[BLUSH] * (1 - .8f * hol); mul({1.f, .60f, .54f}, bl * .80f * smooth(.030f, .052f, o.z) * gauss(ax - .042f, .0205f) * gauss(o.y - .0270f, .0125f)); mul({1.f, .70f, .62f}, (.25f + .5f * bl) * gauss(ax, .010f) * gauss(o.y - .032f, .009f)); mul({1.f, .84f, .78f}, .35f * gauss(ax, .02f) * gauss(o.y + .034f, .010f));
        if (!who) { float st = smooth(.018f, -.006f, o.y - .010f * smooth(.03f, .06f, ax)) * (1 - gauss(ax, .012f) * smooth(-.012f, -.002f, o.y) * smooth(.012f, .004f, o.y)) * (.75f + .5f * vnoise(o * 1400)); mul({.86f, .87f, .92f}, st * smooth(.030f, .055f, o.z) * (.42f + .35f * hol)); }
        if (hol > 0) mul({.66f, .54f, .64f}, hol * .70f * gauss(o.y - (.004f + (ax - .046f) * .8f), .0125f) * smooth(.032f, .052f, ax));            // sunken cheek
        // nose: small shadow under the tip, soft nostrils
        { float t = (o.y - .0212f) / .0040f; mul({.76f, .48f, .50f}, .75f * smooth(1.f, .55f, std::fabs(t)) * smooth(.0072f, .0046f, ax + .0022f * (1 - t)) * smooth(.083f, .087f, o.z)); }
        mul({.45f, .25f, .25f}, .55f * smooth(.0017f, .0011f, std::hypot((ax - .0042f) * .75f, (o.y - .0211f) * 1.5f)));
    }
    // ---------------------------------------------------------------- eyes
    const EyeG& g = eyeG[who]; float ca = std::cos(g.ang), sa = std::sin(g.ang), X = (ax - g.C.x) * ca - (o.z - g.C.z) * sa, Y = o.y - g.C.y, u = X / g.hw, v = Y / g.hh, op = clampf(q[OPEN], 0, 1.25f);
    if (front && std::fabs(u) < 2 && v > -3.2f && v < 3) {
        float uc = clampf(u, -1, 1), tp = lidTop(who, uc, op), bt = lidBot(uc, op, q[SMILE]); if (bt > tp) bt = tp;
        // skin around the eye
        mul({.93f, .76f, .72f}, .55f * smooth(1.1f, .6f, std::fabs(u)) * smooth(tp + .85f, tp + .1f, v) * (v > tp ? 1 : 0));                                         // upper lid tint
        mul({.90f, .74f, .72f}, .45f * gauss(u + 1.15f, .38f) * gauss(v - .35f, 1.0f));                                                                            // inner corner of the socket
        float under = (bt - v) * g.hh; if (under > 0) { float w = smooth(1.15f, .2f, std::fabs(u + .05f)); mul(mix(V3{.70f, .54f, .62f}, V3{.56f, .42f, .56f}, hol), w * (.10f + .90f * hol) * smooth(.0f, .0012f, under) * smooth(.0085f + .0040f * hol, .0030f, under)); // tired skin
            float fold = std::fabs(under - .0062f - .0012f * u * u); mul({.70f, .42f, .40f}, (.22f + (who ? .22f : 0) + .4f * hol) * smooth(.0006f, .0001f, fold) * smooth(.75f, .1f, std::fabs(u + .10f))); }
        if (q[WET] > 0) mul({1.f, .66f, .62f}, .6f * q[WET] * smooth(.007f, 0.f, std::max(0.f, under)) * smooth(1.2f, .7f, std::fabs(u)) * (v < tp + .5f ? 1 : 0));
        bool in = std::fabs(u) < 1 && v < tp && v > bt;
        if (in) {
            c = mix(hex(0xfaf5f0), hex(0xe2c3bd), smooth(.55f, 1.02f, std::fabs(u)) * .75f); if (q[WET] > .2f || hol > 0) c = mix(c, hex(0xf0bfb4), (.35f * q[WET] + .25f * hol) * smooth(.3f, .95f, std::fabs(u)));
            float dx = dr.x * sx * ca - dr.z * sa, dn = std::max(.45f, -(dr.x * sx * sa + dr.z * ca)), px = clampf(dx / dn, -1.2f, 1.2f) * .0024f, py = clampf(dr.y / dn, -1.2f, 1.2f) * .0016f, X2 = X + px, Y2 = Y + py; s.f0 = 0;
            float cx = q[GX] * sx * .0050f - .0006f, cy = .0009f + q[GY] * .0038f, a = (X2 - cx) / g.rx, b = (Y2 - cy) / g.ry, r = std::sqrt(a * a + b * b), h = .5f - .5f * b;
            if (r < 1.03f) {
                V3 dk = who ? hex(0x331a14) : hex(0x1e0d0d), md = who ? hex(0x6e401f) : hex(0x461f15), lt = who ? hex(0xc8924a) : hex(0xc26c2a); float th = std::atan2(a, b);
                V3 ir = mix(dk, md, smooth(.22f, .60f, h)); ir = mix(ir, lt, smooth(.52f, .96f, h) * smooth(.30f, .72f, r) * .95f);                                 // light pooling at the bottom
                float fib = vnoise({std::cos(th) * 9, std::sin(th) * 9, r * 1.3f + who * 7}); ir = ir * (.72f + .56f * fib); ir = mix(ir, lt, .35f * smooth(.62f, .8f, fib) * smooth(.4f, .8f, h) * smooth(.95f, .7f, r));
                ir = mix(ir, dk * .55f, smooth(.80f, .93f, r) * .92f);                                                                                               // limbal ring
                float pr = std::hypot((X2 - cx) / (g.rx * .40f), (Y2 - cy) / (g.ry * .42f)); ir = mix(ir, dk * .6f, smooth(1.35f, 1.0f, pr) * .6f); ir = mix(ir, hex(0x0b0508), smooth(1.05f, .95f, pr));
                float cres = smooth(.50f, .72f, r) * smooth(.90f, .80f, r) * smooth(.45f, .95f, std::cos(th - PI)) ; ir = mix(ir, lt * 1.15f, cres * .55f * (1 - .8f * hol));
                if (hol > 0) { float l = lum(ir); ir = mix(ir, V3{l * 1.15f, l, l * .92f} + V3{.02f, .02f, .02f}, .62f * hol); }
                emi += ir * (.10f * (1 - hol)); c = mix(c, ir, smooth(1.02f, .97f, r)); }
            float ds = (tp - v) * g.hh; mul({.50f, .44f, .60f}, .92f * smooth(.0040f + .0010f * (1 - u * u), .0024f, ds));                                              // shadow of the lid
            if (q[WET] > 0) { float wl = (v - bt) * g.hh, ww = .0008f + .0011f * q[WET]; float k = q[WET] * smooth(ww, ww * .6f, wl) * smooth(.95f, .6f, std::fabs(u)); over({1, 1, 1}, k * .8f); emi += V3{.25f, .27f, .30f} * k; }
            float Xs = X2 * sx, cxs = cx * sx, live = 1 - .62f * hol; // catchlights keep the same side in both eyes
            float k1 = smooth(1.08f, .92f, std::hypot((Xs - cxs + .0036f + .15f * (Y2 - cy - .0048f)) / (.0030f * live), (Y2 - cy - .0046f) / (.0038f * live))), k2 = smooth(1.1f, .85f, std::hypot((Xs - cxs - .0042f) / .0015f, (Y2 - cy + .0058f) / .0017f)) * .85f * live;
            if (q[WET] > .1f) k2 = std::max(k2, q[WET] * .9f * smooth(1.1f, .85f, std::hypot((Xs - cxs + .0022f) / .0021f, (Y2 - cy + .0072f) / .0010f)));
            float k = std::max(k1, k2); c = mix(c, {1, 1, 1}, k); emi = emi * (1 - k) + V3{.42f, .42f, .44f} * (k * live);
        }
        // upper lash line, thick and tapered, warm at its edge
        if (u > -1.06f && u < 1.28f) { float ly = lashY(who, u, op), sl = (lashY(who, u + .02f, op) - lashY(who, u - .02f, op)) / .04f * g.hh / g.hw, st = std::min(1.9f, std::sqrt(1 + sl * sl)), th = lashTh(who, u) * st, dy = (v - ly) * g.hh;
            float fl = u > .15f ? .0014f * std::pow(std::fabs(std::sin(u * 10.5f + .4f)), 6.f) * smooth(.15f, .7f, u) * smooth(1.27f, 1.1f, u) : 0; float a = smooth(-.0006f, -.0002f, dy) * smooth(th + fl + .0003f, th + fl - .0002f, dy); if (th < .0002f) a = 0;
            over(hex(0x8a4030), .75f * smooth(-.0004f, .0000f, dy) * smooth(th + .0011f, th + .0002f, dy) * smooth(1.27f, 1.1f, u)); over(mix(hex(0x160c10), hex(0x3a1c1a), smooth(.2f, -1.f, u)), a); if (a > .3f) emi = emi * (1 - a); }
        // crease
        { float oc = mixf(.80f, op, .45f), cy = lashY(who, u, oc) * g.hh + .0058f + .0008f * u, dy = std::fabs(Y - cy), w = .00062f * smooth(-.85f, -.2f, u) * smooth(1.12f, .7f, u); over(lineC, .75f * smooth(w + .0003f, w * .6f, dy) * (w > .00005f ? 1 : 0)); }
        // lower lash line
        if (u > -.8f && u < 1.06f && op > .12f) { float dy = std::fabs((v - lidBot(clampf(u, -1, 1), op, q[SMILE])) * g.hh + .0002f), w = .00035f + .00065f * smooth(.1f, .85f, u); over(mix(hex(0x9a5344), hex(0x2a1517), smooth(-.1f, .6f, u)), (.55f + .4f * smooth(0.f, .6f, u)) * smooth(w + .0003f, w * .5f, dy) * smooth(-.8f, -.3f, u) * smooth(.12f, .4f, op)); }
        over(who ? hex(0x4a2e28) : hex(0x241517), .93f * browMask(who, q, X, Y));
        if (who) { // crow's feet
            for (int i = 0; i < 3; i++) { float t = (X - .0208f) / .010f; if (t < 0 || t > 1) break; float yy = -.0006f + (i - 1) * (.0030f + .0030f * t) - .0012f * t * t, w = .00042f * std::sin(PI * std::min(1.f, t * .9f + .12f)); over(lineC, (.38f + .35f * std::max(0.f, q[SMILE])) * smooth(w + .0002f, w * .4f, std::fabs(Y - yy)) * smooth(1.f, .6f, t)); } }
    }
    // ---------------------------------------------------------------- mouth
    if (front && ax < .030f && o.y < .013f && o.y > -.033f) {
        float sm = q[SMILE], mo = q[MOUTH], w = .0150f + .0036f * std::max(0.f, sm) - .0016f * mo - .0028f * mo * q[SAD] - .001f * std::max(0.f, -sm), t = o.x / w, at = std::fabs(t), y0 = -.0040f;
        auto crv = [&](float k) { return y0 + sm * (sm > 0 ? .0042f : .0030f) * (k * k - .35f) - .0005f * std::cos(k * 5.0f) * (1 - k * k); };
        float yc = crv(std::min(at, 1.05f)), prof = at < 1 ? std::pow(1 - at * at, .55f) : 0, yu = yc + mo * .0036f * prof, yl = yc - mo * .0125f * prof * (1 + .15f * std::max(0.f, sm));
        V3 lip = who ? hex(0xc4685c) : hex(0xc77a66); if (hol > 0) lip = mix(lip, hex(0xc09a90), .7f * hol); float lipA = who ? .50f : .34f;
        over(lip, lipA * smooth(1.02f, .7f, at) * smooth(.0052f * (1 - .55f * at * at) - .0010f * gauss(o.x, .0022f), .0032f * (1 - .5f * at * at) , o.y - yu) * (o.y > yu ? 1 : 0)); over(lip * V3{1.05f, 1.02f, 1.f}, lipA * smooth(.98f, .55f, at) * smooth(.0068f * (1 - .4f * at * at), .0045f * (1 - .4f * at * at), yl - o.y) * (o.y < yl ? 1 : 0));
        if (o.y < yl) { over({1.f, .86f, .78f}, .45f * (1 - hol) * smooth(1.f, .4f, std::hypot((o.x + .002f) / .0045f, (o.y - yl + .0033f) / .0010f))); }
        if (hol > .2f && at < .8f) for (int i = -1; i <= 1; i += 2) over(lineC, .40f * hol * smooth(.0004f, .0001f, std::fabs(o.x - i * .0034f - .0011f)) * smooth(.0026f, .001f, std::fabs(o.y - yl + .0028f)));
        mul({.72f, .46f, .44f}, .55f * smooth(.0011f, .0003f, std::fabs(o.y - yl + .0098f - .0016f * at * at)) * smooth(.62f, .1f, at));                                  // shade line below the lip
        if (mo > .02f && at < 1 && o.y < yu && o.y > yl) { float h = (yu - o.y) / std::max(1e-4f, yu - yl); V3 in = mix(hex(0x4a1218), hex(0x7c2426), smooth(.2f, .9f, h)); float tongue = smooth(1.f, .8f, std::hypot(t / .62f, (h - 1.05f) / .42f)); in = mix(in, hex(0xc25a58), tongue);
            float teeth = smooth(.0029f, .0025f, yu - o.y) * smooth(.74f, .62f, at) * smooth(.12f, .3f, mo); in = mix(in, hex(0xf3e9e2), teeth); in = in * mixf(.62f, 1.f, smooth(.0f, .0016f, yu - o.y)); c = in; }
        float lw = (.00055f + .00035f * smooth(.55f, .95f, at) + .0002f * gauss(t, .18f)) * smooth(1.06f, .90f, at), dl = std::fabs(o.y - yu); over(hex(0x5e211f), .95f * smooth(lw + .0003f, lw * .6f, dl) * (at < 1.06f ? 1 : 0));
        if (mo > .02f) over(hex(0x6e2a26), .85f * smooth(.0008f, .0002f, std::fabs(o.y - yl)) * (at < 1 ? 1 : 0));
        float ck = std::hypot((ax - w * 1.03f) / .0016f, (o.y - crv(1.f)) / .0026f); mul({.74f, .50f, .47f}, (.35f + .45f * std::fabs(sm)) * smooth(1.1f, .2f, ck));     // corner
    }
    if (front && who) { // one smile line each side
        float t = (.0195f - o.y) / .0270f; if (t > 0 && t < 1) { float xx = .0150f + .0125f * std::pow(t, .75f) + .0015f * q[SMILE], w = .00050f * std::sin(PI * t); over(lineC, (.42f + .30f * std::max(0.f, q[SMILE])) * smooth(w + .0003f, w * .4f, std::fabs(ax - xx))); mul({.90f, .74f, .70f}, .35f * smooth(.0035f, 0.f, ax - xx) * (ax > xx ? 1 : 0) * std::sin(PI * t)); } }
    // ---------------------------------------------------------------- tears
    if (front && q[TEAR] > 0) {
        float y0 = g.C.y - g.hh * .80f, L = .078f * q[TEAR], t = (y0 - o.y) / L, y = y0 - o.y; if (t > -.05f && t < 1.08f && y < .080f) { float xc = .0350f + .0080f * smooth(0, .035f, y) - .0040f * smooth(.035f, .075f, y) + .0009f * std::sin(y * 190 + sx) + (sx > 0 ? 0 : .0015f), w = (.0011f + .0006f * std::sin(y * 210 + sx * 2)) * mixf(1.f, .75f, t) + .0014f * gauss(y - L + .002f, .0032f), k = (ax - xc) / w * sx;
            if (t > 1) w *= smooth(1.08f, 1.f, t); float in = smooth(1.05f, .85f, std::fabs(k)) * smooth(1.08f, 1.0f, t); if (in > 0) { V3 base = c; c = mix(c, base * V3{1.18f, 1.22f, 1.30f} + V3{.10f, .12f, .15f}, in * .75f); c = mix(c, base * V3{.62f, .55f, .62f}, in * smooth(.35f, .85f, k) * .7f); float hl = in * smooth(.30f, .1f, std::fabs(k + .42f)) * (.12f + .80f * smooth(.42f, .62f, vnoise({y * 150, sx, 0}))); hl = std::max(hl, in * smooth(1.f, .6f, std::hypot((k + .25f) * 1.5f, (y - L + .0035f) / .0030f))); c = mix(c, {1, 1, 1}, hl); emi += V3{.30f, .33f, .38f} * hl; } } }
    // nose-tip glint
    if (front) { float k = (1 - hol) * smooth(1.f, .5f, std::hypot((o.x + .0012f) / .0016f, (o.y - .0308f) / .0022f)) * (o.z > .098f ? 1 : 0); over({1.f, .93f, .86f}, .65f * k); }
    // clipped sides (Yassine) / hair roots under the scarf (mother)
    { float az = azim(o), hl = who ? spl(hlM, az) : spl(hlY, az), up = o.y - hl; if (up > -.01f && s.c.x < .9f) { float edge = az < 1.05f ? smooth(-.001f, .002f, up + .002f * (vnoise(o * 420) - .5f)) : smooth(-.004f, mixf(.026f, .050f, smooth(1.8f, 2.3f, az)), up + .006f * (vnoise(o * 300) - .5f)); float grain = .85f + .3f * vnoise({o.x * 900, o.y * 350, o.z * 900}); V3 hc = (who ? hex(0x4a332c) : hex(0x33242a)) * grain; if (who) edge = smooth(-.001f, .003f, up); edge *= 1 - s.c.x; over(hc, edge); if (edge > .02f) { s.n = toW(q, norm(mix(nn, norm({o.x / .0070f, (o.y - .09f) / .0100f, (o.z + .012f) / .0100f}), .6f * edge))); s.shade = mix(s.shade, V3{.50f, .42f, .62f}, edge); } } }
    s.alb = c; s.emi = emi; finish(s, q);
}
void capSh(Surf& s) { // the clipped / root layer under the locks: same tone as the painted fade so no edge shows
    const float* q = s.prm; V3 o = s.o, hn = norm({o.x / .0070f, (o.y - .09f) / .0100f, (o.z + .012f) / .0100f}); s.n = toW(q, norm(mix(s.on, hn, .6f))); s.toon = true; s.edge = .05f; s.sbias = .010f; s.rim = 1.2f; s.shade = {.50f, .42f, .62f};
    s.alb = hex(0x33242a) * (.80f + .3f * vnoise({o.x * 900, o.y * 350, o.z * 900})); finish(s, q); }
void lashSh(Surf& s) { s.toon = true; s.alb = hex(0x1a0f12); s.shade = {.7f, .6f, .7f}; s.sbias = .02f; finish(s, s.prm); }
// Hair clumps: C = rest tangent *.5+.5, u = clump id + across, v = root..tip
void hairSh(Surf& s) {
    const float* q = s.prm; int who = int(q[WHO]); V3 o = s.o, T = norm(s.c * 2 - V3{1, 1, 1}), dr = toR(q, s.d); float id = std::floor(s.u), a = s.u - id, rnd = hashf(uint32_t(id) * 7 + 13), rnd2 = hashf(uint32_t(id) * 11 + 5); 
    V3 hn = norm({o.x / .0070f, (o.y - .09f) / .0100f, (o.z + .012f) / .0100f}); s.n = toW(q, norm(mix(s.on, hn, .52f))); if (dot(s.n, s.gn) < -.3f) s.n = s.gn;
    s.toon = true; s.edge = .05f; s.sbias = .010f; s.rim = 1.5f; s.shade = {.50f, .42f, .62f};
    V3 base = who ? hex(0x54393a) : hex(0x3b2a2e), hi = who ? hex(0xa87c6c) : hex(0x94706a); 
    float strand = vnoise({a * 26 + rnd * 50, s.v * 2.2f, rnd * 9}); V3 c = base * (.82f + .30f * rnd) * (.80f + .36f * strand); if (who) { float gr = smooth(.70f, .78f, vnoise({a * 9 + rnd * 31, s.v * 1.1f, 4.f})) * smooth(.30f, .75f, rnd2 + .35f * smooth(.02f, .06f, std::fabs(o.x))); c = mix(c, hex(0xb3a7a4) * (.8f + .35f * strand), gr * .85f); }
    c = c * mixf(.62f, 1.f, smooth(0.f, .35f, s.v));                    // darker roots
    V3 L = norm({-.25f, .80f, .55f}), H = norm(L - dr); float th = dot(T, H) + (strand - .5f) * .20f + (rnd - .5f) * .22f, sp = std::sqrt(std::max(0.f, 1 - th * th)), up = dot(norm(mix(s.on, hn, .4f)), H);
    float band = smooth(.972f, .988f, sp) * smooth(.55f, .75f, up) * smooth(.06f, .2f, s.v) * smooth(.98f, .8f, s.v); if (!who && id >= 500) band = 0, c = c * .72f; c = mix(c, hi, band * .80f);
    s.alb = c;
    // brows read faintly through the fringe, as in hand-drawn animation
    if (dr.z < -.25f && o.z > .05f) { V3 p = o; for (int i = 0; i < 4; i++) { float t = (hmap().at(who, p.x, p.y) - p.z) / dr.z; p += dr * t; } const EyeG& g = eyeG[who]; float sx = p.x < 0 ? -1.f : 1.f, X = (p.x * sx - g.C.x) * std::cos(g.ang) - (p.z - g.C.z) * std::sin(g.ang), m = p.z > .03f ? browMask(who, q, X, p.y - g.C.y) : 0; if (m > 0) s.alb = mix(s.alb, hex(0x120a0c), .62f * m); }
    finish(s, q);
}
void scarfSh(Surf& s) {
    const float* q = s.prm; s.toon = true; s.edge = .07f; s.sbias = .006f; s.rim = 1.0f; s.shade = {.62f, .40f, .55f}; V3 c = pal::scarf * V3{.84f, 1.04f, 1.45f}; float w = vnoise(s.o * 900); c = c * (.95f + .1f * w);
    float e = s.c.x; V3 cr = hex(0xf0dcb8); auto band = [&](float a, float b) { return smooth(a - .0004f, a + .0004f, e) * smooth(b + .0004f, b - .0004f, e); };                                         // woven border: e = metres from the edge
    c = mix(c, cr, .85f * (band(.0050f, .0066f) + band(.0104f, .0112f))); float dia = std::fabs(std::fmod(std::fabs(s.c.y * 140), 1.f) - .5f) * 2; c = mix(c, cr, .8f * (std::fabs(e - .0085f) < .0014f * dia ? 1.f : 0.f));
    c = c * mix(V3{.62f, .46f, .52f}, V3{1, 1, 1}, clampf(s.c.z)); s.alb = c; finish(s, q);
}
void goldSh(Surf& s) { s.toon = true; s.alb = pal::gold; s.shade = {.55f, .35f, .30f}; s.f0 = .35f; s.rough = .25f; s.rim = 2; s.sbias = .004f; finish(s, s.prm); }
void jasSh(Surf& s) { // C.x: 0 petal, 1 stem, 2 thread, .5 calyx; v along the bud
    const float* q = s.prm; float j = clampf(q[JAS]); s.toon = true; s.edge = .12f; s.sbias = .004f; s.rim = .6f; s.shade = {.66f, .68f, .86f};
    V3 pet = mix(mix(hex(0xe9e6c0), hex(0xfffdf6), smooth(0.f, .4f, s.v)), hex(0xf3d9dc), .25f * smooth(.75f, 1.f, s.v)), dead = mix(hex(0x6e4a26), hex(0x9a7038), vnoise(s.o * 500)); V3 c = s.c.x > 1.5f ? hex(0xf4efe4) : s.c.x > .7f ? hex(0x5f8a3a) : s.c.x > .3f ? hex(0x9ab65a) : pet;
    float w = smooth(0.f, 1.f, j * 1.35f - .35f * s.c.y); c = mix(c, s.c.x > .7f ? hex(0x5e4a2a) : dead, w * .92f); s.alb = c; if (s.c.x < .2f) s.emi = c * (.06f * (1 - j)); finish(s, q);
}
// ============================================================ static geometry
struct Part { Mesh m; std::vector<float> sway; std::vector<float> ink; };
float capSdf(V3 p) { float az = azim(p), hl = std::max(spl(hlY, az), .121f - .010f * smooth(2.2f, 3.f, az)), up = p.y - hl - .003f; return smax(std::min(cranium(p), headSdf(p, 0, false)) - (.0018f + .0060f * smooth(0.f, .025f, up) + .0085f * smooth(.02f, .07f, up)), -up, .004f); }
// one lock: lens-shaped sweep oriented by per-point normals
void lock(Part& h, const std::vector<V3>& c, const std::function<V3(V3)>& nor, float W, float thick, int id, float swayAmt, int steps = 15, float tipPow = 2.0f) {
    int n = int(c.size()); auto at = [&](float t) { float f = clampf(t) * (n - 1); int i = std::min(int(f), n - 2); f -= i; V3 a = c[std::max(0, i - 1)], b = c[i], d = c[i + 1], e = c[std::min(n - 1, i + 2)]; if (!i) a = b * 2 - d; if (i == n - 2) e = d * 2 - b; return (b * 2 + (d - a) * f + (a * 2 - b * 5 + d * 4 - e) * (f * f) + (b * 3 - a - d * 3 + e) * (f * f * f)) * .5f; };
    const int S = 8; int k0 = int(h.m.P.size()); for (int i = 0; i <= steps; i++) { float t = float(i) / steps; V3 p = at(t), T = norm(at(t + .02f) - at(t - .02f)), N = nor(p); N = norm(N - T * dot(N, T)); V3 B = cross(T, N); float w = W * (.18f + .82f * smooth(-.05f, .30f, t)) * std::pow(std::max(0.f, 1 - std::pow(t, tipPow)), .75f), d = w * thick;
        for (int j = 0; j <= S; j++) { float a = 2 * PI * j / S, ca = std::cos(a), sa = std::sin(a); V3 q = p + B * (w * ca) + N * (d * sa), nn = norm(B * (ca * thick) + N * sa); h.m.add(q, nn, id + clampf(float(j <= S / 2 ? j : S - j) / (S / 2), .002f, .998f), t, T * .5f + V3{.5f, .5f, .5f}); h.sway.push_back(swayAmt * t * t); h.ink.push_back(clampf(w / .0045f, 0.f, 1.f)); } }
    for (int i = 0; i < steps; i++) for (int j = 0; j < S; j++) { int a = k0 + i * (S + 1) + j; auto f = [&](int x, int y, int z) { V3 A = h.m.P[x], g = cross(h.m.P[y] - A, h.m.P[z] - A); dot(g, h.m.N[x] + h.m.N[y] + h.m.N[z]) < 0 ? h.m.tri(x, z, y) : h.m.tri(x, y, z); }; f(a, a + 1, a + S + 2); f(a, a + S + 2, a + S + 1); }
}
float scarfEdge(V3 p);
const Part& headPart(int who) { static Part p[2]; static bool ok[2]; if (!ok[who]) { ok[who] = true; Part& h = p[who]; h.m = sdfMesh([=](V3 q) { return headSdf(q, who); }, {-.10f, -.122f, -.125f}, {.10f, .212f, .122f}, .0029f);
        for (V3 o : h.m.P) { float f = smooth(.045f, .07f, o.z) * smooth(-.040f, -.025f, o.y); h.ink.push_back(mixf(o.y < -.09f ? 0.f : 1.f, .55f, f)); }
        for (size_t i = 0; i < h.m.P.size(); i++) { V3 o = h.m.P[i]; float e = std::fabs(o.x) > .055f && o.z < .03f && o.y > .005f && o.y < .09f ? smooth(.0008f, .0045f, headSdf(o, who, false)) : 0; h.m.C[i] = {e, std::fabs(o.x) > .06f ? smooth(-.0002f, .0014f, earBowl(earFrame({std::fabs(o.x), o.y, o.z}))) : 1.f, 0}; } } return p[who]; }
struct Rng { uint32_t s; float operator()() { return hashf(s += 0x9e3779b9u); } float operator()(float a, float b) { return mixf(a, b, (*this)()); } };
const Part& hairY() { static Part h; if (!h.m.P.empty()) return h;
    Rng R{77}; auto sd = [](V3 p) { return cranium(p); }; std::function<V3(V3)> nor = [&](V3 p) { return grad(sd, p); }; int id = 1;
    auto onSkull = [&](V3 p, float hgt) { for (int k = 0; k < 6; k++) p = p + grad(sd, p) * ((hgt - sd(p)) * .95f); return p; };
    // layered waves over the top, from the forehead edge back to the crown so upper locks overlap lower ones
    V3 whorl{.012f, .19f, -.045f};
    const float rr[5] = {.072f, .058f, .043f, .027f, .008f}, bh[5] = {.004f, .008f, .014f, .018f, .019f}; const int nn[5] = {18, 15, 12, 8, 5};
    for (int k0 = 0; k0 < 5; k0++) for (int i = 0; i < nn[k0]; i++) { float th = 2 * PI * (i + R(-.25f, .25f) + .5f * (k0 & 1)) / nn[k0], r = rr[k0] * R(.92f, 1.06f), bk = smooth(.2f, -.5f, std::cos(th)); V3 p = onSkull(whorl + V3{std::sin(th) * r, .03f - r * .5f, std::cos(th) * r * 1.15f}, .008f); if (std::cos(th) > .55f && k0 == 0) continue;
        V3 rad = norm(V3{std::sin(th), 0, std::cos(th)}), flow = norm(rad + V3{-.20f, 0, .55f * (1 - bk)}); float L = R(.074f, .098f) * mixf(1.f, .78f, bk), amp = R(.72f, 1.0f) * mixf(1.f, .60f, bk) * (std::sin(th) < 0 ? -1 : 1), ph = .3f + .7f * std::sin(th * 2 + k0) + R(-.35f, .35f), lift = R(.006f, .012f) * mixf(1.f, .5f, bk) * (k0 > 2 ? .6f : 1.f), tipUp = R(-.004f, .010f) * (1 - bk); std::vector<V3> pts; V3 q = p; const int M = 11;
        for (int k = 0; k <= M; k++) { float t = float(k) / M, hh = bh[k0] * (1 - .55f * t) + .0045f + lift * std::sin(PI * std::pow(t, .7f)) + tipUp * t * t * t; hh = mixf(.009f, hh, smooth(-.04f, .50f, t)); pts.push_back(onSkull(q, hh)); V3 N = grad(sd, q), f = norm(flow - N * dot(flow, N)), s = cross(N, f); if (N.y < .35f) f = norm(f + V3{0, -.6f, 0}); float an = amp * std::sin(t * 6.8f + ph) * (.6f + .6f * t); q = q + (f * std::cos(an) + s * std::sin(an)) * (L / M); }
        lock(h, pts, nor, R(.0095f, .0145f), R(.32f, .44f), id++, .35f, 20, 1.7f); }
    for (int i = 0; i < 6; i++) { float x0 = (i - 2.5f) * .011f + R(-.002f, .002f); std::vector<V3> pts; V3 q = whorl + V3{x0 - .010f, .0f, -.034f + std::fabs(x0) * .3f}; float ph = R(-.5f, .5f); for (int k = 0; k <= 11; k++) { float t = k / 11.f; pts.push_back(onSkull(q, .010f + .015f * std::sin(PI * std::pow(t, .8f)))); V3 N = grad(sd, q), f0 = V3{x0 * 14, 0, 1}, f = norm(f0 - N * dot(f0, N)), s = cross(N, f); float an = .85f * std::sin(t * 6.8f + ph) * (.5f + .6f * t); q = q + (f * std::cos(an) + s * std::sin(an)) * (.098f / 11); } lock(h, pts, nor, R(.0115f, .0145f), .40f, id++, .35f, 22, 1.7f); }  // over the crown
    for (int i = 0; i < 9; i++) { float th = R(-1.9f, 1.9f), r = R(.012f, .055f); V3 q = whorl + V3{std::sin(th) * r, .03f - r * .5f, std::cos(th) * r * 1.2f}; V3 flow = norm(V3{std::sin(th), 0, std::cos(th) + .5f}); float s0 = R() < .5f ? -1 : 1; std::vector<V3> pts; for (int k = 0; k <= 10; k++) { float t = k / 10.f; pts.push_back(onSkull(q, .015f + .009f * std::sin(PI * t) - .003f * t)); V3 N = grad(sd, q), f = norm(flow - N * dot(flow, N)), s = cross(N, f); float an = s0 * (-.6f + 2.6f * t * t); q = q + (f * std::cos(an) + s * std::sin(an)) * .0056f; } lock(h, pts, nor, R(.0050f, .0075f), .5f, id++, .6f, 18, 1.8f); }  // loose curls on top
    // fringe: hand-placed locks {root, over the hairline, forehead, tip}; +x is his left
    struct F { V3 p[5]; float w, amp, ph, pw; }; const F fr[] = {
        {{{-.030f, .196f, -.002f}, {-.054f, .184f, .022f}, {-.071f, .158f, .036f}, {-.076f, .130f, .034f}, {-.070f, .100f, .041f}}, .0115f, .0035f, 0.f, 1.6f},
        {{{.046f, .190f, .000f}, {.063f, .178f, .024f}, {.071f, .154f, .044f}, {.070f, .130f, .054f}, {.067f, .108f, .058f}}, .0105f, .0040f, 2.f, 1.6f},
        {{{-.014f, .202f, .006f}, {-.038f, .194f, .042f}, {-.058f, .166f, .066f}, {-.068f, .132f, .070f}, {-.055f, .081f, .079f}}, .0130f, .0050f, 1.f, 1.7f},          // his right sweep
        {{{-.002f, .205f, .008f}, {-.022f, .203f, .050f}, {-.045f, .174f, .084f}, {-.058f, .137f, .090f}, {-.041f, .092f, .094f}}, .0135f, .0055f, .4f, 1.5f},
        {{{.036f, .200f, .008f}, {.052f, .190f, .042f}, {.058f, .164f, .070f}, {.053f, .134f, .083f}, {.057f, .084f, .077f}}, .0125f, .0050f, 3.f, 1.7f},               // his left sweep
        {{{.024f, .205f, .012f}, {.038f, .202f, .052f}, {.044f, .172f, .087f}, {.036f, .140f, .099f}, {.047f, .099f, .093f}}, .0120f, .0055f, 2.4f, 1.5f},
        {{{.018f, .208f, .012f}, {.020f, .209f, .060f}, {.012f, .182f, .100f}, {-.008f, .138f, .112f}, {.005f, .068f, .106f}}, .0150f, .0065f, 1.5f, 1.6f},              // the long centre lock
        {{{.006f, .208f, .012f}, {-.004f, .207f, .058f}, {-.018f, .178f, .098f}, {-.031f, .142f, .108f}, {-.014f, .084f, .106f}}, .0135f, .0060f, .7f, 1.5f},
        {{{.010f, .211f, .018f}, {.000f, .210f, .066f}, {-.020f, .178f, .102f}, {-.034f, .148f, .108f}, {-.030f, .120f, .108f}}, .0070f, .0060f, 3.4f, 1.4f},
        {{{.022f, .210f, .020f}, {.030f, .208f, .062f}, {.028f, .174f, .098f}, {.018f, .148f, .111f}, {.027f, .122f, .109f}}, .0070f, .0060f, .2f, 1.4f},
        {{{-.018f, .204f, .010f}, {-.040f, .194f, .048f}, {-.054f, .164f, .078f}, {-.056f, .140f, .086f}, {-.066f, .114f, .076f}}, .0050f, .0050f, 2.f, 1.4f}};
    std::function<float(V3)> fd = [](V3 p) { return headSdf(p, 0, false); };
    for (int i = 0; i < 13; i++) { float a0 = mixf(-1.0f, 1.0f, (i + R(.2f, .8f)) / 13), da = R(-.10f, .10f) - .10f, top = spl(hlY, std::fabs(a0)) + .020f, L = R(.034f, .050f) * (1 - .25f * std::fabs(a0)), ph = R(0, 6); std::vector<V3> c; for (int k = 0; k <= 8; k++) { float t = k / 8.f, a = a0 + da * t + .035f * std::sin(t * 7 + ph) * t; V3 q{std::sin(a) * .10f, top - L * t, std::cos(a) * .10f - .012f}; for (int n = 0; n < 8; n++) q = q + V3{std::sin(a), 0, std::cos(a)} * ((.0045f + .004f * std::sin(PI * t) - fd(q)) * .9f); c.push_back(q); } lock(h, c, nor, R(.0055f, .0085f), .35f, 500 + id++, .35f, 14, 1.5f); }   // short under-layer that breaks up the hairline
    for (auto& f : fr) { std::vector<V3> p; for (int i = 0; i <= 12; i++) { float t = i / 12.f * 4; int k = std::min(3, int(t)); t -= k; V3 a = f.p[std::max(0, k - 1)], b = f.p[k], c = f.p[k + 1], d = f.p[std::min(4, k + 2)]; if (!k) a = b * 2 - c; if (k == 3) d = c * 2 - b; V3 q = (b * 2 + (c - a) * t + (a * 2 - b * 5 + c * 4 - d) * (t * t) + (b * 3 - a - c * 3 + d) * (t * t * t)) * .5f; float g = i / 12.f; q.x += f.amp * 1.45f * std::sin(g * 10.f + f.ph) * smooth(.05f, .6f, g); q.y += .006f * smooth(.45f, .1f, g); q.z += .0045f * std::sin(g * 10.f + f.ph + 1.4f) * smooth(.2f, .7f, g); q.z -= .005f * smooth(.35f, .7f, g); float dd = fd(q); if (dd < .0065f) q = q + grad(fd, q) * (.0065f - dd); p.push_back(q); } lock(h, p, nor, f.w, .40f, id++, 1.f, 28, f.pw); }
    h.m.rest(); return h; }
const Part& capY() { static Part h; if (h.m.P.empty()) { h.m = sdfMesh(capSdf, {-.10f, .07f, -.125f}, {.10f, .218f, .108f}, .0050f); h.ink.assign(h.m.P.size(), .0f); } return h; }
// jasmine posy: +Y is the axis of the bouquet, stem down
const Part& jasmine() { static Part h; if (!h.m.P.empty()) return h; Mesh& m = h.m; Rng R{5}; auto put = [&](Mesh a, float kind, float r, const M4& x) { for (V3& c : a.C) c = {kind, r, 0}; m.append(a, x); };
    put(tube({{0, -.040f, 0}, {.001f, -.02f, 0}, {0, .002f, 0}}, {.0024f, .0022f, .0030f}, 8), 1, .5f, {}); for (int i = 0; i < 5; i++) put(ball({0, -.013f + i * .0022f, 0}, {.0034f, .0013f, .0034f}, 10), 2, .4f, {});
    for (int i = 0; i < 32; i++) { float z = 1 - (i + .5f) / 32 * .92f, r = std::sqrt(1 - z * z), a = i * 2.39996f; V3 d = norm({r * std::cos(a), z * .95f + .12f, r * std::sin(a)}); float rr = R(); M4 x = frameTo(d * .0055f + V3{0, .001f, 0}, d); float L = R(.0085f, .0115f);
        if (i % 7 == 1) { put(tube({{0, 0, 0}, {0, L * .9f, 0}}, {.0010f, .0012f}, 6), .5f, rr, x); for (int k = 0; k < 5; k++) { M4 y = x * T({0, L * .9f, 0}) * Ry(k * 2 * PI / 5) * Rx(1.15f); Mesh pt = ball({0, .0046f, 0}, {.0024f, .0052f, .0007f}, 10); for (size_t v = 0; v < pt.V.size(); v++) pt.V[v] = clampf(pt.P[v].y / .0098f); put(pt, 0, rr, y); } put(ball({0, L * .9f + .0006f, 0}, {.0009f, .0009f, .0009f}, 6), .5f, rr, x); }
        else { put(tube({{0, 0, 0}, {0, L * .35f, 0}, {0, L * .6f, 0}, {.0002f, L * .85f, 0}, {.0002f, L, 0}}, {.0009f, .0012f, .0024f, .0018f, 0}, 8), 0, rr, x); } }
    m.rest(); h.ink.assign(m.P.size(), 1); return h; }
const V3 KNOT{0, .004f, -.100f};
float scarfEdge(V3 p) { return (p.y - .1600f) * -.62f + (p.z - .0680f) * .785f + .0045f * smooth(.02f, .07f, std::fabs(p.x)); }   // < 0 = under the cloth
float scarfSdf(V3 p) {
    V3 k = p - KNOT; float psi = std::atan2(k.x, k.y * .85f + k.z * .35f + 1e-4f), along = len(k), a = psi * 5.2f + 1.3f * vnoise({psi * 2.5f, along * 14, 3}); float fold = (std::pow(.5f + .5f * std::sin(a * 1.9f), 2.2f) * .0085f + std::pow(.5f + .5f * std::sin(a * 3.7f + 2), 3.f) * .0040f) * smooth(.015f, .05f, along) * smooth(.25f, .09f, along);
    float d = sdEll(p - V3{0, .1035f, -.0125f}, {.0755f, .0965f, .0985f}); d = smin(d, sdEll(p - V3{0, .052f, -.092f}, {.047f, .044f, .040f}), .045f); d = smin(d, sdEll(p - KNOT - V3{0, .012f, .012f}, {.030f, .016f, .016f}), .03f);
    float e = scarfEdge(p); d -= .0085f + fold + .0022f * smooth(.0f, -.003f, e) * smooth(-.017f, -.012f, e); return smax(d, e, .004f) * .8f;
}
const Part& scarf() { static Part h; if (!h.m.P.empty()) return h;
    h.m = sdfMesh(scarfSdf, {-.105f, -.03f, -.155f}, {.105f, .23f, .10f}, .0034f); for (size_t i = 0; i < h.m.P.size(); i++) { V3 p = h.m.P[i]; float ao = clampf(scarfSdf(p + h.m.N[i] * .010f) / .0040f - 1.f); h.m.C[i] = {-scarfEdge(p), std::atan2(p.x, p.y - .06f) * .09f, ao}; h.sway.push_back(0); h.ink.push_back(1); }
    for (int i = 0; i < 2; i++) { float s = i ? -1.f : 1.f; auto add = [&](const std::vector<V3>& c, const std::vector<float>& r, float flat, float sw, V3 up) { Mesh t = tube(c, r, 12, flat, up); for (size_t k = 0; k < t.P.size(); k++) { t.C[k] = {sw > 0 ? (1 - t.V[k]) * .11f : .05f, t.U[k] * .06f, .75f + .25f * std::sin(t.U[k] * 6 * PI)}; if (sw > 0) t.P[k] += t.N[k] * (.0014f * std::sin(t.U[k] * 6 * PI)); h.sway.push_back(sw * t.V[k] * t.V[k]); h.ink.push_back(1); } h.m.append(t); };
        V3 k = KNOT; add({k + V3{s * .002f, .010f, -.004f}, k + V3{s * .012f, .004f, -.014f}, k + V3{s * .010f, -.010f, -.012f}, k + V3{s * .000f, -.008f, -.004f}}, {.008f, .0105f, .0095f, .006f}, .8f, 0, {1, 0, 0});
        add({k + V3{s * .004f, -.004f, -.010f}, k + V3{s * .018f, -.028f, -.020f}, k + V3{s * .024f, -.062f, -.020f}, k + V3{s * .032f, -.098f, -.026f - .006f * i}, k + V3{s * .030f, -.128f + .02f * i, -.022f}}, {.007f, .013f, .018f, .021f, .016f}, .30f, 3.2f, {0, 0, 1}); }
    h.m.rest(); return h; }
const Part& hairM() { static Part h; if (!h.m.P.empty()) return h; Rng R{19}; auto sd = [](V3 p) { return cranium(p); }; std::function<V3(V3)> nor = [&](V3 p) { return grad(sd, p); }; auto on = [&](V3 p, float hg) { for (int k = 0; k < 6; k++) p = p + grad(sd, p) * ((hg - sd(p)) * .95f); return p; }; int id = 1;
    for (int s = -1; s <= 1; s += 2) for (int i = 0; i < 17; i++) { float t = (i + R(-.25f, .25f)) / 16, a = .05f + 1.02f * t; float hy = spl(hlM, a) - .001f; float r = .1f; V3 p{s * std::sin(a) * r, hy, std::cos(a) * r - .012f}; p = on(p, .0015f); p.y = mixf(p.y, hy, .7f); std::vector<V3> c; V3 q = p; float L = .058f + .02f * t; // combed back from a soft centre part
        for (int k = 0; k <= 8; k++) { float f = k / 8.f; float under = smooth(.002f, -.010f, scarfEdge(q)); c.push_back(on(q, mixf(.0020f + .0085f * std::sin(PI * std::min(1.f, f * .75f + .05f)), -.002f, under))); V3 N = grad(sd, q), dir = norm(V3{s * (.85f - .5f * f), .25f - 1.15f * f * (1.2f - t) , -.55f - .4f * f}); dir = norm(dir - N * dot(dir, N)); q += dir * (L / 8); }
        lock(h, c, nor, R(.0060f, .0085f), .42f, id++, .05f, 14, 6.f); }
    const V3 ws[][5] = {{{.070f, .124f, .014f}, {.074f, .104f, .028f}, {.0735f, .076f, .034f}, {.070f, .046f, .029f}, {.073f, .020f, .024f}}, {{.066f, .130f, .024f}, {.071f, .112f, .038f}, {.0715f, .090f, .043f}, {.071f, .068f, .037f}, {.067f, .050f, .039f}}, {{.018f, .146f, .080f}, {.032f, .143f, .083f}, {.046f, .130f, .079f}, {.055f, .112f, .072f}, {.053f, .097f, .074f}}};
    for (int s = -1; s <= 1; s += 2) for (int i = 0; i < 3; i++) { if (i == 2 && s < 0) continue; std::vector<V3> c; for (V3 p : ws[i]) { p.x *= s; float d = sd(p); if (d < .003f && p.y > .08f) p = p + grad(sd, p) * (.003f - d); c.push_back(p); } lock(h, c, nor, .0028f - .0005f * i, .5f, id++, 1.3f, 18, 2.f); }
    h.m.rest(); return h; }
const Part& hoops() { static Part h; if (!h.m.P.empty()) return h; for (int s = -1; s <= 1; s += 2) { std::vector<V3> c; std::vector<float> r; for (int i = 0; i <= 20; i++) { float a = 2 * PI * i / 20; c.push_back({s * .0800f + s * .0015f * std::cos(a), .0085f + .0110f * std::cos(a), -.0085f + .0110f * std::sin(a)}); r.push_back(.00125f); } h.m.append(tube(c, r, 8, 1, {1, 0, 0})); } h.m.rest(); h.ink.assign(h.m.P.size(), .8f); return h; }
// lashes stand off the lid so the eye keeps its shape in profile
Mesh lashes(int who, float open) { Mesh m; const EyeG& g = eyeG[who]; V3 N = eyeN(who), T0 = eyeT(who); const int n = 30; for (int sd = 1; sd >= -1; sd -= 2) { int k0 = int(m.P.size()); for (int i = 0; i <= n; i++) { float u = mixf(-.55f, 1.16f, float(i) / n), Y = lashY(who, u, open) * g.hh + lashTh(who, u) * .45f; V3 p = g.C + T0 * (u * g.hw) + V3{0, Y, 0} + N * .015f; for (int k = 0; k < 14; k++) { float d = headSdf(p, who); if (d < 1e-4f) break; p = p - N * (d * .9f); }
            float w = smooth(-.55f, .75f, u), len_ = (.0010f + .0040f * w) * (who ? (i % 3 == 1 ? 1.f : i % 3 == 2 ? .85f : .74f) : .62f + .38f * smooth(.55f, 1.f, u)) * (i == n ? .2f : 1.f), upk = mixf(-.55f, .42f, smooth(.1f, .7f, open)); V3 d = norm(N * .85f + T0 * (.75f * w) + V3{0, upk, 0}), tip = p + d * len_, r = p - N * .0008f; V3 up{0, 1, 0}; auto mir = [&](V3 q) { q.x *= sd; return q; }; m.add(mir(r + up * .0006f), up, 0, 0); m.add(mir(r - up * .0006f), -up, 0, 0); m.add(mir(tip), norm(d), 0, 1); }
        for (int i = 0; i < n; i++) { int a = k0 + i * 3, b = a + 3; if (sd > 0) { m.quad(a, b, b + 2, a + 2); m.quad(a + 1, a + 2, b + 2, b + 1); } else { m.quad(a, a + 2, b + 2, b); m.quad(a + 1, b + 1, b + 2, a + 2); } } }
    m.rest(); return m; }
}  // namespace
// ============================================================ contract
HeadInfo headInfo(Who who) { static HeadInfo hi[2]; static bool ok[2]; if (!ok[who]) { ok[who] = true; const EyeG& g = eyeG[who]; hi[who].mouthY = -.0040f; for (int s = 0; s < 2; s++) { float x = s ? -1.f : 1.f; hi[who].eye[s] = {x * g.C.x, g.C.y, hmap().at(who, g.C.x, g.C.y)}; hi[who].cheek[s] = {x * .040f, .028f, hmap().at(who, .040f, .028f)}; } } return hi[who]; }
void emitHead(World& w, Who who, const M4& head, const M4&, const Face& f, const CharOpts& o) {
    hmap(); std::vector<float> q(NPRM); for (int i = 0; i < 3; i++) q[BX + i] = head.x[i], q[BY + i] = head.y[i], q[BZ + i] = head.z[i], q[BT + i] = head.t[i];
    q[OPEN] = f.open; q[GX] = f.gx; q[GY] = f.gy; q[BROW] = f.brow; q[SAD] = f.sad; q[SMILE] = f.smile; q[MOUTH] = f.mouth; q[TEAR] = f.tear; q[WET] = f.wet; q[HOLLOW] = f.hollow; q[BLUSH] = f.blush; q[PALE] = o.pale; q[WHO] = float(who); q[JAS] = std::max(0.f, o.jasmine);
    V3 wd = head.idir(norm(o.windDir)); float now = World::now;
    auto put = [&](const Part& p, Shader sh, float ink, const M4& x) { w.moving.emplace_back(); Mesh& m = w.moving.back(); m.append(p.m, x); m.sh = sh; m.mask = o.mask; m.ink = o.mask & CAM ? ink * o.ink : 0;   /* the engine draws hulls whatever the mask is */ m.inkW = p.ink; m.prm = q;
        if (!p.sway.empty()) for (size_t i = 0; i < m.P.size(); i++) if (p.sway[i] > 1e-4f) { V3 r = p.m.P[i]; float ph = r.x * 38 + r.y * 21, k = p.sway[i] * .010f, br = .06f * std::sin(now * 1.7f + ph); V3 d = wd * (o.wind * (.55f + .45f * std::sin(now * 5.1f + ph) + .2f * std::sin(now * 9.7f + ph * 1.7f)) + br) + V3{0, 1, 0} * (o.wind * .30f * std::sin(now * 6.3f + ph * 1.3f)); m.P[i] += head.dir(d * k); }
        return &m; };
    Mesh* h = put(headPart(who), skinSh, 1.9f, head); if (f.mouth > 0) for (size_t i = 0; i < h->P.size(); i++) { V3 r = h->O[i]; float k = smooth(.002f, -.016f, r.y) * smooth(-.075f, -.045f, r.y) * smooth(-.01f, .06f, r.z); if (k > 0) h->P[i] += head.dir(V3{0, -.0055f, -.0015f} * (k * f.mouth)); }
    { Part p; p.m = lashes(who, clampf(f.open, 0, 1.25f)); put(p, lashSh, 0, head); }
    if (who == YASSINE) { put(capY(), capSh, 0, head); put(hairY(), hairSh, 1.15f, head); if (o.jasmine >= 0) { float j = clampf(o.jasmine); M4 x = T({.0830f, .0830f, -.0270f}) * Rz(-.38f - .5f * j) * Rx(-.10f) * S(V3{1, 1, 1} * (1.22f - .18f * j)); put(jasmine(), jasSh, .7f, head * x); } }
    else { put(hairM(), hairSh, 1.0f, head); put(scarf(), scarfSh, 1.8f, head); put(hoops(), goldSh, .8f, head); }
}
