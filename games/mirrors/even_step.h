// SPDX-License-Identifier: MIT
// Copyright (c) 2026 sanyokkua and contributors
// The world's step in each picture. The engine measures the time of its own work, which varies although the pictures are shown evenly: at a
// steady 30 its steps were 30 to 37 ms long, and what moves trembles. The step becomes whole sixtieths, the time a picture stays on the
// screen, and what is left over goes into the next ones: the game's speed stays the measured one.
#pragma once
#include <algorithm>
#include <cmath>

class EvenStep
{
public:
    double next(double measured, int vblanks)               // seconds; vblanks: how long a picture should stay, 1 at 60 and 2 at 30
    {
        if (measured > LONGEST) return measured;            // loading: the engine has its own limit
        const double due = rest + measured * 60;            // sixtieths
        if (due < 0) return measured;                       // faster than the screen for a while: nothing to round to
        const double step = std::abs(due - vblanks) < 0.9 ? vblanks : std::max(1.0, std::round(due));
        rest = due - step;
        return step / 60;
    }

private:
    static constexpr double LONGEST = 0.1;
    double rest = 0;                                        // sixtieths that the steps so far lag behind
};
