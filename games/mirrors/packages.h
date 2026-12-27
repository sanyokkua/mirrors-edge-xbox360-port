// SPDX-License-Identifier: MIT
// Copyright (c) 2026 sanyokkua and contributors
// The game's cooked packages (*.xxx), as far as the shaders in them go: each package carries every shader it draws with, and for every
// material and kind of mesh the vertex and pixel shaders that belong together. The layout: docs/PORTING-mirrors.md, "Packages".
#pragma once
#include <array>
#include <cstdint>
#include <set>
#include <string>
#include <vector>

using Id = std::array<uint8_t, 16>;

struct PackageShader
{
    std::string type;                       // the shader's class, for example "FVelocityVertexShader"
    Id id;
    bool pixel;
    std::vector<uint8_t> container;         // for gpu::read_container()
};
struct MeshShaders { std::string mesh; std::vector<uint32_t> shaders; Id material; };     // a kind of mesh, and indices into `shaders`
enum class Blend : uint8_t { Opaque, Masked, Translucent, Additive, Modulate };
struct Material { Id id; Blend blend; };                                                  // also of materials whose shaders lie in another package
struct PackageShaders
{
    std::vector<PackageShader> shaders;
    std::vector<MeshShaders> meshes;                                            // of all materials
    std::vector<Material> materials;
    std::set<std::string> holds;                                                // the classes of its objects, without the classes' own examples
};

// One LZO1X block. False: damaged, or not exactly `size` bytes long.
bool lzo_unpack(const uint8_t *data, size_t length, uint8_t *out, size_t size);
// False: the file is damaged, `error` says how. A package without shaders gives none.
bool read_package_shaders(const std::string &path, PackageShaders &out, std::string &error);
// The vertex shader type that goes with a pixel shader type of the same material and mesh; empty for one that has no partner by name.
bool belongs_together(const std::string &vertex, const std::string &pixel);
