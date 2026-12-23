// The family room: summer evening, one lamp on the floor in front of the table. Everything is modelled and painted in code.
#include "sets.h"
float (*gSunMask)(V3 p) = nullptr;                                          // lets a shot draw a shadow across the painted window light
namespace {
// ============================================================ state the painters need (set by buildRoom / lightRoom)
float gDim = 0; bool gOud = true;
const V3 LAMP{.54f, .40f, 2.60f};
const V3 OUD{-1.0f, 1.10f, .205f}; const float OUD_TILT = .10f, OB = .50f, ON = .20f;      // face plane of the hanging oud; bowl and neck length
const V3 TVP{2.0f, .5f, .25f}; const float CAB_X0 = 1.66f, CAB_X1 = 2.36f, CAB_Z = .44f, CAB_H = .5f;
const float DX0 = -2.2f, DX1 = -1.5f, DH = 1.92f;                                             // curtained doorway in the back wall
V3 warmLamp() { return mix(V3{1.f, .74f, .48f}, V3{1.f, .62f, .32f}, gDim); }
float n2(float x, float y, float s = 0) { return vnoise({x, y, s}); }
// painted highlight of the lamp (and a cool one from the evening sky): clean, noise-free, slightly stepped like cel gloss
void gloss(Surf& s, float k, float pw, float soft = .28f, float cool = .35f) {
    V3 r = s.d - s.n * (2 * dot(s.d, s.n)); float a = std::pow(std::max(0.f, dot(r, norm(LAMP - s.p))), pw), b = std::pow(std::max(0.f, dot(r, norm(V3{.25f, .62f, .74f}))), pw * .7f);
    s.emi += warmLamp() * (k * smooth(.5f - soft, .5f + soft, a)) + mix(V3{1.f, .78f, .62f}, V3{.35f, .55f, 1.f}, gDim) * (k * cool * mixf(.5f, .28f, gDim) * smooth(.5f - soft, .5f + soft, b));
}
void bump(Surf& s, V3 q, float k) { float e = .35f, c = vnoise(q); V3 g{vnoise(q + V3{e, 0, 0}) - c, vnoise(q + V3{0, e, 0}) - c, vnoise(q + V3{0, 0, e}) - c}; s.n = norm(s.n - g * k); }
// ============================================================ placing
void paint(Mesh& m, V3 c) { std::fill(m.C.begin(), m.C.end(), c); }
// ink: line width in millimetres of world space (static sets have no per-frame hull, so the line is part of the set)
void put(World& w, const Mesh& m, Shader sh, V3 col = {1, 1, 1}, float ink = 0, const M4& x = {}, int mask = ALL) {
    Mesh o; o.append(m, x); paint(o, col); o.sh = sh; o.mask = mask;
    if (ink > 0) { Mesh h; h.F = o.F; h.N = o.N; h.P.resize(o.P.size()); for (size_t i = 0; i < o.P.size(); i++) h.P[i] = o.P[i] + o.N[i] * (ink * .001f); h.mask = CAM | HULL; w.fixed.push_back(std::move(h)); }
    w.fixed.push_back(std::move(o));
}
std::vector<V3> curve(const std::vector<V3>& k, int per = 8) {                               // Catmull-Rom through the points
    std::vector<V3> o; int n = int(k.size()); for (int i = 0; i + 1 < n; i++) for (int j = 0; j < per; j++) { float t = float(j) / per; V3 a = k[std::max(0, i - 1)], b = k[i], c = k[i + 1], d = k[std::min(n - 1, i + 2)]; o.push_back((b * 2 + (c - a) * t + (a * 2 - b * 5 + c * 4 - d) * (t * t) + (b * 3 - a - c * 3 + d) * (t * t * t)) * .5f); }
    o.push_back(k.back()); return o; }
Mesh rope(const std::vector<V3>& k, float r, int seg = 8, int per = 8) { auto p = curve(k, per); return tube(p, std::vector<float>(p.size(), r), seg); }
Mesh torus(float R0, float r, int a = 48, int b = 8) { std::vector<V3> p; for (int i = 0; i <= a; i++) { float t = 2 * PI * i / a; p.push_back({R0 * std::cos(t), 0, R0 * std::sin(t)}); } return tube(p, std::vector<float>(p.size(), r), b); }
// soft cushion in the XY plane, thickness along Z, pinched corners
Mesh pillow(float W, float H, float D, int n = 26, float seed = 0) {
    auto side = [=](float sg) { return [=](float u, float v) { float a = (2 * clampf(u) - 1), b = 2 * clampf(v) - 1; a = mixf(a, std::sin(a * PI / 2), .5f); b = mixf(b, std::sin(b * PI / 2), .5f); float x = a * sg, pin = 1 - .07f * (1 - b * b) * std::fabs(a), pip = 1 - .07f * (1 - a * a) * std::fabs(b);
        float z = std::pow(std::max(0.f, (1 - a * a) * (1 - b * b)), .42f); z *= 1 + .10f * (n2(x * 2.4f + seed, b * 2.4f, 1) - .5f) - .06f * std::exp(-8 * (x * x + (b - .5f) * (b - .5f)));
        z += .05f * std::sin((std::fabs(a) - std::fabs(b)) * 13 + seed) * std::fabs(a * b) * (1 - std::max(a * a, b * b)) * 3; return V3{x * W / 2 * pin, b * H / 2 * pip, sg * z * D / 2}; }; };
    Mesh m = grid(n, n, side(1)); m.append(grid(n, n, side(-1))); return m; }
Mesh piping(float W, float H, float r) { std::vector<V3> p; for (int i = 0; i <= 96; i++) { float t = float(i % 96) / 24; int k = int(t); float a = 2 * (t - k) - 1; V3 q = k == 0 ? V3{a, -1, 0} : k == 1 ? V3{1, a, 0} : k == 2 ? V3{-a, 1, 0} : V3{-1, -a, 0}; p.push_back({q.x * W / 2 * (1 - .07f * (1 - q.y * q.y)), q.y * H / 2 * (1 - .07f * (1 - q.x * q.x)), 0}); } return tube(p, std::vector<float>(p.size(), r), 6, 1, {0, 0, 1}); }

// ============================================================ the oud's outline, shared by the model and the pale patch it leaves
float oudW(float y) { float t = clampf(y / OB); const float m = .36f, W = .188f; if (t < m) { float a = (m - t) / m; return W * std::sqrt(std::max(0.f, 1 - a * a)); } float s = (t - m) / (1 - m); return .026f + (W - .026f) * mixf(.5f + .5f * std::cos(PI * s), 1 - s * s, .42f); }
float oudSd(float x, float y) {                                                               // approximate distance in the wall plane, wall coordinates
    x -= OUD.x; y -= OUD.y; float c = std::cos(OUD_TILT), s = std::sin(OUD_TILT); float X = c * x + s * y, Y = -s * x + c * y; float d = 1;
    for (int i = 0; i <= 14; i++) { float v = i / 14.f * OB, r = oudW(v) * .93f; r = std::min(r, std::max(.02f, std::min(v + .012f, 1.f))); d = std::min(d, std::hypot(X, Y - v) - r); }
    d = std::min(d, sdBox({X, Y - OB - ON * .5f, 0}, {.021f, ON * .5f + .02f, 1}, .008f)); return std::min(d, sdBox({X, Y - OB - ON - .045f, 0}, {.030f, .034f, 1}, .010f)); }

// ============================================================ the evening sun (later the moon) through the window behind the camera, landing on the oud.
// Painted analytically: a perfectly clean patch at any sample count. Returns irradiance / pi.
const float WX0 = .50f, WX1 = 1.46f, WY0 = 1.72f, WY1 = 2.54f, WZ = 3.8f; const V3 SUND{-.5f, -.155f, -1};
V3 sunCol() { float e = 1 - gDim; return V3{1.f, .50f, .19f} * (4.3f * e * e) + V3{.26f, .46f, 1.f} * (1.15f * smooth(.35f, 1, gDim)); }
V3 sunOn(V3 p, V3 n, bool oudShadow = true) {
    float c = -dot(n, norm(SUND)); if (c <= 0 || p.z > 3.7f) return {}; float k = WZ - p.z; float x = p.x - SUND.x * k, y = p.y - SUND.y * k; const float s = .022f; if (x < WX0 - s || x > WX1 + s || y < WY0 - s || y > WY1 + s) return {};
    auto in = [&](float a, float b, float v) { return smooth(a - s, a + s, v) * smooth(b + s, b - s, v); }; float m = 0; const float mx = (WX0 + WX1) / 2, h = (WY1 - WY0) / 3; for (int i = 0; i < 2; i++) for (int j = 0; j < 3; j++) m += in(i ? mx + .024f : WX0, i ? WX1 : mx - .024f, x) * in(WY0 + h * j + .018f, WY0 + h * (j + 1) - .018f, y);
    if (p.z < .1f && oudShadow && gOud) { float dz = .155f - p.z; m *= smooth(-.006f, .008f, oudSd(p.x + .5f * dz, p.y + .155f * dz)); }
    if (gSunMask && m > 0) m *= gSunMask(p);
    return sunCol() * (m * c / PI); }

// ============================================================ painters
void shWall(Surf& s) {
    bool back = std::fabs(s.on.z) > .5f; float x = back ? s.o.x : s.o.z + 9, y = s.o.y; bool noOud = back && s.prm && s.prm[0] > .5f, noTv = back && s.prm && s.prm[1] > .5f;
    float big = fbm({x * .9f, y * 1.1f, 2}, 3), wob = fbm({x * 3, y * 3, 8}, 3), str = fbm({x * 3.2f + y * 2.2f + wob * 2, y * 11 - x * 4 + wob * 2, 5}, 4), fine = fbm({x * 46, y * 38, 3}, 2);
    V3 up = mix(hex(0xf7e9d0), hex(0xecd3ae), smooth(.35f, .68f, big)); up = mix(up, hex(0xfff6e2), .42f * smooth(.50f, .62f, str)); up = mix(up, hex(0xe2c7a8), .26f * smooth(.56f, .70f, fbm({x * 2.1f + 40, y * 4.6f + wob * 2, 1}, 4)));
    V3 lo = mix(hex(0xb2cfa8), hex(0x94bda0), smooth(.35f, .65f, big)); lo = mix(lo, hex(0xcbdfb8), .40f * smooth(.50f, .62f, str)); lo = mix(lo, hex(0x84b0a0), .32f * smooth(.52f, .68f, fbm({x * 3 + 11, y * 2.2f, 4}, 4)));
    float ed = .985f + .009f * (n2(x * 2.3f, 1) - .5f) + .003f * (n2(x * 17, 2) - .5f), k = smooth(ed + .0025f, ed - .0025f, y), ln = smooth(.0025f, 0, std::fabs(y - ed - .021f) - .0065f - .003f * n2(x * 9, 5));
    float wear = fbm({x * 7, y * 9, 6}, 4); lo = mix(lo, hex(0xe9d9b8), .50f * smooth(.705f, .74f, wear + .10f * (n2(x * 44, y * 44, 3) - .5f) + .07f * smooth(.35f, .05f, y) + .035f * smooth(.10f, .0f, std::fabs(y - .98f))));      // chipped paint
    s.alb = mix(up, lo, k); s.alb = mix(s.alb, hex(0x4f8a8c), ln * (.82f - .30f * smooth(.45f, .9f, n2(x * 6, 9))));
    s.alb = mix(s.alb, s.alb * V3{.72f, .60f, .66f}, smooth(.34f, .02f, y + .12f * (wob - .5f)) * .75f);                                       // years of floor washing
    s.alb = mix(s.alb, s.alb * V3{.86f, .74f, .66f}, .8f * smooth(1.9f, 2.7f, y + .5f * (big - .5f)));
    s.alb = s.alb * (.965f + .07f * fine);
    if (back) {                                                                                 // a soft halo of age round things that hung for years
        float od = oudSd(x, y); if (!noOud) s.alb = s.alb * (1 - .16f * smooth(.03f, -.02f, od));
        else { float in = smooth(.004f, -.004f, od + .004f * (wob - .5f)); V3 clean = mix(hex(0xfffaf0), hex(0xfff3de), str); s.alb = mix(s.alb * (1 - .30f * std::exp(-std::max(0.f, od) * 26) - .16f * smooth(.012f, 0, std::fabs(od - .004f))), clean, in * .97f); }
        float px = .345f / 2, py = .285f / 2, pd = sdBox({x - .08f, y - 1.55f, 0}, {px + .05f, py + .05f, 1}, .01f); s.alb = s.alb * (1 - .10f * smooth(.03f, 0, pd));
        if (noTv) { float d = sdBox({x - TVP.x, y - .735f, 0}, {.285f, .18f, 1}, .012f), in = smooth(.004f, -.004f, d); V3 cl = y < ed ? hex(0xb4dcbc) : hex(0xfff6e4); s.alb = mix(s.alb * (1 - .30f * std::exp(-std::max(0.f, d) * 20) - .22f * smooth(.010f, 0, std::fabs(d - .003f))), cl, in * .9f); }
    }
    bump(s, V3{x * 9 + str * 3, y * 14, 1}, .10f); bump(s, V3{x * 2.2f, y * 2.6f, 3}, .14f); if (back) s.emi += s.alb * sunOn(s.p, s.n);
}
void shCeil(Surf& s) { s.alb = hex(0xe8d6bd) * (.9f + .2f * fbm(s.o * 2, 3)); }
void shFloor(Surf& s) {                                                                         // 20 cm cement tiles: petals, star and corner diamonds, worn by feet
    const float T0 = .2f; float X = s.o.x / T0, Z = s.o.z / T0; int ix = int(std::floor(X)), iz = int(std::floor(Z)); float u = X - ix - .5f, v = Z - iz - .5f; float au = std::fabs(u), av = std::fabs(v);
    float wb = .012f * (n2(s.o.x * 30, s.o.z * 30) - .5f); float r = std::hypot(u, v) + wb, a = std::atan2(v, u); float aa = .012f + .004f * len(s.p - V3{0, .8f, 3.4f});
    V3 cream = hex(0xeadcc0), sage = hex(0x86a48c), blue = hex(0x476a86), terra = hex(0xbd6a4a);
    V3 c = cream; auto lay = [&](float d, V3 k, float o = 1) { c = mix(c, k, o * smooth(aa, -aa, d)); };
    float pet = std::min(std::hypot(au - .5f, av - .5f) - .40f + wb, 9.f); lay(pet, sage); lay(std::fabs(pet) - .018f, blue); lay(au + av > 1 ? 1.f : (1 - au - av) * .7071f - .15f, terra); lay(std::fabs((1 - au - av) * .7071f - .19f) - .012f, cream);
    float st = r - .20f - .055f * std::cos(4 * a); lay(st, blue); lay(r - .115f - .03f * std::cos(4 * a + PI), cream); lay(r - .05f, terra); lay(std::fabs(r - .30f) - .008f, terra, .7f);
    float tone = hash3(ix, iz, 3); c = c * (.88f + .18f * tone) * mix(V3{1, 1, 1}, V3{1.04f, .98f, .92f}, hash3(ix, iz, 9)); c = mix(c, hex(0xd9c6a6), .30f * smooth(.42f, .66f, fbm({s.o.x * 3, s.o.z * 3, 1}, 4)));
    float g = std::min(.5f - au, .5f - av); c = mix(c * V3{.55f, .45f, .5f}, c, smooth(.006f, .006f + aa, g)); s.alb = c * (.95f + .1f * n2(s.o.x * 90, s.o.z * 90));
    if (g < .03f) { V3 t = au > av ? V3{u > 0 ? 1.f : -1.f, 0, 0} : V3{0, 0, v > 0 ? 1.f : -1.f}; s.n = norm(s.n + t * (.12f * (1 - g / .03f))); }
    s.n = norm(s.n + V3{hash3(ix, iz, 5) - .5f, 0, hash3(ix, iz, 6) - .5f} * .035f); s.f0 = .035f; s.rough = .42f; gloss(s, .10f, 26, .4f);
}
void shRug(Surf& s) {                                                                           // margoum: flat-woven, so every line is a staircase of knots
    const float K = .0125f; float x = s.o.x, z = s.o.z - 1.5f; float qx = (std::floor(x / K) + .5f) * K, qz = (std::floor(z / K) + .5f) * K; float ax = std::fabs(qx), az = std::fabs(qz);
    V3 red = hex(0xb23a2c), deep = hex(0x82262c), cream = hex(0xefe0c0), ink = hex(0x34304f), och = hex(0xdb9438); V3 c = red;
    float abr = n2(x * 5, 3) * .6f + n2(x * 19, 4) * .4f;
    auto tri = [](float t, float p) { t = t / p; return std::fabs(t - std::floor(t) - .5f) * 2; };
    if (ax < 1.0f) {                                                                             // field: three great lozenges on a red ground
        float cx = qx - std::round(qx / .64f) * .64f, acx = std::fabs(cx); float d = acx / .30f + az / .50f;
        if (d < 1.02f) c = cream; if (d < .93f) c = deep; if (d < .80f) c = och; if (d < .75f) c = ink; if (d < .60f) c = cream; if (d < .52f) c = red; if (d < .32f) c = cream; if (d < .20f) c = ink; if (d < .10f) c = och;
        if (d > .60f && d < .75f && tri(az + acx * .4f, .10f) > .62f) c = cream;                  // teeth inside the lozenge
        float ox = .32f - acx, e = ox / .16f + std::fabs(az - .47f) / .17f; if (d > 1.05f) { if (e < 1) c = cream; if (e < .74f) c = ink; if (e < .42f) c = och; float e2 = ox / .085f + az / .10f; if (e2 < 1) c = cream; if (e2 < .5f) c = deep; }
    } else {                                                                                      // end bands
        float b = ax - 1.0f; if (b < .03f) c = cream; else if (b < .05f) c = ink; else if (b < .19f) { c = deep; float d = std::fabs(b - .12f) / .062f + tri(qz, .17f); if (d < 1) c = cream; if (d < .62f) c = och; if (d < .3f) c = ink; } else if (b < .21f) c = ink; else if (b < .24f) c = cream; else if (b < .31f) c = tri(qz, .09f) * .07f > b - .24f ? red : cream; else if (b < .33f) c = och; else c = deep;
    }
    if (az > .66f) { float b = az - .66f; if (b < .018f) c = cream; else if (b < .10f) c = tri(qx, .12f) * .082f > b - .018f ? ink : och; else if (b < .118f) c = cream; else c = deep; }
    s.alb = c * (.80f + .30f * abr) * (.90f + .2f * n2(x * 60, z * 60)); float far = clampf(1.6f - len(s.p - V3{0, .8f, 3.4f}) * .35f); float rib = std::sin(z / .006f * PI); s.alb = s.alb * (1 - .10f * far * (.5f + .5f * rib)); s.alb = mix(s.alb, s.alb + hex(0xf2c890) * .06f, smooth(.5f, .7f, fbm({x * 2, z * 2, 7}, 3)));
}
void shWool(Surf& s) { s.alb = s.c * (.82f + .3f * vnoise(s.o * 70)); }
void woodBase(Surf& s, V3 q, float rings) { float w = fbm({q.x * 5, q.y * 1.1f, q.z * 5}, 3), g = std::sin((q.x + q.z * .7f + w * .34f) * rings), f = fbm({q.x * 90, q.y * 5, q.z * 90}, 2); s.alb = s.c * mix(V3{.72f, .60f, .58f}, V3{1.16f, 1.12f, 1.0f}, smooth(-.8f, .9f, g) * .36f + f * .45f + .10f); }
void shWood(Surf& s) { woodBase(s, s.o, 130); gloss(s, .22f, 30, .35f); }
void shWoodX(Surf& s) { woodBase(s, {s.o.y, s.o.x, s.o.z}, 130); gloss(s, .22f, 30, .35f); }
void shBlueWood(Surf& s) { float n = fbm({s.o.x * 22, s.o.y * 3, s.o.z * 22}, 3), chip = fbm({s.o.x * 26, s.o.y * 13, s.o.z * 26}, 3); s.alb = mix(hex(0x2f78a8), hex(0x4f9cc0), smooth(.35f, .65f, n)); s.alb = mix(s.alb, hex(0xc9b48c), .8f * smooth(.70f, .73f, chip)); gloss(s, .10f, 14, .4f); }
void shTable(Surf& s) {                                                                          // round plank top with an inlaid ring, years of polish
    float r = std::hypot(s.o.x, s.o.z); if (s.on.y > .6f) { float pl = std::floor(s.o.x / .15f + 100.5f), e = std::fabs(s.o.x / .15f + 100.5f - pl); e = std::min(e, 1 - e) * .15f; V3 q{s.o.x + pl * 3.1f, s.o.z + pl, pl}; woodBase(s, q, 105); s.alb = s.alb * (.90f + .18f * hashf(uint32_t(pl) * 77)); s.alb = s.alb * mixf(.55f, 1, smooth(.0012f, .004f, e));
        s.alb = mix(s.alb, hex(0xe0a95a), .75f * smooth(.0025f, .0005f, std::fabs(r - .385f) - .0035f)); s.alb = mix(s.alb, hex(0x4a241c), .7f * smooth(.0018f, 0, std::fabs(std::fabs(r - .385f) - .0085f) - .001f));
        float ring = std::fabs(std::hypot(s.o.x - .12f, s.o.z + .02f) - .031f); s.alb = s.alb * (1 + .22f * smooth(.003f, .001f, ring)); } else woodBase(s, s.o, 130);
    s.f0 = .045f; s.rough = .16f; gloss(s, .20f, 24, .45f, .6f); }
// stripes: s.c.x picks the cloth
void shStripe(Surf& s) {
    int k = int(s.c.x + .5f); struct B { float w; uint32_t c; }; static const std::vector<std::vector<B>> cl = {
        {{.075f, 0x2f5674}, {.010f, 0xf0dfba}, {.020f, 0xb8452f}, {.010f, 0xf0dfba}, {.050f, 0x274661}, {.008f, 0xd99a3e}, {.030f, 0x274661}, {.008f, 0xd99a3e}},          // 0 mattress: indigo
        {{.050f, 0xb8402e}, {.010f, 0xf2e2c0}, {.012f, 0x3a3a5c}, {.010f, 0xf2e2c0}, {.040f, 0xc9553a}, {.022f, 0xe0a044}},                                               // 1 red
        {{.040f, 0xf0dfbe}, {.012f, 0x3f7f8c}, {.026f, 0xf0dfbe}, {.030f, 0x3f7f8c}, {.012f, 0xd98a3a}},                                                                    // 2 cream / teal
        {{.045f, 0xd99636}, {.010f, 0xf6e8c8}, {.018f, 0x9c3b30}, {.010f, 0xf6e8c8}, {.030f, 0xc7812c}},                                                                    // 3 saffron
        {{.034f, 0x3c7682}, {.008f, 0xf2e2c0}, {.050f, 0x2f6170}, {.008f, 0xf2e2c0}, {.016f, 0xc8553c}}};                                                                    // 4 teal
    auto& b = cl[std::clamp(k, 0, 4)]; float per = 0; for (auto& q : b) per += q.w; float x = s.o.x + .003f * (n2(s.o.x * 8, s.o.y * 9, s.o.z * 9) - .5f) + 20 * per; x -= std::floor(x / per) * per; V3 c; float aa = .0012f; float at = 0; c = hex(b.back().c);
    for (auto& q : b) { c = mix(c, hex(q.c), smooth(at - aa, at + aa, x)); at += q.w; }
    s.alb = c * (.84f + .22f * fbm(s.o * 14, 3)) * (.95f + .1f * std::sin(s.o.y * 1400) * 0 + .05f); bump(s, s.o * 16, .10f); }
void shCloth(Surf& s) { s.alb = s.c * (.84f + .28f * fbm(s.o * 12, 3)); bump(s, s.o * 20, .08f); }
// ---- instrument
void shBowl(Surf& s) { float k = s.u * 15, f = k - std::floor(k), e = std::min(f, 1 - f); bool od = int(std::floor(k)) & 1; float g = fbm({s.u * 80, s.v * 7, 2}, 3); s.alb = (od ? hex(0x9a4a22) : hex(0x6b2c1c)) * (.75f + .5f * g); s.alb = mix(hex(0xe6b877), s.alb, smooth(.03f, .06f, e)); s.emi += s.alb * sunOn(s.p, s.n); gloss(s, .55f, 28, .22f, .5f); }
void shFace(Surf& s) {                                                                           // soundboard, local x,y in metres
    float x = s.o.x, y = s.o.y, W = oudW(y); float g = std::sin((x + .004f * fbm({x * 20, y * 5, 1}, 2)) * 900) * .5f + .5f; V3 c = mix(hex(0xe2a457), hex(0xf2c47c), .35f + .3f * g + .5f * (fbm({x * 40, y * 5, 3}, 3) - .5f)); float ed = std::max(0.f, W - std::fabs(x)); ed = std::min(ed, y * 1.4f + .002f);
    c = mix(c, c * V3{.70f, .42f, .26f}, smooth(.055f, .0f, ed)); if (ed < .0095f) c = std::fmod(y * 1.0f + 10, .012f) < .006f ? hex(0xf4e4c0) : hex(0x3a1a16); if (ed < .0035f) c = hex(0x4a2018);
    auto rose = [&](float cx, float cy, float R0, int n) { float dx = x - cx, dy = y - cy, r = std::hypot(dx, dy) / R0, a = std::atan2(dy, dx); if (r > 1.22f) return; if (r > 1) { c = r > 1.17f || r < 1.05f ? hex(0x33150f) : (std::fmod((a + PI) * n * 2 / PI, 1.f) < .5f ? hex(0xf2dfb6) : hex(0xa04826)); return; }
        float lace = 1; float p = PI / n; float b = std::fabs(std::fmod(a + 10 * PI + p, 2 * p) - p); lace = std::min(lace, std::fabs(r - .93f) - .05f); lace = std::min(lace, std::fabs(r - .52f) - .035f); lace = std::min(lace, std::fabs(r * std::cos(b) - .72f) - .035f); lace = std::min(lace, std::fabs(r * std::cos(p - b) - .78f) - .03f); lace = std::min(lace, std::fabs(r * std::sin(b) - .13f) - .028f); lace = std::min(lace, r - .13f); lace = std::min(lace, std::fabs(r - .24f) - .03f);
        c = mix(hex(0x1c0a10), hex(0xb8743a), smooth(.02f, -.02f, lace)); };
    rose(0, .285f, .052f, 8); V3 big = c; rose(-.062f, .214f, .0135f, 6); rose(.062f, .214f, .0135f, 6); if (y < .24f && std::fabs(x) > .04f) c = mix(big, c, .72f);
    float ry = (y - .100f) / .115f, rw = .034f * std::pow(std::max(0.f, std::sin(PI * clampf(.12f + .88f * ry))), .6f); if (ry > 0 && ry < 1 && std::fabs(x) < rw) { bool e = std::fabs(x) > rw - .0028f; c = e ? hex(0xc98a48) : c * V3{.74f, .58f, .48f}; }                 // the raqma, where the plectrum lands: a leaf of darker veneer
    s.alb = c; s.emi += c * sunOn(s.p, s.n) * .5f; gloss(s, .38f, 34, .30f, .55f); }
void shEbony(Surf& s) { s.alb = s.c * (.8f + .4f * fbm({s.o.x * 60, s.o.y * 6, s.o.z * 60}, 2)); s.emi += s.alb * sunOn(s.p, s.n); gloss(s, .5f, 26, .25f); }
void shString(Surf& s) { s.alb = hex(0xf0dcae); s.emi = warmLamp() * .06f + sunOn(s.p, {0, 0, 1}) * .3f; }
// ---- metals, ceramics, plastic
void shBrass(Surf& s) { V3 r = s.d - s.n * (2 * dot(s.d, s.n)); float e = .5f + .5f * r.y; s.alb = mix(hex(0xa9641f), hex(0xf4c353), smooth(.25f, .75f, e + .12f * (fbm(s.o * 30, 2) - .5f))); s.f0 = .16f; s.rough = .35f; gloss(s, 1.1f, 16, .2f, .7f); }
void shGlaze(Surf& s) { s.alb = s.c; gloss(s, .7f, 60, .2f, .8f); }
void shPlate(Surf& s) { float r = std::hypot(s.o.x, s.o.z), a = std::atan2(s.o.z, s.o.x); V3 c = hex(0xf6ead2); if (s.on.y > .1f) { float z = std::cos(a * 14); if (std::fabs(r - .105f) < .004f || std::fabs(r - .072f) < .0025f) c = hex(0x2d64a0); else if (r > .075f && r < .102f) c = std::fabs(r - .0885f) + .006f * z < .006f ? hex(0x2d64a0) : (std::fabs(r - .0885f) < .003f ? hex(0xe3a52e) : c); else if (r < .06f) { float st = r - .036f - .012f * std::cos(8 * a); if (st < 0) c = hex(0x3f8f7a); if (r < .02f) c = hex(0xe3a52e); } } s.alb = c; gloss(s, .6f, 50, .2f, .8f); }
void shVase(Surf& s) { float a = s.u * 2 * PI, y = s.o.y; V3 c = hex(0xf3e7cd); float z = std::cos(a * 9); if (std::fabs(y - .045f + .008f * z) < .0035f || std::fabs(y - .10f) < .003f || std::fabs(y - .022f) < .003f) c = hex(0x2d64a0); if (y < .016f) c = hex(0x2d64a0); if (std::hypot((std::fmod(a, 2 * PI / 9) - PI / 9) * .05f, y - .073f) < .008f) c = hex(0xe3a52e); s.alb = c; gloss(s, .7f, 50, .2f, .8f); }
void shEnamel(Surf& s) { s.alb = s.c; float a = std::atan2(s.o.z, s.o.x); float y = s.o.y; if (y > .03f && y < .062f) { float p = std::fmod(a + 7, .7f) - .35f; float r = std::hypot(p * .055f, y - .046f); if (r < .0125f - .003f * std::cos(5 * std::atan2(y - .046f, p * .055f))) s.alb = hex(0xfff1da); if (r < .004f) s.alb = hex(0xe8a62e); } s.f0 = .05f; s.rough = .25f; gloss(s, .9f, 45, .2f, .9f); }
void shDate(Surf& s) { s.alb = mix(hex(0x5c2413), hex(0xa85a24), fbm(s.o * 60, 2)) ; gloss(s, .6f, 14, .2f, .5f); }
void shBread(Surf& s) { float r = std::hypot(s.o.x, s.o.z), n = fbm(s.o * 26, 3); s.alb = mix(hex(0xf0c67e), hex(0xb8692a), smooth(.35f, .75f, n * .7f + .4f * (1 - r / .1f) * .9f)); if (vnoise(s.o * 85) > .74f) s.alb = hex(0xfbeecb); s.alb = mix(s.alb, hex(0x8a4a20), .5f * smooth(.62f, .7f, n)); }
void shSugar(Surf& s) { s.alb = hex(0xfffaf0); s.emi = warmLamp() * .05f; }
void shPlastic(Surf& s) { s.alb = s.c; gloss(s, .28f, 22, .3f, .5f); }
void shPaper(Surf& s) { s.alb = s.c; }
void shLeaf(Surf& s) { s.alb = s.c * (.75f + .45f * vnoise(s.o * 40)); gloss(s, .22f, 10, .3f); }
// ---- photograph: the three of them by the sea, painted as flat warm shapes
void shPhoto(Surf& s) {
    float x = s.o.x * 100, y = s.o.y * 100;                                                      // centimetres, origin at the centre, about 30 x 24
    V3 c = mix(hex(0xffd79a), hex(0xf39a63), smooth(-3, 12, y)); float sr = std::hypot(x - .2f, y - 6.0f); c = mix(c, hex(0xfff2c4), smooth(2.3f, 2.0f, sr)); c = mix(c, hex(0xffe3a6), .5f * smooth(5, 2, sr));
    if (y < -1.2f) c = mix(hex(0x4f8f98), hex(0xe9b277), clampf(.35f + .4f * std::exp(-std::fabs(x - .2f) * .35f) + .25f * std::sin(y * 7 + x * .2f))); if (y < -6.2f + .5f * std::sin(x * .5f)) c = hex(0xe7bd86);
    auto cap = [&](float ax, float ay, float bx, float by, float r0, float r1) { return sdCap({x, y, 0}, {ax, ay, 0}, {bx, by, 0}, r0, r1); };
    auto lay = [&](float d, uint32_t k) { V3 q = hex(k); c = mix(c, q, smooth(.09f, -.09f, d)); }; float rimx = smooth(-.6f, .9f, x - std::floor(0.f)); (void)rimx;
    const uint32_t skin = 0xb9704a, skinM = 0xc57f56;
    // father
    lay(smin(cap(-5.6f, 1.2f, -5.4f, -5, 2.35f, 2.1f), cap(-7.4f, 2.1f, -3.8f, 2.1f, 1.05f, 1.05f), 1.2f), 0x3d6d8e); lay(cap(-3.7f, 2.0f, -1.3f, -.9f, .85f, .62f), 0x3d6d8e); lay(cap(-1.2f, -1.0f, -.7f, -1.4f, .6f, .5f), skin); lay(sdBox({x + 5.5f, y + 9.6f, 0}, {2.0f, 4, 1}, .3f), 0x4a3b46); lay(cap(-5.6f, 3.4f, -5.6f, 4.6f, .75f, .75f), skin);
    lay(sdEll({x + 5.6f, y - 6.5f, 0}, {1.62f, 2.0f, 9}), skin); lay(std::max(sdEll({x + 5.65f, y - 6.95f, 0}, {1.82f, 2.0f, 9}), 7.0f - y - .25f * (x + 5.6f)), 0x2c1d20); lay(std::max(sdEll({x + 5.55f, y - 5.62f, 0}, {.60f, .20f, 9}), 0.f), 0x2c1d20);
    // mother
    lay(smin(cap(5.0f, .2f, 5.0f, -9, 2.05f, 3.0f), cap(3.5f, .9f, 6.4f, .9f, .95f, .95f), 1.2f), 0xb5485a); lay(cap(3.4f, .8f, 1.5f, -1.7f, .8f, .58f), 0xb5485a); lay(cap(1.4f, -1.8f, .9f, -2.1f, .55f, .45f), skinM);
    lay(smin(sdEll({x - 4.9f, y - 4.75f, 0}, {1.95f, 2.25f, 9}), cap(4.9f, 3.0f, 5.0f, 1.0f, 1.5f, 2.2f), 1.0f), 0xf0cf8a); lay(sdEll({x - 4.75f, y - 4.55f, 0}, {1.28f, 1.62f, 9}), skinM); lay(std::max(sdEll({x - 4.75f, y - 4.55f, 0}, {1.28f, 1.62f, 9}), 5.55f - y), 0xe0b468);
    // the boy between them
    lay(smin(cap(0, -3.7f, 0, -7.5f, 1.55f, 1.5f), cap(-1.15f, -3.2f, 1.15f, -3.2f, .75f, .75f), .8f), 0xf6ecd8); lay(cap(-1.4f, -3.4f, -2.0f, -6, .55f, .45f), 0xf6ecd8); lay(cap(1.4f, -3.4f, 2.0f, -6, .55f, .45f), 0xf6ecd8); lay(sdBox({x, y + 9.8f, 0}, {1.5f, 2.4f, 1}, .2f), 0xc4553c); lay(sdEll({x, y + .55f, 0}, {1.42f, 1.7f, 9}), skin); lay(std::max(sdEll({x - .05f, y + .1f, 0}, {1.66f, 1.75f, 9}), -.35f - y + .3f * x), 0x2c1d20);
    c = mix(c, hex(0xf6e6c6), smooth(.0f, .15f, std::max(std::fabs(x) - 14.1f, std::fabs(y) - 11.0f)));                                              // white print border
    float st = x * .8f + y; c = c * .93f + V3{1, .93f, .8f} * (.055f * smooth(1.2f, .9f, std::fabs(st - 9)) + .035f * smooth(.45f, .3f, std::fabs(st - 6.8f))); s.alb = c; s.emi = c * .03f; }
void shScreen(Surf& s) {                                                                          // no picture you could name: slow cool colour fields
    float t = World::now, x = s.o.x * 5, y = s.o.y * 5; float cut = std::floor(t * .55f), k = hashf(uint32_t(cut) * 31 + 5), a = fbm({x * .8f + k * 20 + t * .25f, y * 1.0f, cut}, 2), b = fbm({x * 1.1f - t * .2f, y * .8f + k * 9, cut + 4}, 2);
    V3 c = mix(V3{.10f, .26f, .52f}, V3{.42f, .78f, .95f}, smooth(.35f, .65f, a)); c = mix(c, V3{.75f, .62f, .85f}, .5f * smooth(.52f, .72f, b)); float fl = .86f + .14f * n2(t * 7, 1); float vg = 1 - .35f * smooth(.4f, 1.5f, x * x * .5f + y * y); s.alb = {.02f, .02f, .03f}; s.emi = c * (fl * vg * mixf(.75f, .62f, gDim)); gloss(s, .18f, 40, .3f, .6f); }
void shShade(Surf& s) {                                                                           // pleated cotton, glowing from inside
    float y = (s.o.y - LAMP.y + .025f) / .08f, pl = .5f + .5f * std::sin(s.u * 2 * PI * 44), hot = std::exp(-y * y * 1.8f); s.alb = hex(0xf5d9a8) * .7f; s.emi = mix(V3{1.f, .42f, .13f}, V3{1.f, .74f, .38f}, hot) * ((.75f + 1.15f * hot) * (.80f + .2f * pl) * mixf(1.f, .85f, gDim)); if (std::fabs(y) > .95f) s.emi = s.emi * .45f; }
void shBulb(Surf& s) { s.alb = {}; s.emi = V3{1.f, .82f, .5f} * 5; }
void shCurtain(Surf& s) {
    float x = s.u, y = s.o.y; float wv = n2(x * 60, y * 5) * .5f + .5f; V3 c = mix(hex(0xf0d9b4), hex(0xfaeccf), wv * .7f); float b = std::fmod(x * 9 + 20, 1.f); if (std::fabs(b - .5f) < .055f) c = hex(0xc4583c); if (std::fabs(std::fabs(b - .5f) - .11f) < .020f) c = hex(0x5b9a94);
    if (y < .30f && y > .16f) { c = hex(0xb4452f); if (std::fabs(y - .23f) + .05f * std::fabs(std::fmod(x * 34 + 10, 1.f) - .5f) < .036f) c = hex(0xfbe6b8); } s.alb = c * (.9f + .15f * n2(x * 90, y * 40));
    V3 glow = mix(V3{1.f, .60f, .42f} * .26f, V3{.10f, .22f, .62f} * .16f, gDim); s.emi = c * glow * (.6f + .6f * smooth(-.3f, .8f, s.n.x)); }
void shYard(Surf& s) {                                                                            // the courtyard beyond: painted dusk
    float y = s.o.y, x = s.o.x; V3 day = mix(hex(0xff9e62), hex(0x7f7fc4), smooth(.9f, 2.2f, y)); day = mix(day, hex(0xc9704f), .6f * smooth(1.05f, .7f, y)); V3 ngt = mix(hex(0x3a5fae), hex(0x182a63), smooth(.8f, 2.1f, y)); V3 c = mix(day, ngt, smooth(.1f, .9f, gDim));
    if (y < 1.74f + .02f * n2(x * 9, 1)) { c = mix(mix(hex(0xe08a5c), hex(0x9a5a68), smooth(1.2f, .1f, y)), mix(hex(0x33508f), hex(0x1a2856), smooth(1.2f, .1f, y)), smooth(.1f, .9f, gDim)); c = c * (.85f + .3f * fbm({x * 4, y * 6, 2}, 3)); }
    else { float cx = x * .8f - y * .25f; float cl = fbm({cx * 1.6f, y * 5, 3}, 4); c = mix(c, mix(V3{1.f, .72f, .50f}, V3{.20f, .30f, .62f}, gDim), .75f * smooth(.52f, .60f, cl)); if (gDim > .3f) { int ix = int(std::floor(x * 14)), iy = int(std::floor(y * 14)); if (hash3(ix, iy, 1) > .82f) c += V3{.8f, .85f, 1.f} * (smooth(.012f, .003f, std::hypot(x - (ix + .2f + .6f * hash3(ix, iy, 2)) / 14, y - (iy + .5f) / 14)) * smooth(.3f, 1, gDim)); } }
    { float ax = std::fabs(x + 2.46f), ay = y - 1.52f, d = std::max(ax - .085f, ay > 0 ? std::hypot(ax, ay) - .085f : 0.f); if (y > 1.34f && y < 1.65f) { V3 win = mix(hex(0xffd98a), hex(0xffb75a), gDim); if (ax < .008f || std::fabs(y - 1.50f) < .007f) win = hex(0x3a5f86) * .5f; c = mix(c, hex(0x3f7fa8) * mixf(.8f, .35f, gDim), smooth(.030f, .024f, d)); c = mix(c, win * mixf(1.1f, 2.0f, gDim), smooth(.004f, -.004f, d)); } }
    s.alb = {.02f, .02f, .02f}; s.emi = c * mixf(.85f, .42f, gDim); }
void shYardLeaf(Surf& s) { float k = .5f + .5f * s.n.y; s.alb = s.c * .5f; s.emi = s.c * mix(mix(V3{.26f, .17f, .30f}, V3{.95f, .62f, .52f}, k), mix(V3{.03f, .07f, .20f}, V3{.14f, .28f, .62f}, k), gDim); }
void shLace(Surf& s) { s.alb = hex(0xfff6e4); s.emi = hex(0xfff0d8) * .03f; }
void shCabTop(Surf& s) { woodBase(s, {s.o.z, s.o.x, s.o.y}, 130); if (s.on.y > .7f && s.prm && s.prm[0] > .5f) { float d = sdBox({s.o.x - TVP.x, s.o.z - TVP.z, 0}, {.27f, .10f, 1}, .01f); s.alb = mix(s.alb, hex(0xd9c3a0), .5f * smooth(-.003f, .003f, d) * (.7f + .5f * n2(s.o.x * 30, s.o.z * 30))); s.alb = mix(s.alb, hex(0xf0dcb8), .7f * smooth(.012f, .002f, std::fabs(d - .004f))); } gloss(s, .2f, 30, .35f); }
void shBaseTile(Surf& s) { float x = std::fabs(s.on.z) > .5f ? s.o.x : s.o.z, t = x / .2f; int i = int(std::floor(t)); float f = t - i, g = std::min(f, 1 - f); s.alb = mix(hex(0x9c5a44), hex(0xb8705a), hashf(uint32_t(i) + 50)) * mixf(.6f, 1, smooth(.008f, .02f, g)); gloss(s, .12f, 20, .4f); }

// ============================================================ pieces
V3 wallP(float x, float y) { return {x, y, .010f * (fbm({x * 1.6f, y * 1.6f, 4}, 3) - .5f) + .005f * (n2(x * 7, y * 7, 2) - .5f)}; }
void shell(World& w, const RoomOpts& o) {
    std::vector<float> prm{o.oud ? 0.f : 1.f, o.tv ? 0.f : 1.f}; auto piece = [&](float x0, float x1, float y0, float y1) { int nx = std::max(4, int((x1 - x0) / .03f)), ny = std::max(4, int((y1 - y0) / .03f)); Mesh m = grid(nx, ny, [=](float u, float v) { return wallP(mixf(x0, x1, u), mixf(y0, y1, v)); }); put(w, m, shWall); w.fixed.back().prm = prm; };
    piece(-2.44f, DX0, 0, 2.7f); piece(DX0, DX1, DH, 2.7f); piece(DX1, 2.44f, 0, 2.7f);
    Mesh l = grid(90, 60, [](float u, float v) { V3 q = wallP(u * 3.8f + 20, v * 2.7f); return V3{-2.4f + q.z, v * 2.7f, 3.84f * (1 - u) - .04f}; }); put(w, l, shWall);
    Mesh r = grid(90, 60, [](float u, float v) { V3 q = wallP(u * 3.8f + 40, v * 2.7f); return V3{2.4f - q.z, v * 2.7f, 3.84f * u - .04f}; }); put(w, r, shWall);
    put(w, box({-2.5f, 2.7f, -.1f}, {2.5f, 2.8f, 3.9f}), shCeil); put(w, box({-2.6f, -.1f, -1.6f}, {2.6f, 0, 3.9f}), shFloor);
    // the wall behind the camera is only there for light: it holds the window that throws the evening (or the moon) onto the oud
    const float X0 = WX0, X1 = WX1, Y0 = WY0, Y1 = WY1, Z = WZ; auto f = [&](float a, float b, float c, float d) { put(w, box({a, b, Z}, {c, d, Z + .06f}), shCeil, {1, 1, 1}, 0, {}, SHADOW | GI); };
    f(-2.5f, -.1f, X0, 2.8f); f(X1, -.1f, 2.5f, 2.8f); f(X0, -.1f, X1, Y0); f(X0, Y1, X1, 2.8f); f((X0 + X1) / 2 - .02f, Y0, (X0 + X1) / 2 + .02f, Y1); f(X0, Y0 + .26f, X1, Y0 + .295f); f(X0, Y0 + .53f, X1, Y0 + .565f);
    for (auto& e : {std::array<float, 2>{-2.4f, DX0 - .06f}, {DX1 + .06f, 2.4f}}) put(w, box({e[0], 0, 0}, {e[1], .085f, .018f}, .004f), shBaseTile, {1, 1, 1}, 1.2f);
    put(w, box({-2.4f, 0, 0}, {-2.382f, .085f, 3.8f}, .004f), shBaseTile); put(w, box({2.382f, 0, 0}, {2.4f, .085f, 3.8f}, .004f), shBaseTile);
}
void rug(World& w) {
    const float HX = 1.40f, HZ = .82f; Mesh m = grid(150, 90, [=](float u, float v) { float x = (2 * u - 1) * HX, z = 1.5f - (2 * v - 1) * HZ; float e = std::min(HX - std::fabs(x), HZ - std::fabs(z - 1.5f)); float side = .012f * (n2(x * 3, z * 3, 2) - .5f); float h = .013f * smooth(-.002f, .012f, e) + .012f * std::max(0.f, fbm({x * 2.2f, z * 2.2f, 5}, 2) - .42f) * smooth(0, .15f, e) + .020f * std::exp(-std::pow((z - 2.02f - .10f * std::sin(x * 2.1f)) / .035f, 2.f)) * smooth(.1f, .9f, x) * smooth(0, .12f, e);
        return V3{x + side * (std::fabs(x) > HX - .1f), h, z + side}; }); put(w, m, shRug); Mesh fr; for (int s = -1; s <= 1; s += 2) for (int i = 0; i < 82; i++) { float z = 1.5f - HZ + .01f + i * (2 * HZ - .02f) / 81, a = hashf(i * 7 + s), b = hashf(i * 13 + s + 90); fr.append(tube({{s * (HX - .01f), .008f, z}, {s * (HX + .028f), .010f, z + .004f * (a - .5f)}, {s * (HX + .062f + .02f * a), .004f, z + .022f * (b - .5f)}}, {.0035f, .004f, .0022f}, 5)); } put(w, fr, shWool, hex(0xefe0c0)); }
void banquette(World& w) {
    const float X0 = -1.36f, X1 = 1.52f; put(w, box({X0 + .03f, 0, .03f}, {X1 - .03f, .17f, .58f}, .012f), shWoodX, hex(0x8a4d30), 1.8f);
    for (int i = 0; i < 3; i++) { float a = mixf(X0, X1, i / 3.f) + .004f, b = mixf(X0, X1, (i + 1) / 3.f) - .004f; Mesh m = box({a, .165f, .02f}, {b, .335f, .63f}, .045f); for (auto& p : m.P) if (p.y > .25f) { float u = (p.x - a) / (b - a); p.y += .012f * std::sin(u * PI) + .006f * (n2(p.x * 9, p.z * 9) - .5f); } put(w, m, shStripe, {0, 0, 0}, 2.0f); }
    struct C { float x, wd, h, tilt; int k; }; const C c[] = {{-1.02f, .52f, .42f, .03f, 1}, {-.49f, .50f, .41f, -.02f, 2}, {.05f, .52f, .42f, .015f, 3}, {.57f, .50f, .41f, -.025f, 4}, {1.12f, .54f, .42f, .03f, 1}};
    for (int i = 0; i < 5; i++) { auto& q = c[i]; M4 x = T({q.x, .335f + q.h * .485f, .135f + .012f * (i & 1)}) * Rx(-.20f) * Rz(q.tilt); put(w, pillow(q.wd, q.h, .19f, 26, i * 3.f), shStripe, {float(q.k), 0, 0}, 2.0f, x); put(w, piping(q.wd, q.h, .0055f), shCloth, i & 1 ? hex(0xc8553c) : hex(0xf0dfbe), 0, x); }
    { M4 x = T({.33f, .455f, .33f}) * Ry(-.16f) * Rx(-.50f) * Rz(.32f); put(w, pillow(.33f, .33f, .14f, 22, 7), shCloth, hex(0xd98d2f), 2.0f, x); put(w, piping(.33f, .33f, .005f), shCloth, hex(0xf6e6c4), 0, x); }   // the little one that never stays put
    // floor cushions at the two seats, dented by use
    for (int s = 0; s < 2; s++) { V3 p = s ? SEAT_Y : SEAT_M; M4 x = T({p.x, .043f, p.z}) * Ry(s ? -.22f : .25f) * Rx(-PI / 2); Mesh m = pillow(.62f, .60f, .11f, 26, 4.f + s); for (auto& q : m.P) if (q.z > 0) q.z -= .024f * std::exp(-(q.x * q.x + q.y * q.y) * 22); m.smoothNormals(); m.rest(); put(w, m, shStripe, {s ? 4.f : 3.f, 0, 0}, 2.0f, x); put(w, piping(.62f, .60f, .006f), shCloth, hex(0xf0dfbe), 0, x); }
}
void oud(World& w) {
    M4 X = T({OUD.x, OUD.y, OUD.z}) * Rz(OUD_TILT); X = X * Rx(-.05f); auto P = [&](const Mesh& m, Shader sh, V3 c, float ink = 0) { put(w, m, sh, c, ink, X); };
    // y is sampled densely at the round bottom
    auto Y = [](float v) { v = clampf(v); return OB * (v < .3f ? .30f * v * v / .3f / .6f : mixf(.15f, 1, (v - .3f) / .7f)); };
    Mesh bowl = grid(60, 56, [&](float u, float v) { float y = Y(v), W = oudW(y), a = PI * (1 + u); return V3{W * std::cos(a), y, W * .93f * std::sin(a)}; }); for (auto& f : bowl.F) std::swap(f.b, f.c); bowl.smoothNormals(); 
    { V3 g = cross(bowl.P[bowl.F[3000].b] - bowl.P[bowl.F[3000].a], bowl.P[bowl.F[3000].c] - bowl.P[bowl.F[3000].a]); V3 c = bowl.P[bowl.F[3000].a] - V3{0, .2f, 0}; if (dot(g, c) < 0) { for (auto& f : bowl.F) std::swap(f.b, f.c); bowl.smoothNormals(); } } bowl.rest(); P(bowl, shBowl, {1, 1, 1}, 2.0f);
    P(grid(48, 56, [&](float u, float v) { float y = Y(v), W = oudW(y); return V3{(2 * u - 1) * W, y, .002f}; }), shFace, {1, 1, 1});
    std::vector<V3> rim; for (int i = 0; i <= 56; i++) { float y = Y(1 - i / 56.f); rim.push_back({-oudW(y), y, 0}); } for (int i = 1; i <= 56; i++) { float y = Y(i / 56.f); rim.push_back({oudW(y), y, 0}); } P(tube(rim, std::vector<float>(rim.size(), .0042f), 8, 1, {0, 0, 1}), shEbony, hex(0x5a2718), 1.6f);
    P(tube({{0, OB - .05f, -.022f}, {0, OB + .02f, -.016f}, {0, OB + ON, -.012f}}, {.030f, .026f, .021f}, 16, .8f, {0, 0, 1}), shEbony, hex(0x7a3820), 1.6f);
    P(box({-.0225f, .345f, .002f}, {.0225f, OB + ON, .008f}, .002f), shEbony, hex(0x2b1a20), 1.0f); P(box({-.022f, OB + ON - .003f, .004f}, {.022f, OB + ON + .005f, .013f}, .002f), shPlastic, hex(0xf6ead0));
    for (int i = 0; i < 3; i++) { float y = .37f + i * .055f; P(ball({0, y, .0075f}, {.0035f, .007f, .0016f}, 10), shPlastic, hex(0xf2dfb6)); }
    P(box({-.070f, .079f, .002f}, {.070f, .091f, .011f}, .004f), shEbony, hex(0xab7440), .5f);                                                                                         // bridge
    { Mesh st; for (int k = 0; k < 6; k++) for (int j = 0; j < (k ? 2 : 1); j++) { float a = -.040f + k * .016f + j * .0042f, b = -.0175f + k * .0068f + j * .0024f; st.append(tube({{a, .085f, .0125f}, {mixf(a, b, .5f), .40f, .0135f}, {b, OB + ON, .0145f}}, {.0008f, .0008f, .0008f}, 5)); } P(st, shString, {1, 1, 1}); }
    // bent-back pegbox with its pegs
    M4 pb = T({0, OB + ON, -.006f}) * Rx(-.92f); Mesh a = box({-.022f, 0, -.012f}, {.022f, .185f, .012f}, .004f); for (auto& p : a.P) p.x *= mixf(1, .60f, p.y / .185f); { Mesh q; q.append(a, pb); q.rest(); P(q, shEbony, hex(0x7a3820), 1.6f); } { Mesh q; q.append(ball({0, .192f, 0}, {.016f, .016f, .013f}, 16), pb); P(q, shEbony, hex(0x4a2018), 1.4f); }
    for (int i = 0; i < 6; i++) for (int s = -1; s <= 1; s += 2) { float y = .026f + i * .026f + (s > 0) * .010f, xx = .022f * mixf(1, .6f, y / .185f); Mesh g = tube({{s * (xx - .004f), y, 0}, {s * (xx + .016f), y, 0}, {s * (xx + .021f), y, 0}, {s * (xx + .036f), y, 0}, {s * (xx + .040f), y, 0}}, {.0030f, .0036f, .0055f, .0092f, .0060f}, 10, .55f), q; q.append(g, pb); P(q, shEbony, hex(0x33171a), .9f); }
    // cord and nail
    V3 nail{OUD.x - .085f, 1.975f, .0f}; V3 nk = X.pt({0, OB + ON - .01f, -.03f}); put(w, rope({nk + V3{-.026f, 0, 0}, mix(nk, nail, .55f) + V3{-.024f, 0, -.02f}, nail + V3{-.004f, .003f, .022f}, mix(nk, nail, .55f) + V3{.022f, 0, -.02f}, nk + V3{.026f, 0, 0}}, .0028f, 6, 8), shCloth, hex(0xc23f2f));
}
void nail(World& w) { put(w, tube({{OUD.x - .085f, 1.972f, -.01f}, {OUD.x - .085f, 1.976f, .026f}, {OUD.x - .085f, 1.976f, .030f}}, {.0032f, .0032f, .0065f}, 10), shPlastic, hex(0x54485a), 1.0f); }
void photo(World& w) {
    M4 X = T({.08f, 1.55f, .026f}) * Rz(-.022f) * Rx(.035f); const float A = .345f / 2, B = .285f / 2, F = .030f; put(w, box({-A, -B, -.012f}, {A, B, 0}), shPaper, hex(0xf4e2c0), 0, X);
    put(w, grid(2, 2, [=](float u, float v) { return V3{(2 * u - 1) * .150f, (2 * v - 1) * .120f, .002f}; }), shPhoto, {1, 1, 1}, 0, X); V3 c = hex(0x9a5a2c);
    for (int s = -1; s <= 1; s += 2) { put(w, box({-A - F, s > 0 ? B : -B - F, -.014f}, {A + F, s > 0 ? B + F : -B, .016f}, .007f), shWoodX, c, 1.8f, X); put(w, box({s > 0 ? A : -A - F, -B - F, -.014f}, {s > 0 ? A + F : -A, B + F, .016f}, .007f), shWood, c, 1.8f, X); put(w, box({-A, s * B - .004f, -.004f}, {A, s * B + .004f, .017f}, .002f), shBrass, {1, 1, 1}, 0, X); put(w, box({s * A - .004f, -B, -.004f}, {s * A + .004f, B, .017f}, .002f), shBrass, {1, 1, 1}, 0, X); }
}
Mesh lace(const std::function<V3(float, float)>& f, const std::function<bool(float, float)>& solid, int nx, int ny) { Mesh g = grid(nx, ny, f), m = g; m.F.clear(); for (int j = 0; j < ny; j++) for (int i = 0; i < nx; i++) if (solid((i + .5f) / nx, (j + .5f) / ny)) for (int k = 0; k < 2; k++) m.F.push_back(g.F[(j * nx + i) * 2 + k]); return m; }
void tvCorner(World& w, const RoomOpts& o) {
    V3 wd = hex(0xb8733f); put(w, box({CAB_X0 - .015f, CAB_H - .03f, .03f}, {CAB_X1 + .015f, CAB_H, CAB_Z + .02f}, .008f), shCabTop, wd, 1.8f); w.fixed.back().prm = {o.tv ? 0.f : 1.f}; put(w, box({CAB_X0, .07f, .035f}, {CAB_X1, CAB_H - .028f, CAB_Z}, .006f), shWood, wd * .85f, 1.8f);
    for (int s = 0; s < 2; s++) { float a = mixf(CAB_X0 + .02f, CAB_X1 - .02f, s * .5f) + .004f, b = a + (CAB_X1 - CAB_X0 - .04f) / 2 - .008f; put(w, box({a, .095f, CAB_Z - .004f}, {b, .45f, CAB_Z + .012f}, .005f), shWood, wd, 1.5f); put(w, box({a + .045f, .14f, CAB_Z + .008f}, {b - .045f, .405f, CAB_Z + .018f}, .006f), shWood, wd * 1.12f, 1.0f); put(w, ball({s ? a + .022f : b - .022f, .28f, CAB_Z + .022f}, {.011f, .011f, .011f}, 14), shBrass, {1, 1, 1}, 1.2f); }
    for (float x : {CAB_X0 + .04f, CAB_X1 - .04f}) for (float z : {.07f, CAB_Z - .04f}) put(w, tube({{x, .075f, z}, {x, 0, z}}, {.022f, .014f}, 12), shWood, wd * .7f, 1.2f);
    // doily: lies on the top, falls over the front edge
    const float R0 = .27f; auto f = [=](float u, float v) { float x = (2 * u - 1) * R0, r = v * .40f; float zf = CAB_Z + .025f; float top = zf - .20f; float z = top + std::min(r, .20f), y = CAB_H + .0025f; if (r > .20f) { y -= r - .20f; z = zf + .004f + .004f * std::sin(x * 60) * (r - .2f) * 6; } return V3{TVP.x - .02f + x, y, z}; };
    auto solid = [=](float u, float v) { float x = (2 * u - 1) * R0, r = v * .40f, hang = r - .20f; float sc = std::fabs(std::sin(x * PI / .054f)); float lim = (.115f + .022f * sc) * std::sqrt(std::max(0.f, 1 - std::pow(std::fabs(x) / R0, 3.f))); if (hang > lim) return false; if (hang > lim - .007f) return true; if (hang < .012f) return true; float a = std::fmod(x + 5, .054f) - .027f, b = std::fmod(hang + .0f, .054f) - .030f; float q = std::hypot(a, b), th = std::atan2(b, a); if (std::fabs(q - .021f) < .0032f) return true; if (q < .017f && std::fabs(std::sin(3 * th)) > .72f - q * 8) return true; return std::fabs(std::fmod(x * 1.0f + hang + 5, .027f) - .0135f) < .0022f || std::fabs(std::fmod(x - hang + 5, .027f) - .0135f) < .0022f; };
    { Mesh m = lace(f, solid, 270, 200); for (auto& t : m.F) if (dot(cross(m.P[t.b] - m.P[t.a], m.P[t.c] - m.P[t.a]), V3{0, 1, 1}) < 0) std::swap(t.b, t.c); for (auto& n : m.N) if (dot(n, V3{0, 1, 1}) < 0) n = -n; put(w, m, shLace); }
    if (o.tv) { M4 X = T({TVP.x, CAB_H + .235f, TVP.z}) * Ry(-.14f) * Rx(-.04f); V3 k = hex(0x33303f); put(w, box({-.285f, -.180f, -.03f}, {.285f, .175f, .012f}, .012f), shPlastic, k, 2.0f, X); put(w, box({-.20f, -.12f, -.075f}, {.20f, .13f, -.02f}, .02f), shPlastic, k, 1.4f, X); 
        put(w, grid(30, 2, [](float u, float v) { return V3{(2 * u - 1) * .262f, -.143f + v * .295f, .0125f}; }), shScreen, {1, 1, 1}, 0, X, CAM | SHADOW); put(w, box({-.262f, -.176f, .006f}, {.262f, -.150f, .0150f}, .003f), shPlastic, hex(0x4b4658), 0, X); put(w, ball({.235f, -.163f, .0155f}, {.004f, .004f, .002f}, 10), shBulb, {1, 1, 1}, 0, X);
        M4 B0 = T({TVP.x, CAB_H, TVP.z}) * Ry(-.14f); put(w, box({-.03f, .008f, -.02f}, {.03f, .075f, .005f}, .006f), shPlastic, k, 1.4f, B0); put(w, box({-.125f, .003f, -.075f}, {.125f, .015f, .075f}, .005f), shPlastic, k, 1.6f, B0); }
    // socket on the wall and the cable: into the TV, or hanging with nothing to feed
    float sx = 1.60f, sy = .80f; put(w, box({sx - .035f, sy - .035f, 0}, {sx + .035f, sy + .035f, .016f}, .005f), shPlastic, hex(0xf3e6cb), 1.4f); for (int s = -1; s <= 1; s += 2) put(w, ball({sx + s * .009f, sy, .0155f}, {.0035f, .0035f, .002f}, 8), shPlastic, hex(0x4a3840));
    put(w, box({sx - .014f, sy - .016f, .014f}, {sx + .014f, sy + .016f, .042f}, .006f), shPlastic, hex(0x3a3444), 1.2f);
    if (o.tv) put(w, rope({{sx, sy - .01f, .040f}, {sx + .02f, sy - .13f, .050f}, {sx + .10f, .56f, .055f}, {1.80f, .53f, .09f}, {1.88f, .62f, .15f}}, .0035f, 7), shPlastic, hex(0x3a3444));
    else { put(w, rope({{sx, sy - .01f, .040f}, {sx + .015f, sy - .12f, .060f}, {sx + .07f, .60f, .075f}, {1.74f, .515f, .16f}, {1.86f, .5055f, .27f}, {2.02f, .5055f, .24f}, {2.10f, .5055f, .32f}, {2.03f, .5055f, .385f}, {1.93f, .5055f, .345f}}, .0038f, 7), shPlastic, hex(0x3a3444), 1.0f); put(w, box({-.012f, -.008f, -.02f}, {.012f, .008f, .02f}, .004f), shPlastic, hex(0x3a3444), 1.2f, T({1.915f, .511f, .335f}) * Ry(1.0f)); }
    // a plastic rose in a Nabeul vase
    V3 v{CAB_X0 + .065f, CAB_H, .335f}; put(w, lathe({{0, 0}, {.026f, 0}, {.030f, .006f}, {.036f, .040f}, {.040f, .070f}, {.030f, .102f}, {.018f, .120f}, {.021f, .134f}, {.017f, .134f}, {.012f, .118f}, {0, .110f}}, 32), shVase, {1, 1, 1}, 1.6f, T(v));
    const V3 st[3] = {{-.018f, .115f, .02f}, {.035f, .085f, .012f}, {-.045f, .060f, -.01f}}; const V3 cl[3] = {hex(0xe0484a), hex(0xf08a6a), hex(0xf3b04a)};
    for (int i = 0; i < 3; i++) { V3 a = v + V3{0, .12f, 0}, b = a + st[i]; put(w, rope({a, a + st[i] * .5f + V3{st[i].x * -.2f, .01f, 0}, b}, .0022f, 6), shLeaf, hex(0x3f8a4c)); V3 up = norm(st[i] + V3{0, .02f, .06f}); M4 fr = frameTo(b, up); Mesh fl; for (int l = 0; l < 3; l++) for (int p = 0; p < 6 - l; p++) { float an = 2 * PI * (p + l * .5f) / (6 - l), op = 1.05f - l * .42f, sz = .024f - l * .005f; fl.append(ball({0, 1, 0}, {.62f, 1.0f, .24f}, 12), Ry(an) * T({0, 0, .003f}) * Rx(op) * S({sz * .8f, sz * .62f, sz * .5f})); } put(w, fl, shLeaf, cl[i] * 1.05f, .8f, fr); for (int l = 0; l < 2; l++) put(w, ball({0, 0, 0}, {.007f, .022f, .002f}, 10), shLeaf, hex(0x4f9a55), 0, T(a + st[i] * (.35f + .25f * l) + V3{l ? .013f : -.013f, .006f, .004f}) * Rz(l ? -.9f : .9f)); }
}
void doorway(World& w) {
    for (float x : {DX0, DX1}) { float s = x == DX0 ? -1 : 1; put(w, box({std::min(x, x + s * .065f), 0, -.02f}, {std::max(x, x + s * .065f), DH + .065f, .028f}, .007f), shBlueWood, {1, 1, 1}, 1.8f); put(w, box({std::min(x, x + s * .1f), 0, -.24f}, {std::max(x, x + s * .1f), DH, .0f}), shBlueWood); }
    put(w, box({DX0 - .065f, DH, -.02f}, {DX1 + .065f, DH + .065f, .030f}, .007f), shBlueWood, {1, 1, 1}, 1.8f); put(w, box({DX0, DH, -.24f}, {DX1, DH + .1f, 0}), shBlueWood);
    put(w, grid(2, 2, [](float u, float v) { return V3{mixf(-3.6f, .2f, u), v * 2.8f, -1.5f}; }), shYard); put(w, box({-3.6f, -.12f, -1.6f}, {-2.4f, 0, -.05f}), shFloor);
    // courtyard geranium
    V3 pc{-2.10f, .60f, -.80f}; put(w, box({-3.0f, 0, -1.0f}, {-1.2f, .60f, -.62f}, .02f), shYardLeaf, hex(0xc09c88)); put(w, lathe({{0, 0}, {.10f, 0}, {.135f, .20f}, {.150f, .205f}, {.150f, .24f}, {.13f, .24f}, {.12f, .20f}, {0, .20f}}, 28), shYardLeaf, hex(0xc4623e), 2.0f, T(pc)); Mesh lv, fl, sm; for (int i = 0; i < 9; i++) { float a = i * 2.4f, h = .30f + .30f * hashf(i + 70), rr = .06f + .13f * hashf(i + 31); V3 q{rr * std::cos(a), .22f + h, rr * std::sin(a)}; sm.append(rope({{0, .2f, 0}, {q.x * .35f, .2f + h * .55f, q.z * .35f}, q}, .005f, 6)); bool bloom = i % 2 == 0;
        for (int k = 0; k < 17; k++) { V3 d = norm(V3{hashf(i * 50 + k) - .5f, .75f * (hashf(i * 50 + k + 17) - .25f), hashf(i * 50 + k + 33) - .5f}); V3 c = mix(V3{0, .24f, 0}, q, .35f + .65f * hashf(i * 31 + k)) + d * .055f; lv.append(ball({0, 0, .022f}, {.026f, .004f, .024f}, 12), frameTo(c, norm(d + V3{0, .7f, .5f})) * Ry(k * 2.1f)); }
        if (bloom) for (int k = 0; k < 14; k++) { V3 d = norm(V3{hashf(i * 90 + k) - .5f, hashf(i * 90 + k + 14) - .3f, hashf(i * 90 + k + 28) - .5f}); fl.append(ball(q + V3{0, .055f, 0} + d * .026f, {.012f, .011f, .012f}, 10)); } }
    put(w, sm, shYardLeaf, hex(0x5a7a44), 0, T(pc)); put(w, lv, shYardLeaf, hex(0x3f8a56), 1.0f, T(pc)); put(w, fl, shYardLeaf, hex(0xe8464a), 1.0f, T(pc));
    // curtain: hangs from a rod, tied back to the left
    auto XR = [](float y) { float t = smooth(1.93f, .98f, y), b = smooth(.95f, .05f, y); return mixf(-1.47f, -1.98f, std::pow(t, 1.5f)) + .12f * b; };
    Mesh c = grid(200, 90, [=](float u, float v) { float y = .035f + v * 1.93f; float xr = XR(y), xl = -2.262f + .02f * smooth(1.6f, 1.0f, y); float wd = xr - xl, comp = clampf(wd / .8f); float ph = u * 2 * PI * 8 + .7f * std::sin(u * 9) + .5f * std::sin(y * 2.3f); float a = mixf(.030f, .016f, comp) * (.55f + .45f * smooth(1.95f, 1.5f, y)); float sag = -.10f * std::sin(u * PI) * smooth(1.9f, 1.05f, y) * smooth(.8f, 1.05f, y) * 0; return V3{mixf(xl, xr, u) + .006f * std::cos(ph), y + sag, .078f + a * std::sin(ph) + .006f * std::sin(u * 40 + y * 3) + .02f * smooth(.9f, .1f, y)}; }); put(w, c, shCurtain, {1, 1, 1});
    put(w, rope({{-2.27f, 1.0f, .04f}, {-2.12f, .955f, .125f}, {-2.0f, .965f, .12f}, {-1.95f, .99f, .055f}}, .011f, 8), shCloth, hex(0xb4452f), 1.6f); put(w, rope({{-1.965f, .98f, .11f}, {-1.955f, .90f, .125f}, {-1.96f, .85f, .125f}}, .006f, 7), shCloth, hex(0xfbe6b8), 1.0f); put(w, tube({{-1.96f, .855f, .125f}, {-1.96f, .845f, .125f}, {-1.96f, .77f, .127f}}, {.008f, .015f, .021f}, 12), shCloth, hex(0xb4452f), 1.2f);
    put(w, tube({{-2.33f, 1.975f, .075f}, {-1.37f, 1.972f, .075f}}, {.010f, .010f}, 12), shBrass, {1, 1, 1}, 1.4f); for (float x : {-2.33f, -1.37f}) put(w, ball({x, 1.973f, .075f}, {.021f, .021f, .021f}, 16), shBrass, {1, 1, 1}, 1.4f); for (int i = 0; i < 9; i++) put(w, torus(.017f, .0025f, 20, 6), shBrass, {1, 1, 1}, 0, T({-2.24f + i * .094f, 1.966f, .075f}) * Rz(PI / 2 + .15f * (hashf(i) - .5f)));
    // slippers left at the door
    for (int i = 0; i < 2; i++) { M4 X = T({-1.60f + i * .125f, 0, .30f + i * .05f}) * Ry(.35f - i * .75f + PI); Mesh so = ball({0, .009f, 0}, {.043f, .011f, .125f}, 24); put(w, so, shCloth, hex(0x8a4a2c), 1.4f, X); Mesh up = sdfMesh([](V3 p) { float d = sdEll(p - V3{0, .012f, .055f}, {.044f, .045f, .075f}); d = std::fabs(d + .003f) - .003f; d = smax(d, -(p.z - .004f), .006f); return smax(d, -p.y + .008f, .004f); }, {-.06f, 0, -.02f}, {.06f, .07f, .14f}, .0035f); put(w, up, shCloth, hex(0xe0a23a), 1.4f, X); }
}
void switchAndCable(World& w) {
    float x = -1.345f, y = 1.24f; put(w, box({x - .036f, y - .050f, 0}, {x + .036f, y + .050f, .017f}, .006f), shPlastic, hex(0xf6ead0), 1.6f, T({x, y, 0}) * Rz(.03f) * T({-x, -y, 0})); put(w, box({x - .014f, y - .024f, .012f}, {x + .014f, y + .024f, .024f}, .004f), shPlastic, hex(0xe7d5b2), 1.0f, T({x, y, .003f}) * Rx(-.12f) * T({-x, -y, 0}));
    put(w, rope({{x, y + .045f, .010f}, {x + .004f, y + .25f, .010f}, {x - .005f, y + .50f, .012f}, {x + .003f, y + .75f, .010f}, {x, 2.42f, .010f}, {x + .05f, 2.52f, .011f}, {x + .6f, 2.535f, .011f}, {x + 1.6f, 2.52f, .012f}, {2.38f, 2.54f, .012f}}, .0042f, 7, 10), shPlastic, hex(0xe9d9ba), .9f); for (int i = 0; i < 4; i++) put(w, box({x - .010f, y + .14f + i * .2f, .002f}, {x + .010f, y + .150f + i * .2f, .0165f}, .002f), shPlastic, hex(0xd9c49c), .8f);
}
void table(World& w, const RoomOpts& o) {
    M4 X = T({TABLE.x, 0, TABLE.z}); const float H = TABLE_H; put(w, lathe({{0, H - .034f}, {.40f, H - .034f}, {.428f, H - .030f}, {.446f, H - .018f}, {.450f, H - .010f}, {.447f, H - .003f}, {.440f, H}, {.436f, H}, {.2f, H}, {0, H}}, 96), shTable, hex(0xa86c42), 2.0f, X);
    put(w, lathe({{.335f, H - .085f}, {.350f, H - .085f}, {.352f, H - .03f}, {.335f, H - .03f}}, 64), shWood, hex(0x8a5234), 1.6f, X); for (int i = 0; i < 4; i++) { float a = PI / 4 + i * PI / 2; V3 p{.325f * std::cos(a), 0, .325f * std::sin(a)}; put(w, lathe({{0, 0}, {.013f, 0}, {.017f, .012f}, {.015f, .035f}, {.024f, .055f}, {.018f, .075f}, {.022f, .13f}, {.027f, .18f}, {.019f, .205f}, {.027f, .225f}, {.027f, H - .034f}, {0, H - .034f}}, 20), shWood, hex(0x8a5234), 1.6f, X * T(p)); }
    M4 Y = T({TABLE.x, H, TABLE.z}); M4 tr = Y * T({.004f, 0, -.19f}); put(w, lathe({{0, .004f}, {.150f, .004f}, {.168f, .016f}, {.176f, .017f}, {.176f, .020f}, {.166f, .020f}, {.148f, .008f}, {0, .008f}}, 72), shBrass, {1, 1, 1}, 1.5f, tr);
    // enamel teapot
    M4 tp = tr * T({-.045f, .008f, -.01f}) * Ry(.5f); V3 en = hex(0x2f7f96); put(w, lathe({{0, 0}, {.044f, 0}, {.052f, .008f}, {.062f, .035f}, {.058f, .062f}, {.044f, .084f}, {.034f, .092f}, {.036f, .097f}, {.030f, .101f}, {.022f, .110f}, {.008f, .116f}, {0, .117f}}, 48), shEnamel, en, 1.6f, tp); put(w, ball({0, .124f, 0}, {.009f, .009f, .009f}, 14), shBrass, {1, 1, 1}, 1.2f, tp);
    { auto p = curve({{-.052f, .030f, 0}, {-.082f, .045f, 0}, {-.094f, .076f, 0}, {-.114f, .098f, 0}}, 6); std::vector<float> r; for (size_t i = 0; i < p.size(); i++) r.push_back(mixf(.016f, .0065f, std::pow(float(i) / (p.size() - 1), .6f))); put(w, tube(p, r, 12), shGlaze, en, 1.4f, tp); } put(w, rope({{.050f, .080f, 0}, {.082f, .092f, 0}, {.098f, .066f, 0}, {.084f, .034f, 0}, {.058f, .026f, 0}}, .0058f, 10), shGlaze, hex(0x26263a), 1.2f, tp);
    // sugar bowl with lumps
    M4 sb = tr * T({.085f, .008f, .035f}); put(w, lathe({{0, 0}, {.022f, 0}, {.024f, .005f}, {.038f, .022f}, {.042f, .042f}, {.0435f, .046f}, {.040f, .047f}, {.036f, .030f}, {0, .026f}}, 36), shVase, {1, 1, 1}, 1.4f, sb); for (int i = 0; i < 13; i++) { float a = i * 2.4f, r = .026f * std::sqrt(i / 13.f), s = .0075f; put(w, box({-s, -s, -s}, {s, s, s}, .0015f), shSugar, {1, 1, 1}, .7f, sb * T({r * std::cos(a), .040f + .014f * (1 - r / .026f) + .003f * hashf(i), r * std::sin(a)}) * R({hashf(i), 1, hashf(i + 9)}, a)); }
    // dates on a Nabeul plate
    M4 pl = Y * T({-.285f, 0, -.09f}); put(w, lathe({{0, 0}, {.055f, 0}, {.060f, .004f}, {.095f, .014f}, {.112f, .021f}, {.113f, .024f}, {.108f, .024f}, {.090f, .018f}, {.058f, .008f}, {0, .008f}}, 56), shPlate, {1, 1, 1}, 1.4f, pl);
    for (int i = 0; i < 17; i++) { int l = i < 10 ? 0 : i < 15 ? 1 : 2; float a = i * 2.4f + l, r = l == 0 ? .055f * std::sqrt((i + .6f) / 10.f) : l == 1 ? .028f : .008f; put(w, ball({0, 0, 0}, {.0195f, .0098f, .0105f}, 16), shDate, {1, 1, 1}, 1.0f, pl * T({r * std::cos(a), .018f + l * .014f, r * std::sin(a)}) * Ry(a * 1.7f + hashf(i)) * Rz(.25f * (hashf(i + 4) - .5f))); }
    // tabouna bread on a checked cloth
    M4 br = Y * T({.287f, 0, -.10f}); put(w, grid(30, 30, [](float u, float v) { float x = (u - .5f) * .25f, z = -(v - .5f) * .23f; return V3{x + .006f * std::sin(z * 40), .0022f + .003f * n2(x * 40, z * 40), z + .005f * std::sin(x * 35)}; }), [](Surf& s) { float a = std::fmod(s.u * 10 + 10, 1.f), b = std::fmod(s.v * 9 + 10, 1.f); s.alb = mix(hex(0xfaf0da), hex(0xc9473c), .45f * (a < .4f) + .45f * (b < .4f)); }, {1, 1, 1}, 0, br * Ry(.3f));
    auto loaf = [](V3 p) { float r = std::hypot(p.x, p.z); return sdEll(p - V3{0, .021f, 0}, {.088f, .024f + .004f * n2(p.x * 40, p.z * 40), .086f}) + .004f * std::exp(-r * r * 900) - .003f * n2(p.x * 25 + 5, p.z * 25); }; { Mesh m = sdfMesh([=](V3 p) { float d = loaf(p); V3 q = R({0, 1, 0}, -.5f).pt(p - V3{.02f, 0, .02f}); return smax(d, std::min(std::min(q.x, q.z), .05f), .006f); }, {-.11f, -.01f, -.11f}, {.11f, .06f, .11f}, .0045f); put(w, m, shBread, {1, 1, 1}, 1.3f, br); }
    (void)o;
}
void lamp(World& w) {
    M4 X = T({LAMP.x, 0, LAMP.z}); put(w, lathe({{0, .012f}, {.060f, .012f}, {.066f, .018f}, {.064f, .030f}, {.040f, .040f}, {.052f, .070f}, {.070f, .115f}, {.066f, .160f}, {.040f, .205f}, {.022f, .235f}, {.026f, .248f}, {.018f, .258f}, {0, .26f}}, 48), shVase, {1, 1, 1}, 1.6f, X); put(w, tube({{0, .25f, 0}, {0, .375f, 0}}, {.007f, .007f}, 10), shBrass, {1, 1, 1}, 0, X, CAM | GI); put(w, ball({0, LAMP.y - .01f, 0}, {.026f, .032f, .026f}, 18), shBulb, {1, 1, 1}, 0, X, CAM);
    Mesh s = lathe({{.156f, LAMP.y - .105f}, {.142f, LAMP.y - .065f}, {.129f, LAMP.y - .025f}, {.115f, LAMP.y + .015f}, {.102f, LAMP.y + .055f}}, 176); for (size_t i = 0; i < s.P.size(); i++) { float k = 1 + .016f * std::sin(s.U[i] * 2 * PI * 44); s.P[i].x *= k; s.P[i].z *= k; } s.rest(); put(w, s, shShade, {1, 1, 1}, 1.8f, X, CAM); for (float y : {-.105f, .055f}) put(w, torus(y < 0 ? .1565f : .1025f, .0045f, 60, 8), shCloth, hex(0xb4452f), 0, X * T({0, LAMP.y + y, 0}), CAM);
    // the lower rim keeps the floor right under the lamp from burning out
    put(w, lathe({{.020f, LAMP.y - .105f}, {.132f, LAMP.y - .105f}, {.132f, LAMP.y - .102f}, {.020f, LAMP.y - .102f}}, 40), shPaper, {1, 1, 1}, 0, X, SHADOW);
}
// ============================================================ tea
void shTea(Surf& s) { float h = clampf(s.o.y / .062f); V3 a = mix(hex(0x7c5c0e), hex(0xc99c24), h); float fr = 1 - std::fabs(dot(s.n, s.d)); s.alb = a * .6f; s.toon = true; s.shade = hex(0x9a8a3a); s.edge = .3f; V3 L = norm(LAMP - s.p); float thru = std::pow(clampf(.5f - .5f * dot(s.n, L)), 1.5f); s.emi = a * (.14f + .60f * thru + .28f * fr) * mixf(1, .7f, gDim); if (s.on.y > .7f) { s.alb = hex(0xc08a2a); s.emi = s.alb * .10f; } gloss(s, .8f, 90, .2f, .9f); }
void shGlassHi(Surf& s) { s.alb = {.3f, .3f, .3f}; s.emi = mix(V3{1.f, .86f, .66f}, V3{.75f, .82f, 1.f}, gDim * .4f) * (s.c.x * mixf(1, .75f, gDim)); gloss(s, .7f, 30, .3f, .8f); }
void shFroth(Surf& s) { s.alb = hex(0xf2dfa8); s.toon = true; s.shade = hex(0xc79a5a); s.emi = hex(0xf2dfa8) * .10f; gloss(s, .8f, 30, .2f); }
void shMint(Surf& s) { float m = std::fabs(s.u - .5f), v = std::fmod(s.v * 7 + m * 3, 1.f); s.alb = mix(hex(0x4fae4a), hex(0x2c8040), smooth(.0f, .5f, m)); if (m < .035f || v < .13f) s.alb = hex(0x9ad46a); s.toon = true; s.shade = hex(0x5a9a8a); s.rim = .6f; s.emi = s.alb * .06f; }
void shSteam(Surf& s) { s.alb = {}; s.emi = mix(V3{1.f, .86f, .72f}, V3{.62f, .56f, .65f}, gDim) * .37f; }
V3 roomSky(V3 d, float) { V3 a = mix(V3{.46f, .30f, .30f}, V3{.62f, .46f, .46f}, d.y * .5f + .5f), b = mix(V3{.045f, .08f, .22f}, V3{.07f, .13f, .36f}, d.y * .5f + .5f); return mix(a, b, smooth(0, 1, gDim)); }
void dyn(World& w, const Mesh& m, Shader sh, V3 c, float ink, const M4& x, int mask = ALL) { Mesh o; o.append(m, x); paint(o, c); o.sh = sh; o.ink = ink; o.mask = mask; w.moving.push_back(std::move(o)); }
}   // namespace

// ============================================================ contract
V3 roomLamp() { return LAMP; }
void teaGlass(World& w, V3 at, float steam) {
    M4 X = T(at); static const Mesh tea = lathe({{0, .007f}, {.0222f, .007f}, {.0232f, .009f}, {.0262f, .035f}, {.0285f, .061f}, {.0285f, .062f}, {0, .062f}}, 40);
    static const Mesh foot = lathe({{0, 0}, {.0228f, 0}, {.0240f, .0015f}, {.0238f, .0065f}, {0, .0068f}}, 40); static const Mesh lip = torus(.0318f, .00085f, 56, 8);
    static const Mesh hi = [] { Mesh m; auto strip = [&](float a, float da, float y0, float y1) { Mesh g = grid(4, 12, [=](float u, float v) { float y = mixf(y0, y1, v), r = mixf(.0243f, .0322f, y / .086f), e = std::sin(PI * clampf(v * .96f + .02f)); float t = a - (u - .5f) * da * std::pow(e, .4f); return V3{r * std::cos(t), y, r * std::sin(t)}; }); m.append(g); }; strip(1.95f, .26f, .012f, .080f); strip(1.62f, .07f, .016f, .076f); strip(.62f, .13f, .030f, .082f); return m; }();
    static const Mesh edge = [] { Mesh m; for (int i = 0; i < 2; i++) { std::vector<V3> p; std::vector<float> r; for (int j = 0; j <= 8; j++) { float y = .060f + .026f * j / 8, R0 = mixf(.0243f, .0318f, y / .086f); p.push_back({(i ? 1 : -1) * R0, y, 0}); r.push_back(.0007f); } m.append(tube(p, r, 6)); } return m; }();
    static const Mesh fro = [] { Mesh m; for (int i = 0; i < 46; i++) { float a = i * 2.39996f, q = i < 30 ? 1.f : .45f + .5f * hashf(i * 5), r = (.0255f - .0045f * hashf(i * 3 + 1)) * q, s = .0014f + .0022f * hashf(i * 7 + 2); m.append(ball({r * std::cos(a), .0625f + s * .2f, r * std::sin(a)}, {s, s * .8f, s}, 10)); } return m; }();
    static const Mesh leaf = grid(10, 16, [](float u, float v) { float x = 2 * u - 1, wd = .0105f * std::pow(std::sin(PI * std::pow(clampf(v, .002f, .998f), .8f)), .75f) * (1 + .06f * std::sin(v * 60)); return V3{x * wd, v * .034f, .0035f * x * x + .008f * v * v}; });
    dyn(w, tea, shTea, {1, 1, 1}, 0, X, CAM | GI | SHADOW); dyn(w, foot, shGlassHi, {.42f, 1, 1}, 0, X); dyn(w, lip, shGlassHi, {.55f, 1, 1}, .6f, X * T({0, .0855f, 0}), CAM); dyn(w, hi, shGlassHi, {.62f, 1, 1}, 0, X, CAM); dyn(w, edge, shGlassHi, {.45f, 1, 1}, .5f, X, CAM); dyn(w, fro, shFroth, {1, 1, 1}, 0, X, CAM);
    dyn(w, leaf, shMint, {1, 1, 1}, .8f, X * T({.004f, .056f, -.002f}) * Ry(.5f) * Rx(-.35f) * Rz(-.45f)); dyn(w, leaf, shMint, {1, 1, 1}, .8f, X * T({-.003f, .056f, .003f}) * Ry(-.6f) * Rx(-.75f) * Rz(.55f) * S({.85f, .85f, .85f}));
    if (steam < .01f) return;
    // steam: hair-thin strands, each narrower than a pixel, so together they read as a soft translucent veil
    Mesh st; float t = World::now; const int NS = 340, N = 16; uint32_t seed = uint32_t(int(at.x * 40 + 400) * 31); float o0 = seed % 97 * .13f;
    for (int i = 0; i < NS; i++) { bool k = i % 3 == 2; float g = (hashf(seed + i * 5) + hashf(seed + i * 5 + 1)) - 1; float y0 = hashf(seed + i * 5 + 4) * .05f, H = (k ? .13f : .20f) * (.55f + .55f * hashf(seed + i * 11)) * mixf(.6f, 1, steam); int k0 = int(st.P.size());
        for (int j = 0; j <= N; j++) { float v = float(j) / N, y = y0 + v * H, ph = y * (k ? 24.f : 19.f) - t * 1.7f + (k ? 2.6f : 0) + o0, am = .003f + y * .08f, tw = y * 13 - t * .9f + o0 + k; float cx = am * (std::sin(ph) + .35f * std::sin(ph * 2.1f + 1 + k)) + (k ? .010f : -.005f), wd = .013f + .085f * y;
            V3 p = at + V3{cx + g * wd * (.45f + .55f * std::fabs(std::cos(tw))) + .0010f * std::sin(y * 90 + i), .066f + y, g * wd * std::sin(tw)}; float hw = .000019f * (1 + 7 * y) * steam * std::sin(PI * clampf(std::pow(v, .8f), .01f, .99f)); st.add(p - V3{hw, 0, 0}, {0, 0, 1}); st.add(p + V3{hw, 0, 0}, {0, 0, 1}); }
        for (int j = 0; j < N; j++) st.quad(k0 + j * 2, k0 + j * 2 + 1, k0 + j * 2 + 3, k0 + j * 2 + 2); }
    st.sh = shSteam; st.mask = CAM; w.moving.push_back(std::move(st));
}
void buildRoom(World& w, const RoomOpts& o) {
    gDim = clampf(o.dim); gOud = o.oud; shell(w, o); rug(w); banquette(w); if (o.oud) oud(w); nail(w); photo(w); tvCorner(w, o); doorway(w); switchAndCable(w); table(w, o); lamp(w);
}
void lightRoom(World& w, const RoomOpts& o) {
    gDim = clampf(o.dim); float d = gDim; w.lights.clear(); w.sky = roomSky; w.skyLight = 1;
    const float r = .022f; float I = mixf(5.2f, 5.2f, d); Light l = bulb(LAMP, r, warmLamp() * (I / (PI * r * r))); l.key = true; w.lights.push_back(l);
    w.lights.push_back(rect({.1f, 2.60f, 1.45f}, {0, 1.15f, 0}, 1.7f, .30f, mix(V3{1.f, .80f, .68f} * 1.10f, V3{.15f, .33f, 1.f} * .90f, smooth(0, 1, d))));            // wash down the back wall
    w.lights.push_back(rect({-.3f, 2.35f, 3.6f}, {0, .7f, .6f}, 1.5f, .5f, mix(V3{1.f, .76f, .66f} * .95f, V3{.18f, .36f, 1.f} * .75f, smooth(0, 1, d))));
    w.lights.push_back(rect({-1.72f, 1.05f, .16f}, {-1.3f, .8f, 2}, .18f, .7f, mix(V3{1.f, .62f, .52f} * 1.2f, V3{.16f, .36f, 1.f} * 1.5f, d)));                             // dusk through the doorway
    if (o.tv) { float t = World::now, k = hashf(uint32_t(std::floor(t * .55f)) * 31 + 5), f = (.8f + .35f * k) * (.88f + .12f * n2(t * 7, 1)); w.lights.push_back(rect({TVP.x - .02f, CAB_H + .24f, TVP.z + .075f}, {TVP.x - .5f, CAB_H + .1f, TVP.z + 2}, .24f, .13f, V3{.30f, .62f, 1.f} * (f * mixf(1.6f, 1.9f, d)))); }
    // The sun patch itself is painted (sunOn). This light only draws the shaft in the air: the engine samples direct light from the first 16 lights,
    // so it sits at index 16, behind empty slots, where it costs no noise. A shot that adds its own light should insert it at the front.
    while (w.lights.size() < 16) { Light z = sun({0, -1, 0}, {}); z.key = false; w.lights.push_back(z); } Light s = sun(SUND, sunCol() * 18.f, .006f); s.key = false; s.vol = true; w.lights.push_back(s);
    Look k; k.expo = mixf(1.12f, 1.0f, d); k.haze = .020f; k.bloom = .5f; k.bloomAt = mixf(1.3f, 1.05f, d); k.diffusion = .13f; k.sat = 1.10f; k.contrast = 1.05f; k.vignette = mixf(.28f, .44f, d); k.lift = mix(V3{.012f, .005f, .016f}, V3{.004f, .010f, .040f}, d); w.look = k;
}
