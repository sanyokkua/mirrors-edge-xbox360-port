# SPDX-License-Identifier: MIT
# Copyright (c) 2026 sanyokkua and contributors
"""games/mirrors/packages.cpp against packages made up here: python3 -IB -m unittest tests/test_mirrors_packages.py"""
import os
import struct
import subprocess
import tempfile
import unittest

ROOT = os.path.dirname(os.path.dirname(os.path.realpath(__file__)))
PROGRAM = r'''
#include "packages.h"
#include <cstdio>
int main(int, char **arguments)
{
    PackageShaders p;
    std::string error;
    if (!read_package_shaders(arguments[1], p, error)) return puts(error.c_str()), 1;
    for (const PackageShader &s : p.shaders) printf("%s %d %zu %02x\n", s.type.c_str(), s.pixel, s.container.size(), s.container.back());
    for (const MeshShaders &m : p.meshes)
    {
        printf("%s:", m.mesh.c_str());
        for (uint32_t i : m.shaders) printf(" %u", i);
        puts("");
    }
    for (const PackageShader &v : p.shaders) for (const PackageShader &x : p.shaders)
        if (!v.pixel && x.pixel && belongs_together(v.type, x.type)) printf("%s + %s\n", v.type.c_str(), x.type.c_str());
    for (const Material &m : p.materials) printf("material %02x mode %d, of the mesh's shaders: %d\n", m.id[15], (int)m.blend, p.meshes[0].material == m.id);
    for (const std::string &c : p.holds) printf("holds %s\n", c.c_str());
}
'''
NAMES = ["None", "Core", "ShaderCache", "Class", "TBasePassVertexShaderFNoLightMapPolicyFNoDensityPolicy", "TBasePassPixelShaderFNoLightMapPolicyNoSkyLight",
         "FFilmPixelShader", "FLocalVertexFactory", "Shaders", "TBasePassPixelShaderFOtherPolicySkyLight",
         "Material", "BlendMode", "ByteProperty", "BLEND_Additive", "TwoSided", "BoolProperty", "Glass"]


def words(*v):
    return struct.pack(">%dI" % len(v), *(x & 0xFFFFFFFF for x in v))


def name(text):
    return words(NAMES.index(text), 0)


def literals(data):
    """An LZO1X stream without copies."""
    head = bytes([17 + len(data)]) if len(data) <= 238 else b"\0" + b"\0" * ((len(data) - 19) // 255) + bytes([(len(data) - 19) % 255 + 1])
    return head + data + b"\x11\0\0"


def cache(start):
    """Two shaders of a material, a film's with places of parameters before it, and one that no material names."""
    out = words(-1) + name("None") + b"\2" + words(1) + name("Core") + words(5) + words(0)
    shaders = [("TBasePassVertexShaderFNoLightMapPolicyFNoDensityPolicy", b"", 0, 20), ("TBasePassPixelShaderFNoLightMapPolicyNoSkyLight", b"", 1, 24),
               ("FFilmPixelShader", bytes(range(12)), 1, 28), ("TBasePassPixelShaderFOtherPolicySkyLight", b"", 1, 32)]
    out += words(len(shaders))
    for i, (kind, before, stage, size) in enumerate(shaders):
        body = before + bytes([2, stage]) + words(size) + words(0x102A1100) + bytes(size - 5) + bytes([0xA0 + i]) + b"rest"
        out += name(kind) + bytes([i]) * 16 + words(start + len(out) + 28 + len(body)) + body
    listed = lambda i: name(shaders[i][0]) + bytes([i]) * 16 + name(shaders[i][0])
    maps = words(0) + words(2) + words(2) + listed(0) + listed(1) + name("FLocalVertexFactory") + words(0) + name("Core") + b"tail"
    before = b"\7" * 16 + words(1) + bytes(32) + words(1) + bytes(44)
    out += words(1) + before + words(start + len(out) + 4 + len(before) + 4 + len(maps)) + maps
    return out


def material(mode="BLEND_Additive"):
    """Its properties, a message, how two textures depend on each other, its id."""
    of = lambda kind, size: name(kind) + words(size, 0)
    tags = name("TwoSided") + of("BoolProperty", 0) + words(1) + name("BlendMode") + of("ByteProperty", 8) + name(mode) + name("None")
    return words(-1) + tags + words(1, 3) + b"no\0" + words(2) + bytes(16) + words(1) + b"\7" * 16 + b"more"


def package(packed, broken=None):
    head = lambda tables, chunks: (words(0x9E2A83C1, 536 | 43 << 16, 0, 5) + b"None\0" + words(0, *tables) + bytes(16) + words(1, 0, 0, 0) + words(3716, 0, int(packed), len(chunks))
                                   + b"".join(words(*c) for c in chunks))
    names = b"".join(words(len(n) + 1) + n.encode() + b"\0" + bytes(8) for n in NAMES)
    imports = b"".join(name("Core") + name("Class") + words(-1) + name(n) for n in ("ShaderCache", "Material"))
    size = len(head([0] * 7, [(0,) * 4] * packed))
    names_at, imports_at = size, size + len(names)
    exports_at = imports_at + len(imports)
    export_size = 40 + 4 + 12 + 4 + 4 + 4 + 20
    start = exports_at + 2 * export_size
    body = cache(start)
    glass = material("Core" if broken == "mode" else "BLEND_Additive")
    export = lambda kind, own, size, at: words(kind, 0, 0, NAMES.index(own), 0, 0, 0, 0, size, at) + words(1) + bytes(12) + words(0) + words(1, 9) + bytes(20)
    rest = names + imports + export(-1, "Shaders", len(body), start) + export(-2, "Glass", len(glass), start + len(body)) + body + glass
    if broken == "end":
        rest = rest[:-len(glass) - 40]
    tables = (len(NAMES), names_at, 2, exports_at, 2, imports_at, start)
    if not packed:
        return head(tables, []) + rest
    blocks = [rest[i:i + 200] for i in range(0, len(rest), 200)]
    stored = [literals(b) for b in blocks]
    if broken == "block":
        stored[1] = stored[1][:-3] + b"\x11\0\1"
    chunk = words(0x9E2A83C1, 200, sum(map(len, stored)), len(rest)) + b"".join(words(len(s), len(b)) for s, b in zip(stored, blocks)) + b"".join(stored)
    if broken == "same start":                                  # a second chunk that starts at the same place and says it is longer
        more = stored + [literals(bytes(200))] * 4
        lengths = [len(b) for b in blocks] + [200] * 4
        second = words(0x9E2A83C1, 200, sum(map(len, more)), sum(lengths)) + b"".join(words(len(s), n) for s, n in zip(more, lengths)) + b"".join(more)
        size = len(head([0] * 7, [(0,) * 4] * 2))
        at = tables[1]
        tables = (tables[0], at, 2, tables[3], 2, tables[5], at + sum(lengths))
        return head(tables, [(at, len(rest), size, len(chunk)), (at, sum(lengths), size + len(chunk), len(second))]) + chunk + second
    if broken == "huge":                                        # its tables end far behind all chunks
        tables = tables[:-1] + (0xF0000000,)
    return head(tables, [(names_at, len(rest), size, len(chunk))]) + chunk


class Packages(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        cls.program = os.path.join(cls.folder.name, "reader")
        with open(cls.program + ".cpp", "w") as f:
            f.write(PROGRAM)
        subprocess.run(["clang++", "-std=c++20", "-O1", "-g", "-fsanitize=address,undefined", "-I", ROOT + "/games/mirrors", cls.program + ".cpp", ROOT + "/games/mirrors/packages.cpp",
                        "-o", cls.program], check=True)

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def run_on(self, data):
        path = os.path.join(self.folder.name, "T.xxx")
        with open(path, "wb") as f:
            f.write(data)
        r = subprocess.run([self.program, path], capture_output=True, text=True)
        self.assertIn(r.returncode, (0, 1), r.stderr)
        return r.returncode, r.stdout.splitlines()

    def test_shaders_and_who_belongs_together(self):
        for packed in (False, True):
            code, lines = self.run_on(package(packed))
            self.assertEqual(code, 0, lines)
            self.assertEqual(lines, ["TBasePassVertexShaderFNoLightMapPolicyFNoDensityPolicy 0 20 a0", "TBasePassPixelShaderFNoLightMapPolicyNoSkyLight 1 24 a1", "FFilmPixelShader 1 28 a2",
                                     "TBasePassPixelShaderFOtherPolicySkyLight 1 32 a3", "FLocalVertexFactory: 0 1",
                                     "TBasePassVertexShaderFNoLightMapPolicyFNoDensityPolicy + TBasePassPixelShaderFNoLightMapPolicyNoSkyLight",
                                     "material 07 mode 3, of the mesh's shaders: 1", "holds Material", "holds ShaderCache"])

    def test_damaged_files_are_refused(self):
        whole = package(True)
        self.assertEqual(self.run_on(package(True, "block")), (1, ["T.xxx: a block cannot be unpacked"]))
        self.assertEqual(self.run_on(package(False, "end")), (1, ["T.xxx: it ends too early"]))
        self.assertEqual(self.run_on(package(True, "mode")), (1, ["T.xxx: a material of an unknown kind"]))
        self.assertEqual(self.run_on(b"nothing at all"), (1, ["T.xxx: not a package of this game"]))
        self.assertEqual(self.run_on(package(True, "huge")), (1, ["T.xxx: a part lies in no chunk"]))
        self.assertEqual(self.run_on(package(True, "same start"))[0], 1)
        for length in range(0, len(whole) - 1, 37):
            self.assertEqual(self.run_on(whole[:length])[0], 1, length)

    def test_every_kind_of_copy(self):
        test = os.path.join(self.folder.name, "lzo")
        with open(test + ".cpp", "w") as f:
            f.write(r'''
#include "packages.h"
#include <cassert>
#include <cstring>
#include <string>
static std::string run(std::string in, size_t size)
{
    std::string out(size, '.');
    return lzo_unpack((const uint8_t *)in.data(), in.size(), (uint8_t *)out.data(), size) ? out : "bad";
}
int main()
{
    using namespace std::string_literals;
    const std::string end("\x11\0\0", 3);
    assert(run("\x15""abcd" + end, 4) == "abcd");
    assert(run("\x15""abcd" "\x6C\0"s + end, 8) == "abcdabcd");                        // 4 bytes from 4 back
    assert(run("\x15""abcd" "\x21\0\0"s + end, 7) == "abcdddd");                       // 3 bytes, overlapping itself
    assert(run("\x15""abcd" "\x20\1\0\0"s + end, 4 + 34) == "abcd" + std::string(34, 'd'));
    assert(run("\x15""abcd" "\x21\1\0x"s + end, 8) == "abcddddx");                     // a literal after a copy
    assert(run("\x15""abcd" "\x21\1\0x" "\0\0"s + end, 10) == "abcddddxxx");           // 2 bytes after few literals
    assert(run("\x15""abcd" "\x6C\1"s + end, 8) == "bad");                             // from before the start
    assert(run("\x15""abcd" + end, 5) == "bad" && run("\x15""abcd" + end, 3) == "bad");
    assert(run("\x15""ab", 4) == "bad" && run("", 0) == "bad");
}
''')
        subprocess.run(["clang++", "-std=c++20", "-g", "-fsanitize=address,undefined", "-I", ROOT + "/games/mirrors", test + ".cpp", ROOT + "/games/mirrors/packages.cpp", "-o", test], check=True)
        subprocess.run([test], check=True)


if __name__ == "__main__":
    unittest.main()
