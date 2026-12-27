// SPDX-License-Identifier: MIT
// Copyright (c) 2026 sanyokkua and contributors
// Places where this game needs the port's help. All addresses: USA default.xex (see docs/PORTING-mirrors.md).
#include "even_step.h"
#include "ppc_recomp_shared.h"
#include "host/host.h"
#include "host/motion_log.h"
#include "x360.h"
#include <atomic>
#include <bit>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <string>
#include <unistd.h>
#include <utility>

PPC_FUNC_IMPL(__imp__sub_82388D58);
PPC_FUNC_IMPL(__imp__sub_8239C630);
PPC_FUNC_IMPL(__imp__sub_823A4600);
PPC_FUNC_IMPL(__imp__sub_823A88B0);
PPC_FUNC_IMPL(__imp__sub_826054B0);
PPC_FUNC_IMPL(__imp__sub_8284B4B0);

// ---- file reader ----------------------------------------------------------------------------------------------------------
// The engine's file reader makes its lock and its event on its own new thread, and the main thread uses them soon after without looking.
// On the console that thread has a core of its own and is always first; on a busy Mac it may not be, and the game stopped at its start.
// This is the first call after the thread was started: it waits until the reader has counted itself in, the last step of its start.
PPC_FUNC(sub_82388D58)
{
    const uint32_t readers = *guest<be32>(0x830EC954), list = readers ? (uint32_t)*guest<be32>(readers + 4) : 0, reader = list ? (uint32_t)*guest<be32>(list) : 0;
    if (reader)
    {
        const auto started = [&] { return std::atomic_ref(*guest<uint32_t>(reader + 92)).load(std::memory_order_acquire) != 0; };
        for (int i = 0; i < 20000 && !started(); i++) usleep(500);
        if (!started()) x360_log("game", "the file reader has not started after 10 s");
    }
    __imp__sub_82388D58(ctx, base);
}

// ---- frame time -----------------------------------------------------------------------------------------------------------
// The engine measures each frame, waits until the frame rate limit allows the next one, and keeps the time as a double for all that moves.
// Direct3D shows each picture for two vblanks: the game made its device with a presentation interval of 2, read again at every swap.
static float eyes_moved;                                // in this frame, centimetres, for the motion log
static double frame_seconds() { return std::bit_cast<double>((uint64_t)*guest<be64>(0x830964A0)); }

PPC_FUNC(sub_8284B4B0)
{
    if (const uint32_t device = *guest<be32>(0x830D410C)) *guest<be32>(device + 13596) = (uint32_t)host_settings.picture_vblanks;
    __imp__sub_8284B4B0(ctx, base);
    static EvenStep even;
    static const bool measured_steps = x360_env("MEASURED_STEPS");         // to compare
    const double measured = frame_seconds();
    if (!measured_steps) *guest<be64>(0x830964A0) = std::bit_cast<uint64_t>(even.next(measured, host_settings.picture_vblanks));
    if (motion_log_on())
    {
        motion_log.frame();
        for (int i = (int)std::lround(frame_seconds() * 60); i > 0; i--) motion_log.step(std::exchange(eyes_moved, 0.0f));
    }
    static const bool log = x360_env("FRAME_LOG");
    if (log)
    {
        const uint32_t engine = *guest<be32>(0x830ECA50);
        x360_log("frame", "vblank %llu step %.3f ms, measured %.3f, limit %.1f", gpu_vblank_count(), frame_seconds() * 1000, measured * 1000, engine ? (float)*guest<bef32>(engine + 1152) : 0);
    }
}

// X360_VIEW_LOG=1: where the player's eyes are (centimetres) and look (65536: a full turn) in each picture, with the time that passed in the game.
PPC_FUNC(sub_823A4600)
{
    const uint32_t place = ctx.r5.u32, turn = ctx.r6.u32;
    __imp__sub_823A4600(ctx, base);
    static const bool log = x360_env("VIEW_LOG");
    static double passed;
    if (!log && !motion_log_on()) return;
    passed += frame_seconds();
    const bef32 *const p = guest<bef32>(place);
    static float last[3];
    eyes_moved = std::hypot(p[0] - last[0], p[1] - last[1], p[2] - last[2]);
    for (int i = 0; i < 3; i++) last[i] = p[i];
    if (!log) return;
    const be32 *const t = guest<be32>(turn);
    x360_log("view", "%.4f at %.2f %.2f %.2f turn %d %d", passed, (float)p[0], (float)p[1], (float)p[2], (int16_t)(uint32_t)t[0], (int16_t)(uint32_t)t[1]);
}

// ---- the engine's own graphics settings --------------------------------------------------------------------------------------
// The block the engine reads from its [SystemSettings] at the start; the main loop hands a part of it to the render thread each frame here.
// X360_ENGINE_SETTINGS=<offset>=<whole number>,...: tries values (docs/PORTING-mirrors.md lists the offsets).
PPC_FUNC(sub_8239C630)
{
    constexpr uint32_t BLOCK = 0x83107F1C, SIZE = 380;
    static const char *const tried = getenv("X360_ENGINE_SETTINGS");
    for (const char *at = tried; at && *at;)
    {
        char *end;
        const unsigned long offset = strtoul(at, &end, 10);
        if (*end != '=') break;
        const long value = strtol(end + 1, &end, 10);
        if (offset < SIZE && offset % 4 == 0) *guest<be32>(BLOCK + (uint32_t)offset) = (uint32_t)value;
        at = *end == ',' ? end + 1 : nullptr;
    }
    __imp__sub_8239C630(ctx, base);
}

// ---- the picture's shape -----------------------------------------------------------------------------------------------------
// Aspect Ratio: the game still draws 1280x720, and the finished picture is stretched to its shape (engine/x360/host/picture_look.h), so
// the player's view shows more, and what the engine draws flat (menus, HUD: its canvas, laid out for 16:9) stays in the middle. Pictures inside the world (screens, reflections) and the lights' views call the same function: left alone.
PPC_FUNC(sub_823A88B0)                      // makes a projection matrix at r3: f1 half the angle, f2 : f3 the shape, f4 the nearest distance
{
    const uint32_t matrix = ctx.r3.u32;
    const bool players = ctx.lr == 0x823A4AF4 || ctx.lr == 0x823A4BFC;
    const bool canvas = ctx.lr == 0x8248FCB0 && ctx.f2.f64 == 1280 && ctx.f3.f64 == 720;
    __imp__sub_823A88B0(ctx, base);
    if (!players && !canvas) return;
    const PictureShape shape = host_picture_shape();
    bef32 *const m = guest<bef32>(matrix);
    m[0] = m[0] * shape.x, m[5] = m[5] * shape.y;
    if (!players) return;
    // Ambient Occlusion: depth is 1 at the nearest distance and falls to 0 without an end; a metre is 100 units.
    gpu_scene_view.at_zero = 1e7f, gpu_scene_view.at_one = (float)m[14], gpu_scene_view.reach = 100.0f;
    gpu_scene_view.tangent_x = 1 / (float)m[0], gpu_scene_view.tangent_y = 1 / (float)m[5];
}

// ---- bloom -------------------------------------------------------------------------------------------------------------------
// Draws the picture of bright spots, small and blurred, that the last pass adds to the scene. Its strength is the BloomScale of the level.
PPC_FUNC(sub_826054B0)
{
    bef32 *const scale = guest<bef32>(ctx.r3.u32 + 52);
    const float own = *scale;
    *scale = own * host_settings.bloom;
    __imp__sub_826054B0(ctx, base);
    *scale = own;
}
