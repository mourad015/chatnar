// Shared timeline + maths for the IRIS film. No third-party libraries anywhere.
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

constexpr int   FPS = 30, FRAMES = 450;           // 15.0 s
constexpr float HX = 240, HZ = 135;               // tray half extents (16:9), bead radius = 1
constexpr float BALL_R = 63.5f, BALL_Y = 140.5f;        // the hanging sphere
constexpr float T_RELEASE = 1.9f;                 // film seconds
constexpr float T_IMPACT  = 2.80f;
constexpr float T_EYE     = 11.0f;                // beads are coloured by where they are at this moment
constexpr float T_OPEN    = 11.55f;               // pupil opens
constexpr float EYE_CZ    = -6;                   // iris centre (x = 0)

struct V3 { float x = 0, y = 0, z = 0; };
inline V3 operator+(V3 a, V3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
inline V3 operator-(V3 a, V3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
inline V3 operator*(V3 a, V3 b) { return {a.x * b.x, a.y * b.y, a.z * b.z}; }
inline V3 operator*(V3 a, float s) { return {a.x * s, a.y * s, a.z * s}; }
inline V3& operator+=(V3& a, V3 b) { a = a + b; return a; }
inline float dot(V3 a, V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline V3 cross(V3 a, V3 b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
inline float len(V3 a) { return std::sqrt(dot(a, a)); }
inline V3 norm(V3 a) { return a * (1.f / std::max(1e-12f, len(a))); }
inline float clampf(float x, float a, float b) { return x < a ? a : x > b ? b : x; }
inline float mixf(float a, float b, float t) { return a + (b - a) * t; }
inline V3 mix(V3 a, V3 b, float t) { return a + (b - a) * t; }
inline float smooth(float a, float b, float x) { x = clampf((x - a) / (b - a), 0, 1); return x * x * (3 - 2 * x); }
inline uint32_t hash32(uint32_t x) { x ^= x >> 16; x *= 0x7feb352du; x ^= x >> 15; x *= 0x846ca68bu; x ^= x >> 16; return x; }
inline float hashf(uint32_t x) { return (hash32(x) >> 8) * (1.f / 16777216.f); }

// Simulation speed relative to film time: real time, bullet time at impact, then brisk.
inline float timeScale(float f) {
    float s = 1;
    s = mixf(s, 0.20f, smooth(T_IMPACT + 0.02f, T_IMPACT + 0.22f, f));
    s = mixf(s, 1.25f, smooth(T_IMPACT + 1.65f, T_IMPACT + 2.5f, f));
    s = mixf(s, 1.00f, smooth(10.f, 11.f, f));
    return s;
}
inline float holeRadius(float f) {               // pupil trapdoor
    if (f < T_OPEN) return 0;
    return 30 * smooth(T_OPEN - 0.25f, T_OPEN + 0.45f, f) + 22 * smooth(T_OPEN + 0.5f, 14.2f, f);
}
