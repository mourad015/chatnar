// SHADOW: the film. 40.0 s, 24 fps. His shadow always runs seven frames late.
#include "character.h"
#include "sets.h"
constexpr float LATE = 7 / 24.f; constexpr float DEG = PI / 180;
constexpr int BODY = CAM | GI | SELF;                                            // visible, shades itself, but its shadow on the world is played by someone else
static M4 place(V3 p, float yawDeg, float leanDeg = 0) { M4 m = Ry(yawDeg * DEG) * Rx(leanDeg * DEG); m.t = p; return m; }   // yaw 0 faces +Z, 90 faces +X
static float at(float t, float a, float b) { return ease((t - a) / (b - a)); }
static float blink(float t, float when) { float d = std::fabs(t - when); return smooth(.03f, .10f, d); }
static float tremble(float t, float hz, int s) { return vnoise({t * hz, float(s) * 7.3f, .5f}) * 2 - 1; }
static void breathe(Pose& p, float t, float amt = 1, float rate = .27f) { float b = std::sin(2 * PI * rate * t); p.rot[CHEST].x -= .018f * amt * b; p.rot[CLAV_L].z += .02f * amt * b; p.rot[CLAV_R].z -= .02f * amt * b; p.rot[NECK].x += .010f * amt * b; }
static CharOpts mk(int mask) { CharOpts o; o.mask = mask; return o; }
// emit, then transform the finished meshes (used to grow a shadow without upsetting the rig)
static void emitX(World& w, Who who, const Pose& p, const CharOpts& o, const M4& x) { static World tmp; tmp.moving.clear(); tmp.cam = w.cam; emit(tmp, who, p, {}, o); for (auto& m : tmp.moving) { for (auto& q : m.P) q = x.pt(q); w.moving.push_back(std::move(m)); } }
static M4 scaleAbout(V3 c, float s) { M4 m = S({s, s, s}); m.t = c - c * s; return m; }
static V3 project(V3 light, V3 onWall, float z) { return light + (onWall - light) * ((z - light.z) / (onWall.z - light.z)); }   // point in the plane z that shadows onWall
// harder or softer key light at equal brightness
static void crisp(World& w, float k) { for (auto& l : w.lights) if (l.key) { l.r *= k; if (l.ty == Light::RECT) l.u = l.u * k, l.v = l.v * k; if (l.ty != Light::SUN) l.e = l.e * (1 / (k * k)); } }
static void dimAll(World& w, float k) { for (auto& l : w.lights) if (!l.key) l.e = l.e * k; w.skyLight *= k; }
// place the palm (not the wrist) on a point
static void palmAt(Who who, Pose& p, int side, V3 want, float k) { if (k <= 0) return; V3 t0 = p.arm[side].target; Pose q = p; q.arm[side].target = want; for (int i = 0; i < 3; i++) q.arm[side].target += want - solve(who, q).palm[side]; p.arm[side].target = mix(t0, q.arm[side].target, k); }
Light hallLight(float power);                                                    // alley.cpp
static M4 palmTo(V3 palmDir, V3 fingers, int side) { V3 f = norm(fingers), y = -f, x = norm(palmDir - f * dot(palmDir, f)) * (side == L ? -1.f : 1.f); return {x, y, cross(x, y), {}}; }

// ------------------------------------------------------------------ 1  THE RULE
constexpr float S1_STOP = .55f, STEP = .52f;
static Pose walkIn(float t) {                                                    // his whole performance as a function of time, so the shadow can replay it late
    float per = 2 * STEP, v = walkLength(YASSINE) / per, tw = t < 2.6f ? t : 2.6f + .42f * (1 - std::pow(1 - clampf((t - 2.6f) / .5f), 2.f)) * .62f;
    float end = 2.6f + .42f * .62f, x = S1_STOP - v * (end - tw), ph = (tw - .55f) / per; ph -= std::floor(ph);
    Pose a = walk(YASSINE, place({x, 0, .64f}, 90), ph), b = stand(YASSINE, place({x, 0, .64f}, 90)); Pose p = lerpPose(a, b, at(t, 2.62f, 3.08f)); breathe(p, t);
    p.lookOn = true; p.look = mix(V3{x + 3, 1.62f, .95f}, V3{x + 2.2f, 2.15f, 2.6f}, at(t, 2.9f, 3.6f)); return p; }
static void s1set(World& w) { AlleyOpts o; o.opposite = false; o.bareWall = true; lightAlleyDay(w); buildAlley(w, o); crisp(w, .35f); dimAll(w, .82f); w.look.contrast *= 1.05f; }
static void s1(World& w, float t, float) {
    Face f; f.smile = .35f + .3f * at(t, 2.9f, 3.6f); f.open = blink(t, 1.7f) * blink(t, 3.25f); f.gx = .1f; f.gy = .15f * at(t, 2.9f, 3.5f); CharOpts o = mk(BODY); o.wind = .35f; emit(w, YASSINE, walkIn(t), f, o);
    float late = LATE * at(t, 1.3f, 2.4f); emit(w, YASSINE, walkIn(t - late), {}, mk(SHADOW));
    auto cx = [](float t) { return mixf(-1.05f, .95f, .5f * clampf(t / 3.1f) + .5f * ease(t / 3.1f)); };
    auto cam = [&](float t) { Camera c; c.p = {cx(t), 1.12f, 6.6f}; c.at = {cx(t), 1.03f, 0}; c.fov = 20.5f; c.focus = 5.96f; c.ap = .022f; return c; }; w.cam = cam(t); w.cam1 = cam(t + .5f / 24); w.blur = true; }

// ------------------------------------------------------------------ 2  HOME, 4  THE COST
static Camera roomCam(float k) { Camera c; c.p = {0, .80f, 3.45f - .22f * k}; c.at = {0, .93f, 0}; c.fov = 34; c.focus = 2.25f; c.ap = .012f; return c; }
static V3 glassY(float k) { return TABLE + V3{mixf(-.34f, -.17f, k), TABLE_H, .17f}; }
static Pose motherSits(float t) { Pose p = sitFloor(MOTHER, place(SEAT_M, 48), false); breathe(p, t); return p; }
static Pose sonSits(float t) { Pose p = sitFloor(YASSINE, place(SEAT_Y, -48), false); breathe(p, t + 1.3f); return p; }
static void s2set(World& w) { RoomOpts o; buildRoom(w, o); lightRoom(w, o); crisp(w, .4f); }
static void s2(World& w, float t, float) {
    w.cam = roomCam(ease(t / 3.f)); w.cam1 = roomCam(ease((t + .5f / 24) / 3.f)); w.blur = true;
    Pose m = motherSits(t), y = sonSits(t); V3 hm = solve(MOTHER, m).b[HEAD].t, hy = solve(YASSINE, y).b[HEAD].t;
    m.lookOn = y.lookOn = true; m.look = hy + V3{0, .06f, 0}; y.look = hm + V3{0, .05f, 0}; y.rot[SPINE].x += .06f * at(t, .3f, 1.4f); y.rot[HEAD].z += .07f * at(t, 1.0f, 1.8f); m.rot[HEAD].x += .05f * std::sin(t * 1.9f);
    float push = at(t, .5f, 1.35f), let = at(t, 1.5f, 2.2f), take = at(t, 1.2f, 1.9f), lift = at(t, 2.1f, 3.2f);
    V3 mine = TABLE + V3{-.36f, TABLE_H, .02f}, g = TABLE + V3{mixf(-.30f, -.15f, push), TABLE_H, .20f}, rest = SEAT_M + V3{.36f, .36f, .42f};   // mine: hers stays put
    m.rot[SPINE].x += .13f * push * (1 - let); m.arm[Rt].on = true; m.arm[Rt].target = rest; m.arm[Rt].pole = SEAT_M + V3{-.35f, .2f, .75f}; m.arm[Rt].useOrient = true; m.arm[Rt].orient = palmTo({.6f, -.25f, -.6f}, {.9f, -.2f, -.1f}, Rt); m.curl[Rt] = .38f; palmAt(MOTHER, m, Rt, g + V3{-.05f, .06f, .02f}, 1 - let);
    V3 his = mix(TABLE + V3{.24f, TABLE_H, .20f}, V3{.60f, .66f, 1.52f}, lift); Posed yq = solve(YASSINE, y); y.arm[L].on = take > 0; y.arm[L].target = yq.b[HAND_L].t; y.arm[L].pole = SEAT_Y + V3{.35f, .15f, .8f}; y.arm[L].useOrient = take > .1f; y.arm[L].orient = palmTo({-.55f, 0, -.8f}, {-.75f, .15f, .35f}, L); y.curl[L] = mixf(.25f, .55f, take); palmAt(YASSINE, y, L, his + V3{.045f, .05f, .035f}, take);
    Face fm; fm.smile = .75f; fm.sad = .15f; fm.open = .92f * blink(t, 2.3f); fm.gx = -.1f; Face fy; fy.smile = .6f + .35f * at(t, .7f, 1.5f); fy.mouth = .22f * at(t, .9f, 1.3f) * (1 - at(t, 1.9f, 2.4f)); fy.open = mixf(1, .78f, at(t, .8f, 1.4f)) * blink(t, 2.75f); fy.brow = .3f;
    emit(w, MOTHER, m, fm, mk(ALL)); emit(w, YASSINE, y, fy, mk(BODY));
    Pose sh = y; sh.look = mix(y.look, V3{.12f, 1.75f, -1.2f}, at(t, .9f, 2.0f)); sh.rot[HEAD].x -= .25f * at(t, .9f, 2.f); emit(w, YASSINE, sh, {}, mk(SHADOW));
    teaGlass(w, g, 1); teaGlass(w, his, 1 - .5f * lift); (void)mine; }
template <int K> static void s4set(World& w) { RoomOpts o; o.tv = K < 1; o.oud = K < 2; const float d[4] = {.30f, .52f, .74f, .95f}; o.dim = d[K]; buildRoom(w, o); lightRoom(w, o); crisp(w, .25f); for (size_t i = 0; i < 16; i++) w.lights[i].e = w.lights[i].e * (w.lights[i].key ? 1.12f + .05f * K : .80f - .06f * K); }
extern float (*gSunMask)(V3); static std::vector<std::array<float, 3>> gArm; static float armMask(V3 p) { float d = 1; for (size_t i = 0; i + 1 < gArm.size(); i++) { auto &a = gArm[i], &b = gArm[i + 1]; if (a[2] < 0 || b[2] < 0) continue; d = std::min(d, sdCap({p.x, p.y, 0}, {a[0], a[1], 0}, {b[0], b[1], 0}, a[2], b[2])); } return smooth(-.012f, .012f, d); }
static void shadowArm(World& w, V3 lamp, V3 from, V3 to, float k, float grip) {   // from, to: points on the wall (z = 0)
    gArm.clear(); gSunMask = k > 0 ? armMask : nullptr; if (k <= 0) return; const float z = .10f; auto wall = [](V3 q, float r) { gArm.push_back({q.x, q.y, r}); }; Mesh m; V3 tip = mix(from, to, k); std::vector<V3> p; std::vector<float> r; const int n = 24; for (int i = 0; i <= n; i++) { float u = float(i) / n; V3 q = mix(from, tip, u) + V3{0, .10f * std::sin(PI * u) * k, 0}; p.push_back(project(lamp, q, z)); wall(q, mixf(.080f, .034f, u)); r.push_back(mixf(.085f, .034f, u) * (1 + .12f * std::sin(PI * clampf((u - .35f) * 1.6f)))); } m.append(tube(p, r, 10));
    wall({}, -1); V3 d = norm(tip - mix(from, tip, .9f)), s{-d.y, d.x, 0}; wall(tip + d * .01f, .054f); wall(tip + d * .06f, .050f); wall({}, -1); m.append(ball(project(lamp, tip + d * .04f, z), {.055f, .055f, .02f}, 14));
    for (int f = 0; f < 5; f++) { float a = f == 4 ? -1.05f : mixf(.42f, -.36f, f / 3.f), L = f == 4 ? .11f : .165f - .018f * std::fabs(f - 1.3f), cu = grip * (f == 4 ? -.9f : .95f); V3 b = tip + d * .055f + s * (f == 4 ? -.045f : mixf(.042f, -.036f, f / 3.f)); std::vector<V3> q; std::vector<float> rr; float ang = a; for (int i = 0; i <= 6; i++) { q.push_back(project(lamp, b, z)); wall(b, mixf(.0145f, .009f, i / 6.f)); rr.push_back(mixf(.0145f, .009f, i / 6.f)); V3 e = d * std::cos(ang) + s * std::sin(ang); b += e * (L / 6); ang -= cu * .32f; } wall({}, -1); m.append(tube(q, rr, 8)); }
    m.mask = SHADOW; w.moving.push_back(m); }
template <int K> static void s4(World& w, float t, float g) {
    w.cam = roomCam(1); Pose m = motherSits(g); float reach = K == 3 ? at(g, 18.1f, 18.7f) : 0, sl = K == 3 ? at(g, 18.7f, 19.6f) : 0; V3 glass = glassY(sl);
    const float droop[4] = {.02f, .05f, .08f, .10f}; m.rot[SPINE].x += droop[K]; m.rot[CHEST].x += droop[K] * .8f; m.rot[SPINE].x += .15f * reach; m.rot[CHEST].x += .07f * reach; m.lookOn = true;
    m.look = K == 0 ? V3{.86f, .95f, 1.2f} : K == 1 ? V3{1.3f, .8f, .4f} : K == 2 ? V3{-1.0f, 1.45f, 0} : mix(V3{-.10f, .50f, 1.75f}, glass + V3{.50f, .22f, .1f}, reach);
    V3 rest = SEAT_M + V3{.36f, .36f, .42f}, on = glass + V3{-.105f, .07f, .055f}; m.arm[Rt].on = true; m.arm[Rt].target = mix(rest, on, reach); m.arm[Rt].pole = SEAT_M + V3{-.35f, .2f, .75f}; m.arm[Rt].useOrient = true; m.arm[Rt].orient = palmTo(norm(mix(V3{.1f, -1, .1f}, V3{.55f, -.1f, -.8f}, reach)), norm(mix(V3{.8f, -.15f, .3f}, V3{.9f, -.1f, -.1f}, reach)), Rt); m.curl[Rt] = mixf(.3f, .4f, reach); palmAt(MOTHER, m, Rt, glass + V3{-.045f, .05f, .02f}, reach);
    Face f; const float sad[4] = {.35f, .55f, .75f, .9f}; f.sad = sad[K]; f.smile = -.15f - .15f * K; f.open = mixf(.9f, .72f, K / 3.f) * (K == 3 ? blink(g, 17.9f) : 1); f.hollow = .12f * K; f.wet = .3f * K; f.blush = .15f; CharOpts o = mk(ALL); o.bangle = K < 3; o.pale = .08f * K; emit(w, MOTHER, m, f, o);
    Pose y = sonSits(g * .6f); y.rot[NECK].x += .05f * K; y.rot[NECK].y -= .22f * K; y.rot[HEAD].y -= .20f * K; y.rot[CLAV_L].z -= .05f * K; y.rot[CLAV_R].z += .05f * K; float sc = std::pow(1.055f, float(K)) * (1 + .012f * t); V3 c = SEAT_Y; emitX(w, YASSINE, y, mk(SHADOW), scaleAbout(c, sc)); gSunMask = nullptr; if (K == 1) shadowArm(w, roomLamp(), {.80f, 1.30f, 0}, {-.74f, 1.60f, 0}, at(t, .12f, .72f), at(t, .68f, .92f)); teaGlass(w, glass, K == 0 ? .7f : K == 1 ? .35f : .0f); }

// ------------------------------------------------------------------ 3  THE OFFER
static const V3 LAMP3{-2.5f, 2.45f, 2.7f}, TOUCH{.40f, 1.19f, .012f};
static void noLamp(World& w) { std::erase_if(w.lights, [](const Light& l) { return l.ty == Light::SPHERE; }); }
static void nightKey(World& w, V3 p, float r, V3 e) { noLamp(w); for (auto& l : w.lights) l.key = false; Light k = bulb(p, r, e); k.key = true; w.lights.push_back(k); }
static void s3set(World& w) { AlleyOpts o; o.night = true; o.opposite = false; o.bareWall = true; o.lampOn = true; buildAlley(w, o); lightAlleyNight(w); dimAll(w, .62f); nightKey(w, LAMP3, .018f, hex(0xffa048) * 13500); }
static Pose offerY(float t) { Pose p = stand(YASSINE, place({-.12f, 0, .60f}, 84)); breathe(p, t); p.rot[NECK].x += .12f; p.lookOn = true; float lk = at(t, 2.4f, 3.0f), up = at(t, 2.75f, 3.5f);
    p.look = mix(V3{1.4f, .75f, 1.4f}, mix(V3{.95f, 1.5f, 0}, TOUCH, .35f), lk); p.rot[CHEST].y += .22f * up; Posed q = solve(YASSINE, p); V3 rest = q.b[HAND_L].t, wr = TOUCH + V3{-.075f, -.135f, .045f}; p.arm[L].on = up > 0; V3 arc = mix(rest, wr, up) + V3{.05f, -.04f, .16f} * std::sin(PI * up); p.arm[L].target = arc; p.arm[L].pole = {-.45f, .55f, .55f}; p.arm[L].useOrient = up > .15f; p.arm[L].orient = palmTo({0, 0, -1}, norm(mix(V3{.6f, -.6f, .1f}, V3{.35f, 1, 0}, at(t, 2.85f, 3.4f))), L); p.curl[L] = mixf(.3f, .06f, up); p.spread[L] = .5f * up; palmAt(YASSINE, p, L, TOUCH + V3{0, 0, .02f}, at(t, 3.0f, 3.5f)); return p; }
static void s3(World& w, float t, float) {
    Pose y = offerY(t); Face f; f.open = mixf(.72f, 1.02f, at(t, 2.4f, 2.8f)) * blink(t, 1.2f) * blink(t, 2.45f); f.sad = .35f; f.smile = -.15f; f.brow = .25f * at(t, 2.4f, 2.8f); f.hollow = .12f; f.gx = .25f * at(t, 2.3f, 2.7f); CharOpts o = mk(BODY); o.drain[L] = .95f * at(t, 3.55f, 5.3f); o.wind = .15f; emit(w, YASSINE, y, f, o);
    // the shadow: his own silhouette until 9.5 s, then it turns to face him and holds out a hand
    float a = at(t, 1.5f, 2.5f), hand = at(t, 1.65f, 2.75f); Pose s = stand(YASSINE, place(mix(V3{-.12f, 0, .60f}, V3{.42f, 0, .60f}, a), 84 - 176 * a)); breathe(s, t - LATE); s.rot[NECK].x += .12f * (1 - a) + .10f * a; s.rot[SPINE].x += .05f * a;
    Posed q = solve(YASSINE, s); int h = L; const float PZ = .60f; V3 P = project(LAMP3, TOUCH + V3{.02f, .02f, 0}, PZ); s.arm[h].on = hand > 0; s.arm[h].target = mix(q.b[HAND_L].t, P + V3{.13f, -.055f, 0}, hand); s.arm[h].pole = {.6f, .5f, .75f}; s.arm[h].useOrient = hand > .1f; s.arm[h].orient = palmTo({0, 0, 1}, norm(mix(V3{-.8f, .6f, 0}, V3{-.22f, 1, 0}, hand)), h); s.curl[h] = mixf(.3f, .02f, hand) + .55f * at(t, 4.4f, 5.0f); s.spread[h] = .55f * hand * (1 - at(t, 4.4f, 5.0f)); palmAt(YASSINE, s, h, project(LAMP3, TOUCH + V3{mixf(.165f, .085f, at(t, 4.3f, 5.0f)), .015f, 0}, PZ), hand); emit(w, YASSINE, s, {}, mk(SHADOW));
    Camera c; float z = 4.55f - .24f * at(t, 2.0f, 5.5f); c.p = {1.25f, 1.40f, z - .1f}; c.at = {.36f, 1.25f, .2f}; c.fov = 23; c.focus = z - .5f; c.ap = .02f; w.cam = c; }

static void s3bset(World& w) { AlleyOpts o; o.night = true; o.opposite = false; o.bareWall = true; o.lampOn = true; buildAlley(w, o); lightAlleyNight(w); dimAll(w, .62f); nightKey(w, LAMP3, .007f, hex(0xffa048) * 89000); }
static void s3b(World& w, float t0, float) {                                     // close on the two hands: the fingers of the shadow slide over his and shut
    float t = t0 + 4; Pose y = offerY(t); y.curl[L] = .16f; y.spread[L] = .35f; Face f; CharOpts o = mk(CAM | GI); o.drain[L] = .9f * at(t0, .35f, 1.5f); float pull = at(t0, .75f, 1.25f); y.arm[L].target += V3{.022f, .004f, 0} * pull; emit(w, YASSINE, y, f, o);
    Pose s = stand(YASSINE, place({.24f, 0, .62f}, -92)); Posed q = solve(YASSINE, s); s.arm[L].on = true; s.arm[L].target = q.b[HAND_L].t; s.arm[L].pole = {.6f, .5f, .75f}; s.arm[L].useOrient = true; s.arm[L].orient = palmTo({0, 0, 1}, {-1, .42f, 0}, L); float in = at(t0, .0f, .55f), shut = at(t0, .5f, .95f); s.curl[L] = mixf(.02f, .30f, shut); s.spread[L] = .8f * (1 - .7f * shut); palmAt(YASSINE, s, L, project(LAMP3, TOUCH + V3{mixf(.17f, -.015f, in) + .022f * pull, -.012f, 0}, .60f), 1); emit(w, YASSINE, s, {}, mk(SHADOW | SELF));
    Camera c; c.p = {.74f, 1.20f, 1.95f}; c.at = {.45f, 1.175f, 0}; c.fov = 15.5f - .6f * t0; c.focus = 1.95f; c.ap = .006f; w.cam = c; }

// ------------------------------------------------------------------ 5  THE MESSAGE
static const V3 PHONE{.92f, .006f, .66f};
static void phoneSh(Surf& s) { bool face = s.on.y > .5f; s.alb = {.02f, .02f, .025f}; s.f0 = .05f; s.rough = .2f; if (face && s.prm && std::fabs(s.o.x) < .032f && std::fabs(s.o.z) < .069f) { float b = std::fabs(s.o.z + .01f) < .016f && std::fabs(s.o.x) < .026f ? 1.f : .55f; s.emi = hex(0xcfe2ff) * (s.prm[0] * b * 3.2f); } }
static void s5set(World& w) { AlleyOpts o; o.night = true; o.opposite = false; o.bareWall = true; o.lampOn = false; buildAlley(w, o); lightAlleyNight(w); noLamp(w); for (auto& l : w.lights) l.key = false; dimAll(w, .42f); }
static void s5(World& w, float t, float) {
    static size_t base = 0; if (!base) base = w.lights.size(); w.lights.resize(base);
    float on = smooth(1.5f, 1.58f, t) * (1 + .03f * tremble(t, 9, 1)); V3 lp{.80f, .30f, 1.95f}; Light k = bulb(lp, .02f, hex(0xc4dcff) * (3300 * on)); k.key = true; if (on > 0) w.lights.push_back(k); Light moon = sun({.35f, -.75f, -.55f}, hex(0x5f86d8) * .42f, .03f); moon.key = true; w.lights.push_back(moon);
    Mesh ph = box({-.037f, 0, -.077f}, {.037f, .009f, .077f}, .003f); ph.sh = phoneSh; Mesh pm; M4 x = Ry(.5f); x.t = PHONE; pm.append(ph, x); pm.sh = phoneSh; pm.prm = {on}; w.moving.push_back(pm);
    Pose p = sitFloor(YASSINE, place({-.12f, 0, .42f}, 58), true); breathe(p, t, 1.8f, .36f); p.rot[NECK].x += .22f * (1 - at(t, 1.7f, 2.5f)); p.rot[HEAD].z += .12f; p.lookOn = true; p.look = mix(V3{-.55f, .15f, 1.7f}, PHONE + V3{0, .22f, .25f}, at(t, 1.65f, 2.3f));
    Face f; f.hollow = .85f; f.sad = .5f + .35f * at(t, 2.6f, 3.6f); f.smile = -.3f; f.open = mixf(.55f, .88f, at(t, 1.6f, 2.0f)) * blink(t, 1.62f) * blink(t, 3.1f); f.wet = at(t, 2.6f, 4.2f); f.tear = .8f * at(t, 3.7f, 4.9f); f.blush = 0; f.gy = -.3f; CharOpts o = mk(BODY); o.jasmine = 1; o.pale = .35f; o.drain[0] = 1; o.drain[1] = .55f; emit(w, YASSINE, p, f, o);
    if (on > 0) { float g = at(t, 1.52f, 2.30f), sway = .03f * std::sin(t * 1.7f); Pose s = stand(YASSINE, place({-.66f, 0, .50f}, 0)); s.rot[SPINE].z = -(.30f + sway) * g; s.rot[CHEST].z = -.36f * g; s.rot[NECK].z = -.30f * g; s.rot[HEAD].z = -.22f * g; s.rot[HIPS].z = -.06f * g;
        s.rot[UPARM_L].z = 1.15f * g; s.rot[FOREARM_L].z = -.75f * g; s.rot[UPARM_R].z = -.55f * g; s.rot[FOREARM_R].z = .9f * g; s.curl[0] = s.curl[1] = .3f; s.spread[0] = s.spread[1] = 1; emitX(w, YASSINE, s, mk(SHADOW), scaleAbout({-.66f, 0, .50f}, mixf(.42f, .80f, g) - .03f * at(t, 2.05f, 2.3f))); }
    Camera c; c.p = {.80f, .52f, 3.45f}; c.at = {.14f, .79f, 0}; c.fov = 32.5f; c.focus = 3.1f; c.ap = .014f; w.cam = c; }

static void s5b(World& w, float t, float g) { s5(w, t + 2, g); Camera c; float k = ease(t / 3.f); c.p = {.92f - .03f * k, .66f, 2.45f - .10f * k}; c.at = {.20f, .93f, .15f}; c.fov = 29; c.focus = 2.05f; c.ap = .012f; w.cam = c; }

// ------------------------------------------------------------------ 6  THE DRAG
static float dragPhase(float g) { const float T[] = {25.0f, 25.4f, 26.3f, 27.2f, 27.62f, 28.2f, 29.0f, 29.8f}, P[] = {-.22f, 0, .5f, 1.f, 1.22f, 1.5f, 2.f, 2.5f}; int i = 0; while (i < 6 && g > T[i + 1]) i++; float u = clampf((g - T[i]) / (T[i + 1] - T[i])); return mixf(P[i], P[i + 1], mixf(u, ease(u), .65f)); }
static const V3 DIR6 = norm(V3{-.777f, -.63f, .02f});
static void s6set(World& w) { AlleyOpts o; o.night = true; buildAlley(w, o); lightAlleyNight(w); dimAll(w, .7f); noLamp(w); for (auto& l : w.lights) l.key = false; w.lights.push_back(sun(DIR6, hex(0xa9c4ff) * 3.4f, .005f)); w.lights.push_back(hallLight(3.4f)); w.look.sat = .80f; w.look.tint = {.90f, .98f, 1.10f}; }
static float dragX(float g) { return 2.75f + dragPhase(g) * walkLength(YASSINE, .55f); }
static Pose dragPose(float g) { float ph = dragPhase(g), st = at(g, 27.42f, 27.62f) * (1 - at(g, 27.75f, 28.15f)); Pose p = walk(YASSINE, place({dragX(g), -.05f * st, 1.95f}, 90 + 3 * std::sin(g * 2), 9), ph - std::floor(ph), .55f, 1); p.rot[SPINE].x += .30f * st; p.rot[NECK].x += -.12f - .10f * at(g, 28.3f, 28.9f); p.rot[UPARM_L].x += .55f * st; p.rot[UPARM_L].z += .18f * st; p.rot[CHEST].y += .18f * st; return p; }
static void s6(World& w, float t, float g) {
    alleyDoor(w, .20f); Pose p = dragPose(g); CharOpts o = mk(BODY); o.jasmine = 1; o.pale = .2f * (1 - at(g, 28.3f, 29.3f)); o.wind = .5f; o.windDir = {-1, 0, 0}; Face f; f.hollow = .7f; emit(w, YASSINE, p, f, o);
    Pose s = dragPose(g - .5f * LATE); s.root.t.x = p.root.t.x; float grip = 1 - at(g, 28.45f, 28.9f), slide = p.root.t.x - dragX(28.5f); for (int k = 0; k < 2; k++) { float sd = k == L ? -1.f : 1.f; V3 G{.42f + (p.root.t.x - 2.6f) * .45f + (slide > 0 ? slide * .55f : 0) + .14f * k, 0, 1.95f + sd * .42f + .02f * tremble(g, 5, k)}; float hx = p.root.t.x + .02f, u = (hx - G.x) / -DIR6.x; s.arm[k].on = true; s.arm[k].target = G - DIR6 * u; s.arm[k].pole = {hx - .2f, 1.7f, 1.95f + sd * 1.1f}; s.curl[k] = mixf(.05f, .5f, grip * (.7f + .3f * std::sin(g * 6 + k))); s.spread[k] = 1; } emit(w, YASSINE, s, {}, mk(SHADOW));
    auto cam = [&](float t) { Camera c; float u = t / 4.5f; c.p = {mixf(-2.55f, -1.75f, u), 2.95f - .15f * u, 2.25f}; c.at = {mixf(2.45f, 3.05f, u), .34f, 1.62f}; c.fov = 37; c.focus = 5.6f; c.ap = .006f; return c; }; w.cam = cam(t); w.cam1 = cam(t + .5f / 24); w.blur = true; }

// ------------------------------------------------------------------ 7  THE ASK
static const V3 AT_DOOR{6.02f, 0, .60f}, HALL{6.12f, 1.98f, -1.75f}; static const V3 KNOCK{6.10f, 1.40f, .12f};
static void s7set(World& w) { AlleyOpts o; o.night = true; buildAlley(w, o); lightAlleyNight(w); dimAll(w, .75f); nightKey(w, HALL, .05f, hex(0xffb566) * 2900); w.keyLeak = .06f; w.lights.push_back(rect({4.3f, 2.3f, 1.3f}, {6.0f, 1.5f, .5f}, .5f, .4f, V3{.30f, .48f, 1.f} * 5.5f)); }
static float doorAt(float g) { return .14f + .515f * at(g, 32.92f, 33.75f) + .345f * at(g, 33.8f, 35.0f); }
static Pose askPose(float g) { Pose p = stand(YASSINE, place(AT_DOOR, 180)); breathe(p, g, 2, .42f); p.rot[NECK].x += .20f - .16f * at(g, 29.8f, 30.4f) + .20f * at(g, 31.3f, 31.9f) - .26f * at(g, 32.9f, 33.7f); float up = at(g, 29.75f, 30.5f) * (1 - at(g, 31.35f, 31.95f)); Posed q = solve(YASSINE, p);
    p.arm[L].on = up > .001f; float tr = up * .008f; p.arm[L].target = mix(q.b[HAND_L].t, KNOCK + V3{-.13f, -.10f, .055f}, up) + V3{tremble(g, 11, 1), tremble(g, 13, 2), tremble(g, 9, 3)} * tr; p.arm[L].pole = {5.55f, .8f, .75f}; p.arm[L].useOrient = up > .2f; p.arm[L].orient = palmTo({.75f, 0, .35f}, {0, .85f, -.55f}, L); p.curl[L] = mixf(.3f, 1, at(g, 29.7f, 30.2f)) - .6f * at(g, 31.4f, 32.f); return p; }
static Face askFace(float g) { Face f; f.hollow = .7f; f.sad = .75f + .25f * at(g, 31.6f, 32.4f); f.smile = -.25f; f.wet = 1; f.tear = .55f + .45f * at(g, 32.2f, 33.6f); f.blush = .1f; f.open = .85f * blink(g, 31.45f) - .12f * at(g, 32, 32.4f) + .3f * at(g, 33.05f, 33.5f); f.gy = -.35f * (1 - at(g, 32.9f, 33.3f)); f.gx = 0;
    auto syl = [&](float a, float b, float m) { return m * smooth(a, a + .07f, g) * (1 - smooth(b - .08f, b, g)); }; f.mouth = syl(32.0f, 32.18f, .25f) + syl(32.22f, 32.52f, .55f) + syl(32.95f, 33.12f, .5f) + syl(33.16f, 33.34f, .4f) + syl(33.38f, 33.62f, .3f); return f; }
static CharOpts askOpts(int mask) { CharOpts o = mk(mask); o.jasmine = 1; o.pale = .15f; o.wind = .1f; return o; }
static Pose motherAtDoor(float g) { float in = at(g, 33.3f, 34.4f); Pose m = stand(MOTHER, place({6.05f, .12f, mixf(-.62f, .12f, in)}, 0)); breathe(m, g); return m; }
static void s7a(World& w, float, float g) { alleyDoor(w, doorAt(g)); emit(w, YASSINE, askPose(g), askFace(g), askOpts(BODY)); Pose s = stand(YASSINE, place(AT_DOOR, 180)); emit(w, YASSINE, s, {}, mk(SHADOW)); Pose m = motherAtDoor(g); m.root.t.z = -.95f + .15f * at(g, 30.3f, 30.7f); emit(w, MOTHER, m, {}, mk(SHADOW));
    Camera c; c.p = {4.05f, .42f, 2.15f}; c.at = {6.02f, 1.06f, .22f}; c.fov = 34; c.focus = 2.6f; c.ap = .012f; w.cam = c; }
static void s7b(World& w, float, float g) { alleyDoor(w, doorAt(g)); emit(w, YASSINE, askPose(g), askFace(g), askOpts(BODY)); emit(w, YASSINE, stand(YASSINE, place(AT_DOOR, 180)), {}, mk(SHADOW)); if (g > 33.2f) emit(w, MOTHER, motherAtDoor(g), {}, mk(GI | SHADOW));
    Camera c; float k = at(g, 31.7f, 34.f); c.p = {4.72f + .06f * k, 1.50f, .30f}; c.at = {6.02f, 1.555f, .47f}; c.fov = 21; c.focus = 1.30f; c.ap = .011f; w.cam = c; }

// ------------------------------------------------------------------ 8  THE TOUCH
static Pose leanIn(float g) { Pose p = stand(YASSINE, place(AT_DOOR, 180)); breathe(p, g, 1.5f, .3f); float k = at(g, 34.75f, 35.9f); float bow = at(g, 34.45f, 35.15f); p.rot[NECK].x += .10f + .30f * bow; p.rot[HEAD].x += .16f * bow; p.rot[SPINE].x += .10f * k; p.rot[CHEST].x += .08f * k; p.rot[HEAD].z += .20f * k; p.root.t = p.root.t + V3{0, 0, -.10f * k}; return p; }
static Pose touchPose(float g, const Posed& y) { Pose m = motherAtDoor(g); float k = at(g, 34.05f, 34.75f); V3 ck = y.b[HEAD].pt(headInfo(YASSINE).cheek[L]); m.lookOn = true; m.look = y.b[HEAD].pt({0, .07f, .08f}); Posed q = solve(MOTHER, m); m.arm[Rt].on = true; m.arm[Rt].target = mix(q.b[HAND_R].t, ck + V3{-.045f, -.150f, -.030f}, k); m.arm[Rt].pole = {5.62f, .75f, -.05f}; m.arm[Rt].useOrient = k > .2f; m.arm[Rt].orient = palmTo({1, .1f, .1f}, {.10f, .62f, .78f}, Rt); m.curl[Rt] = mixf(.3f, .12f, k); m.spread[Rt] = .25f; m.rot[SPINE].x += .06f * k; m.rot[HEAD].z -= .10f * k; m.rot[HEAD].x -= .06f * k;
    return m; }
static void s8set(World& w) { AlleyOpts o; o.night = true; buildAlley(w, o); { Mesh m; for (int i = 0; i < 7; i++) m.append(box({7.18f + i * .145f, 1.18f, 3.285f}, {7.315f + i * .145f, 2.52f, 3.315f}, .006f)); m.C.assign(m.C.size(), hex(0x2c62a4)); w.fixed.push_back(m); }   // neighbours asleep: closed shutter behind the end card
    lightAlleyNight(w); dimAll(w, .75f); nightKey(w, HALL, .05f, hex(0xffb566) * 2300); }
static void s8(World& w, float t, float g) {
    static size_t base = 0; if (!base) base = w.lights.size(); w.lights.resize(base); { float k = 1 - at(t, .9f, 2.1f); Light l = bulb({6.47f, 1.95f, -.55f}, .05f, hex(0xffb566) * (620 * k)); l.key = true; if (k > 0) w.lights.push_back(l); }
    alleyDoor(w, 1); Pose y = leanIn(g); Posed q = solve(YASSINE, y); Face f = askFace(g); f.open = mixf(1.02f, .06f, at(g, 34.8f, 35.4f)); f.mouth = .12f * (1 - at(g, 34.6f, 35)); f.smile = mixf(-.25f, .12f, at(g, 35.2f, 36.5f)); f.tear = 1; f.hollow = .6f; emit(w, YASSINE, y, f, askOpts(BODY)); { M4 turn = Ry(-PI / 2); V3 mid{6.03f, 0, .39f}; turn.t = V3{5.22f, 0, 2.95f} - turn.dir(mid); CharOpts so = mk(SHADOW); so.jasmine = 1; Pose ly = leanIn(g - LATE); emitX(w, YASSINE, ly, so, turn); Pose lm = touchPose(g, solve(YASSINE, leanIn(g))); emitX(w, MOTHER, lm, so, turn); }
    Face m; m.sad = .7f; m.smile = .25f; m.wet = 1; m.tear = .7f * at(g, 34.6f, 36); m.open = .85f * blink(g, 35.0f); m.gy = .1f; CharOpts mo = mk(BODY); mo.bangle = false; emit(w, MOTHER, touchPose(g, q), m, mo);
    auto cam = [&](float t) { float u = ease((t - 1.0f) / 1.6f); Camera c; c.p = mix(V3{4.30f, 1.50f, .42f}, V3{2.35f, 1.55f, .62f}, u); c.at = mix(V3{6.03f, 1.47f, .32f}, V3{6.0f, 1.36f, 2.15f}, u); c.fov = mixf(24, 36, u); c.focus = mixf(1.75f, 4.2f, u); c.ap = mixf(.012f, .006f, u); return c; }; w.cam = cam(t); w.cam1 = cam(t + .5f / 24); w.blur = true; w.look.fade = 1 - smooth(5.35f, 5.95f, t); }

int main(int argc, char** argv) {
    return filmMain(argc, argv, {{"1-rule", 0, 4, s1set, s1}, {"2-home", 4, 8, s2set, s2}, {"3-offer", 8, 12, s3set, s3}, {"3b-hands", 12, 13.5f, s3bset, s3b}, {"4a", 13.5f, 15, s4set<0>, s4<0>}, {"4b", 15, 16, s4set<1>, s4<1>}, {"4c", 16, 17, s4set<2>, s4<2>}, {"4d", 17, 20, s4set<3>, s4<3>},
        {"5-message", 20, 22, s5set, s5}, {"5b-close", 22, 25, s5set, s5b}, {"6-drag", 25, 29.5f, s6set, s6}, {"7a-knock", 29.5f, 31.7f, s7set, s7a}, {"7b-ask", 31.7f, 34, s7set, s7b}, {"8-touch", 34, 40, s8set, s8}});
}
