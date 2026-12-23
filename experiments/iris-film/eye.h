// The picture the beads end up forming. Pure function of position: u right, v up, in bead radii.
#pragma once
#include "common.h"
inline float vnoise(float x, float y) {
    int xi = int(std::floor(x)), yi = int(std::floor(y)); float fx = x - xi, fy = y - yi;
    auto h = [](int a, int b) { return hashf(uint32_t(a) * 73856093u ^ uint32_t(b) * 19349663u); };
    fx = fx * fx * (3 - 2 * fx); fy = fy * fy * (3 - 2 * fy);
    return mixf(mixf(h(xi, yi), h(xi + 1, yi), fx), mixf(h(xi, yi + 1), h(xi + 1, yi + 1), fx), fy);
}
inline float lidTop(float x) { float s = clampf((x + 8) / 196, -1, 1); return -14 + 100 * std::pow(std::max(0.f, 1 - s * s), 0.72f) - 10 * s; }
inline float lidBot(float x) { float s = clampf((x + 8) / 196, -1, 1); return -14 - 62 * std::pow(std::max(0.f, 1 - s * s), 0.95f) - 10 * s; }
inline V3 eyeColor(float u, float v) {
    const float cv = -EYE_CZ;
    float top = lidTop(u), bot = lidBot(u);
    bool inside = std::fabs(u + 8) < 196 && v < top && v > bot;
    V3 c;
    if (inside) {
        float dx = u, dy = v - cv, r = std::sqrt(dx * dx + dy * dy), a = std::atan2(dy, dx);
        const float RI = 76, RP = 30;
        if (r < RI) {
            float k = (r - RP) / (RI - RP);
            // wrap-free angular fibres
            float fib = 0; for (int o = 0; o < 3; o++) { float q = 7.f * (1 << o);
                fib += (vnoise(40 + q * std::cos(a) + k * .6f, 40 + q * std::sin(a) + o * 17) - .5f) / (1 + o * .5f); }
            V3 teal{0.015f, 0.42f, 0.47f}, deep{0.004f, 0.11f, 0.22f}, gold{1.0f, 0.46f, 0.03f}, amber{0.75f, 0.17f, 0.01f};
            c = mix(teal, deep, smooth(.45f, .95f, k));
            c = mix(c, V3{0.10f, 0.85f, 0.75f}, clampf(fib * 1.7f, 0, 1) * smooth(1.f, .55f, k));
            float burst = smooth(.62f, .30f, k + fib * .55f);
            c = mix(c, mix(gold, amber, clampf(.35f - fib * 1.6f, 0, 1)), burst);
            c = mix(c, V3{0.003f, 0.02f, 0.05f}, smooth(.86f, .97f, k));
            c = mix(V3{0.004f, 0.004f, 0.006f}, c, smooth(-.03f, .05f, k));
        } else {
            c = mix({.86f, .82f, .76f}, {.80f, .40f, .34f}, smooth(105, 190, std::fabs(u + 8)) * .75f);
            c = c * mixf(.55f, 1, smooth(RI, RI + 7, r));
        }
        c = c * mixf(.22f, 1, smooth(1, 26, top - v));                     // lid shadow
        c = c * mixf(.6f, 1, smooth(0, 9, v - bot));
        float wx = (u + 25) + .15f * (v - cv - 27), wy = v - cv - 27;      // window catch-light
        if (std::fabs(wx) < 12 && std::fabs(wy) < 12) c = {.95f, .95f, .92f};
        float ex = u - 24, ey = v - cv + 25; if (ex * ex + ey * ey < 30) c = {.75f, .85f, .88f};
    } else {
        float d = std::sqrt((u + 8) * (u + 8) * .42f + (v - 10) * (v - 10)) / 150;
        c = mix({1.0f, 0.20f, 0.055f}, {0.34f, 0.012f, 0.075f}, smooth(.45f, 1.15f, d));
        c = c * (1 - .10f * (std::sin(d * 38) > .2f));
        float s = (u + 8) / 196;
        if (std::fabs(s) < .93f) {                                         // crease
            float cr = lidTop(u * .94f) + 25 - 9 * s * s, w = 3.4f * (1 - s * s);
            c = mix(c, {.09f, .004f, .03f}, smooth(w + 1.2f, w - .4f, std::fabs(v - cr)));
        }
    }
    float s = clampf((u + 8) / 196, -1, 1);                                // lash line + lashes
    float ink = 0;
    if (std::fabs(u + 8) < 200) {
        ink = std::max(ink, smooth(1.f, -.6f, std::fabs(v - top - 3) - (4.5f + 2.5f * s)));
        ink = std::max(ink, .85f * smooth(1.f, -.6f, std::fabs(v - bot + 1) - 1.6f));
    }
    for (int side = 0; side < 2; side++) for (int i = 0; i < 17; i++) {
        float q = -0.90f + 1.84f * i / 16, x0 = -8 + 196 * q, y0 = side ? lidBot(x0) : lidTop(x0) + 3;
        float L = (side ? 15.f : 33.f + 9 * q) * (.85f + .3f * hashf(i * 31 + side)), dir = side ? -1.f : 1.f;
        for (int k = 0; k < 12; k++) {
            float t = k / 11.f, x = x0 + q * L * 1.05f * std::pow(t, .8f), y = y0 + dir * L * (t * 1.0f - .12f * t * t * std::fabs(q) * 3);
            float w = (side ? 1.6f : 3.3f) * (1 - t * .8f), dd = std::hypot(u - x, v - y);
            ink = std::max(ink, smooth(w + 1, w - .3f, dd));
        }
    }
    return mix(c, {.006f, .004f, .010f}, clampf(ink, 0, 1));
}
