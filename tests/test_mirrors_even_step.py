# SPDX-License-Identifier: MIT
# Copyright (c) 2026 sanyokkua and contributors
"""games/mirrors/even_step.h: python3 -IB tests/test_mirrors_even_step.py"""
import os
import random
import subprocess
import tempfile
import unittest

ROOT = os.path.dirname(os.path.dirname(os.path.realpath(__file__)))
PROGRAM = r'''
#include "even_step.h"
#include <cstdio>
#include <cstdlib>
int main(int, char **arguments)
{
    EvenStep even;
    for (double measured; scanf("%lf", &measured) == 1;) printf("%.9f\n", even.next(measured, atoi(arguments[1])));
}
'''


class EvenStepTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        source, cls.program = os.path.join(cls.folder.name, "t.cpp"), os.path.join(cls.folder.name, "t")
        with open(source, "w") as f:
            f.write(PROGRAM)
        subprocess.run(["clang++", "-std=c++20", "-Wall", "-Werror", "-I" + ROOT + "/games/mirrors", source, "-o", cls.program], check=True)

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def steps(self, measured, vblanks):
        out = subprocess.run([self.program, str(vblanks)], input="\n".join("%.9f" % m for m in measured), capture_output=True, text=True, check=True).stdout
        return [float(line) for line in out.split()]

    @staticmethod
    def noisy(period, count, noise):
        """Times between moments that each lie up to noise beside an even clock."""
        r = random.Random(7)
        at = [i * period + r.uniform(-noise, noise) for i in range(count + 1)]
        return [b - a for a, b in zip(at, at[1:])]

    def test_noise_of_the_work_is_gone(self):
        for vblanks, noise in ((1, 0.0035), (2, 0.006)):
            for step in self.steps(self.noisy(vblanks / 60, 3000, noise), vblanks):
                self.assertAlmostEqual(step, vblanks / 60, places=7)

    def test_a_missed_picture_moves_the_world_twice(self):
        steps = self.steps([1 / 60] * 5 + [2 / 60] + [1 / 60] * 5, 1)
        self.assertEqual([round(s * 60) for s in steps], [1] * 5 + [2] + [1] * 5)

    def test_game_speed_stays(self):
        for period in (1 / 62, 1 / 60, 1 / 55, 1 / 45, 1 / 33):
            measured = self.noisy(period, 3000, 0.003)
            self.assertLess(abs(sum(self.steps(measured, 1)) - sum(measured)), 0.05)

    def test_long_waits_pass_as_they_are(self):
        self.assertAlmostEqual(self.steps([1 / 60, 0.4, 1 / 60], 1)[1], 0.4, places=7)

    def test_long_waits_lose_no_time(self):
        measured = [0.04, 0.2] * 300
        self.assertLess(abs(sum(self.steps(measured, 2)) - sum(measured)), 0.05)


if __name__ == "__main__":
    unittest.main()
