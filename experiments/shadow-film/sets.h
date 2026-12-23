// Contract for the two sets.
#pragma once
#include "engine.h"
// alley.cpp ------------------------------------------------------------------------------------------------
// The alley runs along X. Back wall (the one shadows fall on) is the plane z = 0, facing +Z. Ground y = 0. The camera normally lives at z > 0.
// Opposite wall at z = ALLEY_W faces -Z (built as separate mesh group so shots can leave it out). Usable length: x from -14 to +14.
// The FAMILY DOOR is in the back wall, centred at x = DOOR_X, opening DOOR_W wide, DOOR_H high (arched top), one worn-blue studded leaf hinged on its LEFT side (x = DOOR_X - DOOR_W/2), opening INWARDS (into z < 0).
constexpr float ALLEY_W = 3.4f, DOOR_X = 6.0f, DOOR_W = 1.05f, DOOR_H = 2.15f;
struct AlleyOpts { bool night = false; bool opposite = true; bool lampOn = false; bool bareWall = false; };  // bareWall: keep x in [-3.5, 3.5] of the back wall free of doors, cables and clutter so shadows read
void buildAlley(World& w, const AlleyOpts& o);          // static geometry into w.fixed (including the ground, steps, a threshold step, the hallway stub behind the family door with a pale oud outline on its wall)
void alleyDoor(World& w, float open);                   // moving door leaf into w.moving; open 0 shut .. 1 fully open (about 100 degrees)
V3 lampPos();                                           // the wall lamp / bracket street light near x = -4.2 (amber at night)
V3 skyDay(V3 d, float t); V3 skyNight(V3 d, float t);   // anime skies: painted cumulus at golden hour; deep blue night with stars
void lightAlleyDay(World& w); void lightAlleyNight(World& w);   // sets w.lights, w.sky, w.skyLight, w.look
// room.cpp -------------------------------------------------------------------------------------------------
// Room: back wall plane z = 0 facing +Z, floor y = 0, x from -2.4 to 2.4, z from 0 to 3.8, ceiling 2.7. Camera looks along -Z from around z = 3.2, y = 0.75.
// Low round table (meda) centred at TABLE, height .33, radius .45. Mother sits (cross-legged, floor cushion) at SEAT_M, Yassine at SEAT_Y, both turned towards the table and slightly to camera.
constexpr V3 TABLE{0, 0, 1.35f}, SEAT_M{-.86f, 0, 1.25f}, SEAT_Y{.86f, 0, 1.25f}; constexpr float TABLE_H = .33f;
struct RoomOpts { bool tv = true, oud = true, glasses = true; float dim = 0; };   // dim 0 warm evening .. 1 only the lamp left. oud=false leaves a pale oud-shaped outline on the wall; tv=false leaves a dustless rectangle and a loose cable.
void buildRoom(World& w, const RoomOpts& o);            // static geometry
void teaGlass(World& w, V3 at, float steam);            // moving: one small plain tea glass (mint tea, bubbles, mint leaf) standing at `at`, steam 0..1 as soft rising wisps
void lightRoom(World& w, const RoomOpts& o);            // lights, look. The lamp must throw a clear shadow of seated people onto the back wall.
V3 roomLamp();                                          // key lamp position
