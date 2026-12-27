// SPDX-License-Identifier: MIT
// Copyright (c) 2026 sanyokkua and contributors
// Mirror's Edge: what the shared host and settings menu (engine/x360/host/host.h, overlay/overlay_options.h) ask of the game.
// Each settings row and its proof: docs/settings-audit-mirrors.md.
#include <cstring>
#include "host/host.h"
#include "overlay.h"
#include "x360.h"

// The game's own picture. The best smooth Resolution Scale: 0 until it is measured.
static constexpr int WIDTH = 1280, HEIGHT = 720, SMOOTH_SCALE = 2;

const HostGame host_game = {"Mirror's Edge", nullptr};

// What each control does, as the game binds it.
static const OverlayControl CONTROLS[] = {
    {ov::X3_A, "A: use, accept", "E|Return|Keypad Enter", nullptr},
    {ov::X3_B, "B: look at the goal, back", "Escape|Backspace", nullptr},
    {ov::X3_X, "X: reaction time", "C", nullptr},
    {ov::X3_Y, "Y: disarm, drop the weapon", "R", nullptr},
    {ov::X3_LB, "Left bumper: up (jump, climb)", "Space", nullptr},
    {ov::X3_RB, "Right bumper: turn around", "Q", nullptr},
    {ov::X3_LT, "Left trigger: down (crouch, slide, roll)", "Left Shift", nullptr},
    {ov::X3_RT, "Right trigger: attack, fire", "F", nullptr},
    {ov::X3_START, "Start: pause", "P", nullptr},
    {ov::X3_BACK, "Back: objectives, skip a scene", "Tab", nullptr},
    {ov::X3_LCLICK, "Left stick click", "Z", nullptr},
    {ov::X3_RCLICK, "Right stick click: aim closer", "V", nullptr},
    {ov::X3_UP, "D-pad up", "Up", nullptr},
    {ov::X3_DOWN, "D-pad down", "Down", nullptr},
    {ov::X3_LEFT, "D-pad left", "Left", nullptr},
    {ov::X3_RIGHT, "D-pad right", "Right", nullptr},
    {ov::X3_LSTICK_X, "Left stick: run", "D", "A"},
    {ov::X3_LSTICK_Y, "Left stick: run", "W", "S"},
    {ov::X3_RSTICK_X, "Right stick: look", "L", "J"},
    {ov::X3_RSTICK_Y, "Right stick: look", "I", "K"},
};

static void paths(OverlayPaths *out)
{
    out->game = player().game.c_str(), out->saves = player().saves.c_str(), out->logs = player().logs.c_str();
}
static const OverlayGameInfo INFO = {"Mirror's Edge", "Xbox 360", OV_PAD_X360, paths, 0};

static const char *const ABOUT[] = {
    "Translated with XenonRecomp (hedge-dev, MIT). Sound decoded by FFmpeg (LGPL). Window, sound and controllers by SDL3 (Zlib).",
    "This menu is drawn with Dear ImGui (Omar Cornut, MIT) in Roboto (Google, Apache-2.0). Full credits: the README.",
    "Not affiliated with the game's developers or publishers or with Microsoft.",
    nullptr,
};

static const char *const RATES[] = {"30 (Original)", "60"}, *const RATE_VALUES[] = {"30", "60"};
static void set_rate(int choice, int) { host_settings.picture_vblanks = choice ? 1 : 2; }
static const OverlayRow FRAME_RATE = {
    OV_GRAPHICS, "Frame rate", "Frame Rate", "Sets how many pictures the game draws each second. The game runs at the same speed.",
    "60: twice as many pictures, smoother running, and Faith answers sooner.", "60 needs about twice the graphics power.", RATES, 2, 0, 0, 0,
    OVERLAY_PREFIX "_FRAME_RATE", RATE_VALUES, set_rate, 0, 0, 0, 0, 0};

extern "C" {
const OverlayRow *overlay_game_rows(int *count)
{
    static const std::vector<OverlayRow> rows = [] {
        gpu_options.first_sample_centred = true;            // people are drawn in both ways: docs/PORTING-mirrors.md, "Holes in people"
        gpu_options.large_copies_unread = true;             // the engine draws with its full-size pictures only, it never reads them
        std::vector<OverlayRow> r = host_rows(WIDTH, HEIGHT, SMOOTH_SCALE, ROW_ASPECT | ROW_BLOOM | ROW_OCCLUSION);
        for (size_t i = 0; i < r.size(); i++)
            if (r[i].group && !strcmp(r[i].group, "Frame rate"))
            {
                r[i].group = nullptr;
                r.insert(r.begin() + (long)i, FRAME_RATE);
                break;
            }
        return r;
    }();
    *count = (int)rows.size();
    return rows.data();
}
const OverlayGameInfo *overlay_game_info(void) { return &INFO; }
const OverlayControl *overlay_game_controls(int *count) { *count = sizeof CONTROLS / sizeof CONTROLS[0]; return CONTROLS; }
const char *const *overlay_game_about(void) { return ABOUT; }
}
