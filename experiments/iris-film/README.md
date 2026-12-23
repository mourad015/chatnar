# IRIS

A 15-second 3D film written from scratch in C++: no engine, no GPU, no 3D or maths libraries.

A sphere of 104,995 beads falls, shatters, and settles into a picture of an eye. Then the pupil opens.

| File | What it does |
| --- | --- |
| `sim.cpp` | Discrete-element physics: spring-damper contacts, Verlet neighbour lists, 1/1500 s steps |
| `eye.h` | The target picture, as a pure function of position |
| `render.cpp` | Path tracer: 8-wide AVX2 BVH, motion blur, thin lens, soft boxes, one bounce, denoise, bloom, grade |
| `audio.cpp` | Soundtrack synthesis, with the bead rattle driven by the simulator's logged impacts |
| `common.h` | Shared timeline: release, bullet time, pupil opening |

The picture is not keyframed. The physics runs first, each bead is coloured by where it ends up,
and the film is rendered from the start with those colours.

Run `./build.sh 480 2` for a preview or `./build.sh` for the 1080p version. `ffmpeg` is used only to encode.
