// Contract between the rig (rig.cpp), the heads (head.cpp) and the shots.
// Character space: feet on y = 0, facing +Z, character's own LEFT is +X. Metres.
#pragma once
#include "engine.h"
enum Who { YASSINE, MOTHER };                       // Yassine 1.76 m, 22 yrs. Mother 1.62 m, about 50.
enum Side { L = 0, Rt = 1 };                        // L = character's left (+X)
enum Bone { HIPS, SPINE, CHEST, NECK, HEAD,
    CLAV_L, UPARM_L, FOREARM_L, HAND_L, THUMB1_L, THUMB2_L, INDEX1_L, INDEX2_L, MIDDLE1_L, MIDDLE2_L, RING1_L, RING2_L, PINKY1_L, PINKY2_L,
    CLAV_R, UPARM_R, FOREARM_R, HAND_R, THUMB1_R, THUMB2_R, INDEX1_R, INDEX2_R, MIDDLE1_R, MIDDLE2_R, RING1_R, RING2_R, PINKY1_R, PINKY2_R,
    THIGH_L, SHIN_L, FOOT_L, TOE_L, THIGH_R, SHIN_R, FOOT_R, TOE_R, BONES };
struct Pose {
    M4 root;                                        // places the character in the world (feet origin)
    V3 hips;                                        // extra hip offset in character space (e.g. {0,-.5f,0} to sit)
    V3 rot[BONES];                                  // euler radians per bone, applied Ry(y)*Rx(x)*Rz(z) in the bone's REST frame, whose axes are aligned with character space:
                                                    //   +x = pitch forward (nod / bend forward / raise leg back), +y = turn to own left, +z = lean to own right... (rotation about +Z, right-hand rule)
    float curl[2] = {.25f, .25f};                   // finger curl per hand: 0 flat open, .25 relaxed, 1 fist
    float spread[2] = {0, 0};                       // finger spread 0..1
    struct IK { bool on = false; V3 target, pole; M4 orient; bool useOrient = false; } arm[2], leg[2];
                                                    // WORLD-space wrist / ankle targets; pole = world point the elbow / knee points towards.
                                                    // orient: world orientation of the hand (its rest frame: fingers point -Y, palm faces the thigh: L palm -X, R palm +X; thumb towards +Z) or foot (toes +Z).
    bool lookOn = false; V3 look; float lookAmt = 1; // world point the head turns to (split over neck and head, clamped to human limits)
};
inline Pose lerpPose(const Pose& a, const Pose& b, float t) { Pose o = t < .5f ? a : b; o.root.t = mix(a.root.t, b.root.t, t); o.root.x = norm(mix(a.root.x, b.root.x, t)); o.root.y = norm(mix(a.root.y, b.root.y, t)); o.root.z = norm(cross(o.root.x, o.root.y)); o.root.x = cross(o.root.y, o.root.z); o.hips = mix(a.hips, b.hips, t);
    for (int i = 0; i < BONES; i++) o.rot[i] = mix(a.rot[i], b.rot[i], t); for (int s = 0; s < 2; s++) { o.curl[s] = mixf(a.curl[s], b.curl[s], t); o.spread[s] = mixf(a.spread[s], b.spread[s], t); if (a.arm[s].on && b.arm[s].on) o.arm[s].target = mix(a.arm[s].target, b.arm[s].target, t), o.arm[s].pole = mix(a.arm[s].pole, b.arm[s].pole, t); if (a.leg[s].on && b.leg[s].on) o.leg[s].target = mix(a.leg[s].target, b.leg[s].target, t), o.leg[s].pole = mix(a.leg[s].pole, b.leg[s].pole, t); }
    o.look = mix(a.look, b.look, t); return o; }
struct Face {                                       // drawn, animated features
    float open = 1;                                 // eyelids: 0 shut, 1 normal, 1.2 wide
    float gx = 0, gy = 0;                           // gaze: -1..1, +gx = towards the character's own left, +gy = up
    float brow = 0, sad = 0;                        // brow height -1..1; sad 0..1 raises the inner ends
    float smile = 0, mouth = 0;                     // -1 frown .. 1 warm smile; mouth opening 0..1
    float tear = 0, wet = 0;                        // tear track 0..1 grows down the cheek; wet 0..1 glassy lower lid
    float hollow = 0;                               // 0 healthy .. 1 exhausted: under-eye shadow, paler skin, dull iris, cracked lips
    float blush = .3f;
};
struct CharOpts {
    int mask = ALL;                                 // SHADOW only = an invisible body that still casts the shadow
    float ink = 1;                                  // outline width multiplier
    float drain[2] = {0, 0};                        // colour draining from the fingertips up the arm (0..1 = to the shoulder)
    float pale = 0;                                 // desaturates and darkens clothes and skin overall, 0..1
    float jasmine = 0;                              // Yassine's machmoum behind his LEFT ear: 0 fresh white .. 1 brown and withered; < 0 = none
    bool bangle = true;                             // mother's gold bangle, on her RIGHT wrist
    float wind = 0; V3 windDir{1, 0, 0};            // hair, scarf and jacket hem sway
};
// ---- head.cpp. Head space: origin at the skull pivot (HEAD bone), facing +Z, chin bottom near y = -.045, crown (without hair) near y = +.20.
void emitHead(World& w, Who who, const M4& head, const M4& chest, const Face& f, const CharOpts& o);
struct HeadInfo { float mouthY; V3 eye[2]; V3 cheek[2]; }; HeadInfo headInfo(Who who);       // landmarks in head space
// ---- rig.cpp
struct Posed { M4 b[BONES]; V3 fingertip[2], palm[2]; };                                     // world bone frames after IK / look-at
Posed solve(Who who, const Pose& p);
void emit(World& w, Who who, const Pose& p, const Face& f = {}, const CharOpts& o = {});      // appends all meshes (body, clothes, hands, head) to w.moving
Pose stand(Who who, M4 root);                                                                // relaxed natural standing pose, weight slightly on one leg
Pose walk(Who who, M4 root, float phase, float stride = 1, float slump = 0);                 // phase 0..1 = one full two-step cycle; root moves separately. Use walkSpeed for matching feet.
float walkLength(Who who, float stride = 1);                                                 // metres travelled per full cycle
Pose sitFloor(Who who, M4 root, bool kneesUp);                                               // sitting on the ground: kneesUp = against a wall, arms on knees; else cross-legged at a low table
// ---- shared palette
namespace pal { inline const V3 skinY = hex(0xe6b48c), skinM = hex(0xdfaa84), skinShade = hex(0xc98078), jacket = hex(0x3f6f8c), jacketTrim = hex(0xf0e4cf), tee = hex(0xf3eee4), trousers = hex(0x3a3f55), shoe = hex(0xe9e6df), hairY = hex(0x241a1c), hairM = hex(0x3a2622), scarf = hex(0xc8674a), dress = hex(0x7d4a63), gold = hex(0xf2b632); }
