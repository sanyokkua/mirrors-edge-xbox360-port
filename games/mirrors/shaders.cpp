// SPDX-License-Identifier: MIT
// Copyright (c) 2026 sanyokkua and contributors
// What this game draws with, read from the player's own files for gpu/prepare.h: every shader of its packages, paired by material and
// kind of mesh. There are some 29,000 pairs, so each is made only for the states its class is drawn in, as the engine's passes were
// seen to use them. Vertex shaders are made in open form: no layout is needed. docs/PORTING-mirrors.md, "Graphics made ready ahead".
#include <algorithm>
#include <atomic>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <map>
#include <mutex>
#include <set>
#include <thread>

#include "gpu/prepare.h"
#include "gpu/shader_msl.h"
#include "packages.h"
#include "x360.h"

namespace
{
constexpr uint32_t OPAQUE = 0x00010001, ADDED = 0x01000101, MIXED = 0x01000706, MULTIPLIED = 0x01000008, SHADED = 0x00010008, FOG = 0x00010601, SUMMED = 0x01010101;       // the engine's blend modes
constexpr uint32_t DIRECT3D_VERTEX = 0x820F9F78, DIRECT3D_PIXEL = 0x820F74DC;
constexpr uint8_t BYTES = 1, SCENE = 2, TEN_BITS = 8;              // DrawStates::formats
using gpu::DrawStates, gpu::DiscShader;

bool starts(const std::string &s, const char *with) { return s.starts_with(with); }

bool has(const std::string &s, const char *part) { return s.find(part) != std::string::npos; }

// Views of the developers' tools.
bool unused(const std::string &type)
{
    return starts(type, "FTextureDensity") || starts(type, "FLightmapTextureDensity") || starts(type, "FShaderComplexity") || starts(type, "FNULL");
}
// Shaders for things that no package holds are never drawn. EVERYTHING: not known yet.
using Classes = std::set<std::string>;
const Classes EVERYTHING;
bool drawable(const std::string &type, const std::string &mesh, const Classes &package, const Classes &disc)
{
    if (has(type, "FShadowTexturePolicy")) return &package == &EVERYTHING || package.count("ShadowMap2D");
    if (has(type, "FShadowVertexBufferPolicy")) return &package == &EVERYTHING || package.count("ShadowMap1D");
    if (&disc == &EVERYTHING) return true;
    if (has(type, "FConstantDensityPolicy")) return disc.count("FogVolumeConstantDensityComponent");
    if (has(type, "FLinearHalfspaceDensityPolicy")) return disc.count("FogVolumeLinearHalfspaceDensityComponent");
    if (has(type, "FSphereDensityPolicy")) return disc.count("FogVolumeSphericalDensityComponent");
    if (starts(mesh, "FTerrain")) return disc.count("Terrain");
    return true;
}

struct Use { DrawStates states; std::vector<uint32_t> blends; };
// `modes`: the blend modes (1 << Blend) of the materials the pair belongs to.
constexpr uint8_t SOLID = 1 << (int)Blend::Opaque | 1 << (int)Blend::Masked, EVERY = 31;
std::vector<Use> uses(const std::string &pixel, const std::string &mesh, uint8_t modes)
{
    const DrawStates solid = {.samples = 1 | 2, .depth = 2, .masks = 2, .formats = SCENE, .alpha_test = false, .depth_only = false, .any_texture = true};
    DrawStates light = solid, depth = solid;
    light.samples = 1;
    depth.depth_only = true, depth.masks = 0;
    std::vector<uint32_t> through;                              // of those that are not solid
    if (modes & 1 << (int)Blend::Translucent) through.push_back(MIXED);
    if (modes & 1 << (int)Blend::Additive) through.push_back(ADDED);
    if (modes & 1 << (int)Blend::Modulate) through.push_back(MULTIPLIED);
    if (starts(pixel, "TBasePass"))
    {
        std::vector<Use> all;
        if (modes & SOLID) all.push_back({solid, {OPAQUE}});
        if (modes & SOLID && starts(mesh, "FGPUSkin"))          // people: their depth once more in the picture of one sample, colour switched off
        {
            depth.samples = 1;
            all.push_back({depth, {OPAQUE}});
        }
        if (!through.empty()) all.push_back({light, through});
        if (mesh == "FLocalVertexFactory" && pixel.ends_with("NoLightMapPolicyNoSkyLight"))        // materials of the menus
        {
            DrawStates menu = {.samples = 1, .depth = 1, .masks = 2, .formats = BYTES, .alpha_test = false, .depth_only = false, .any_texture = true};
            if (!through.empty()) all.push_back({menu, through});
            menu.masks = 1;
            if (modes & SOLID) all.push_back({menu, {OPAQUE}});
            menu.depth = 2, menu.formats = SCENE;               // and a few in the scene
            if (modes & SOLID) all.push_back({menu, {OPAQUE}});
        }
        return all;
    }
    if (starts(pixel, "TDistortionMesh"))
    {
        light.formats = BYTES;
        return {{light, {SUMMED}}};
    }
    if (starts(pixel, "TFogIntegral") || starts(pixel, "FFogVolume")) return {{light, {OPAQUE, ADDED}}};
    if (!(modes & SOLID)) return {};                            // what follows is drawn of solid ones only
    if (starts(pixel, "FDepthOnly") || starts(pixel, "FShadowDepth")) return {{depth, {OPAQUE}}};
    if (starts(pixel, "TLight")) return {{light, {ADDED}}};
    if (starts(pixel, "FModShadowMesh"))                        // marks what a shadow falls on: no colour, through the fixed alpha test
    {
        depth.samples = 1, depth.alpha_test = true;             // in a pass of its own, or in the scene's
        return {{depth, {OPAQUE}}};
    }
    if (starts(pixel, "FVelocity"))
    {
        light.formats = BYTES | SCENE;
        return {{light, {OPAQUE}}};
    }
    return {{light, {OPAQUE, ADDED}}};
}

// A pixel shader outside of the materials: the class of the vertex shader it is drawn with, and its states.
struct Effect { std::string vertex; std::vector<Use> uses; };
Effect effect(const std::string &pixel)
{
    const DrawStates flat = {.samples = 1, .depth = 1 | 2, .masks = 2, .formats = BYTES | SCENE | TEN_BITS, .alpha_test = false, .depth_only = false, .any_texture = true};
    DrawStates colours = flat, scene = flat;
    colours.masks = 1 | 2;
    scene.depth = 2, scene.formats = SCENE;
    const Use whole = {flat, {OPAQUE}};
    colours.samples = 1 | 2;                                    // shapes are also drawn into the scene
    if (starts(pixel, "FSimpleElement")) return {"FSimpleElementVertexShader", {{colours, {OPAQUE, MIXED, ADDED, MULTIPLIED}}}};
    if (pixel.ends_with("QualityShaderName"))                        // a projection of modulated shadows
    {
        scene.formats = BYTES | SCENE;
        return {"FModShadowProjectionVertexShader", {{scene, {MULTIPLIED, SHADED}}}};
    }
    if (has(pixel, "MotionBlur")) return {starts(pixel, "FTd") ? "FTdMotionBlurVertexShader" : "FMotionBlurVertexShader", {{colours, {OPAQUE}}}};
    if (starts(pixel, "THeightFog")) return {"THeightFogVertexShader" + pixel.substr(strlen("THeightFogPixelShader")), {{[&] { DrawStates s = scene; return s.masks = 1, s; }(), {FOG}}}};
    if (starts(pixel, "TModShadowVolume")) return {"FModShadowVolumeVertexShader", {{scene, {MULTIPLIED}}}};
    if (starts(pixel, "TBranchingPCFModProjection") || starts(pixel, "TModShadowProjection")) return {"FModShadowProjectionVertexShader", {{scene, {MULTIPLIED}}}};
    if (starts(pixel, "TShadowProjection")) return {"FShadowProjectionVertexShader", {{scene, {OPAQUE, MULTIPLIED}}}};
    if (starts(pixel, "FLightFunction")) return {"FLightFunctionVertexShader", {{scene, {MULTIPLIED, ADDED}}}};
    if (starts(pixel, "FBink")) return {"FScreenVertexShader", {{flat, {OPAQUE, MIXED}}}};
    if (starts(pixel, "TEdgePreservingFilter")) return {"FEdgePreservingFilterVertexShader", {whole}};
    if (starts(pixel, "TAmbientOcclusion") || starts(pixel, "TAOApply")) return {"FAmbientOcclusionVertexShader", {{flat, {OPAQUE, MULTIPLIED, MIXED}}}};
    if (starts(pixel, "FUberPostProcessBlend")) return {"FDOFAndBloomBlendVertexShader", {whole}};
    if (starts(pixel, "FTdToneMap") || starts(pixel, "FTdClear")) return {"FTdToneMappingVertexShader", {whole}};
    if (starts(pixel, "TTdUIBlurGather")) return {"TDOFAndBloomGatherVertexShader" + pixel.substr(pixel.find('<')), {whole}};
    if (starts(pixel, "FGammaCorrection") || starts(pixel, "FTdUI") || starts(pixel, "FScreen")) return {"FScreenVertexShader", {{flat, {OPAQUE, MIXED}}}};
    std::string own = pixel;                                    // the others go by the same name
    const size_t at = own.find("PixelShader");
    if (at == std::string::npos) return {};
    own.replace(at, strlen("PixelShader"), "VertexShader");
    return {own, {whole}};
}
}   // namespace

bool gpu::port_draw_recipe(const std::string &game_dir, const std::string &image_dir, DrawRecipe &recipe, std::string &error)
{
    namespace fs = std::filesystem;
    std::vector<std::string> files;
    std::error_code ec;
    for (fs::recursive_directory_iterator at(game_dir, ec), end; !ec && at != end; at.increment(ec))
        if (at->path().extension() == ".xxx") files.push_back(at->path().string());
    if (ec) return error = "the game's folder cannot be read: " + ec.message(), false;
    if (files.empty()) return error = "the game's packages are missing", false;
    std::sort(files.begin(), files.end());

    // Every shader once, by its code; the pairs of all packages, each with its states.
    struct Kept { DiscShader shader; std::vector<uint32_t> code; };     // code: a vertex shader's open form
    std::map<Id, Kept> shaders;
    std::map<std::string, std::set<Id>> plain[2];                       // outside of materials: by class, vertex and pixel
    struct Drawn { std::string pixel, vertex, mesh; std::set<Id> materials; };
    std::map<Id, uint8_t> modes;
    std::set<std::string> disc;                                         // the classes of all objects on it
    std::map<std::pair<Id, Id>, Drawn> pairs;
    std::mutex lock;
    std::atomic<size_t> next{0};
    std::string problem;
    const auto work = [&] {
        for (size_t i; (i = next++) < files.size();)
        {
            PackageShaders p;
            std::string why;
            if (!read_package_shaders(files[i], p, why))
            {
                std::lock_guard guard(lock);
                problem = files[i] + ": " + why;
                continue;
            }
            std::vector<bool> in_mesh(p.shaders.size());
            std::map<std::pair<Id, Id>, Drawn> own;
            for (const MeshShaders &m : p.meshes)
            {
                for (uint32_t s : m.shaders) in_mesh[s] = true;
                for (uint32_t a : m.shaders)
                    for (uint32_t b : m.shaders)
                    {
                        const PackageShader &v = p.shaders[a], &q = p.shaders[b];
                        if (v.pixel || !q.pixel || unused(q.type) || !drawable(q.type, m.mesh, p.holds, EVERYTHING)) continue;
                        if (!belongs_together(v.type, q.type) && !(starts(q.type, "FDepthOnly") && starts(v.type, "TDepthOnly"))) continue;
                        Drawn &drawn = own[{v.id, q.id}];
                        drawn.pixel = q.type, drawn.vertex = v.type, drawn.mesh = m.mesh, drawn.materials.insert(m.material);
                    }
            }
            std::lock_guard guard(lock);
            for (size_t s = 0; s < p.shaders.size(); s++)
            {
                const PackageShader &shader = p.shaders[s];
                if (!in_mesh[s] && !unused(shader.type)) plain[shader.pixel][shader.type].insert(shader.id);
                const auto [at, added] = shaders.try_emplace(shader.id);
                if (!added) continue;
                if (!read_container(shader.container.data(), shader.container.size(), at->second.shader)) { problem = files[i] + ": a damaged shader"; continue; }
                at->second.code = shader.pixel ? at->second.shader.code : open_form(at->second.shader);
            }
            for (const auto &[pair, drawn] : own)
            {
                Drawn &all = pairs[pair];
                all.pixel = drawn.pixel, all.vertex = drawn.vertex, all.materials.insert(drawn.materials.begin(), drawn.materials.end());
                if (all.mesh != "FLocalVertexFactory") all.mesh = drawn.mesh;
            }
            disc.insert(p.holds.begin(), p.holds.end());
            for (const Material &m : p.materials) modes[m.id] |= 1 << (int)m.blend;
        }
    };
    std::vector<std::thread> workers;
    for (uint32_t i = 0; i < std::clamp(std::thread::hardware_concurrency(), 2u, 8u); i++) workers.emplace_back(work);
    for (std::thread &t : workers) t.join();
    if (!problem.empty()) return error = problem, false;
    if (pairs.empty()) return error = "no shaders were found in the game's packages", false;

    size_t closed = 0;
    std::set<Id> depth_pass;                                            // solid meshes: the plain base pass' vertex shader, without a pixel shader
    const auto add = [&](const Kept &v, const Kept &p, const Use &use) {
        if (v.code.empty() || p.code.empty()) { closed++; return; }
        recipe.pairs.push_back({.vertex = v.code, .pixel = p.code, .blends = use.blends, .generated = p.shader.generated, .states = use.states});
    };
    for (const auto &[pair, drawn] : pairs)
    {
        if (!drawable(drawn.vertex, drawn.mesh, EVERYTHING, disc)) continue;
        if (drawn.vertex == "TBasePassVertexShaderFNoLightMapPolicyFNoDensityPolicy" && depth_pass.insert(pair.first).second)
            recipe.pairs.push_back({.vertex = shaders.at(pair.first).code, .states = {.samples = 1 | 2, .depth = 2, .formats = BYTES | SCENE}});
        uint8_t all = 0;
        for (const Id &m : drawn.materials) all |= modes.count(m) ? modes[m] : EVERY;       // no package holds the material: any
        for (const Use &use : uses(drawn.pixel, drawn.mesh, all)) add(shaders.at(pair.first), shaders.at(pair.second), use);
    }

    // Post effects, shapes of the interface, movies: each pixel shader with the vertex shader it is drawn with.
    for (const auto &[pixel, ids] : plain[1])
    {
        const Effect e = effect(pixel);
        const auto vertices = plain[0].find(e.vertex);
        if (vertices == plain[0].end()) { x360_log("game", "no vertex shader for %s", pixel.c_str()); continue; }
        for (const Id &v : vertices->second)
            for (const Id &p : ids)
                for (const Use &use : e.uses) add(shaders.at(v), shaders.at(p), use);
    }
    for (const auto &[vertex, ids] : plain[0])                          // occlusion tests, shadow volumes
        for (const Id &v : ids) recipe.pairs.push_back({.vertex = shaders.at(v).code, .states = {.samples = 1 | 2, .depth = 2, .formats = BYTES | SCENE}});

    // Direct3D's own, for clears and copies, inside the program.
    std::ifstream f(image_dir + "/image.bin", std::ios::binary);
    const std::vector<uint8_t> image{std::istreambuf_iterator<char>(f), {}};
    if (image.size() < std::max(DIRECT3D_VERTEX + 27 * 4, DIRECT3D_PIXEL + 9 * 4) - 0x82000000) return error = "the program's image cannot be read", false;
    const auto code = [&](uint32_t address, uint32_t dwords) {
        std::vector<uint32_t> w(dwords);
        memcpy(w.data(), &image[address - 0x82000000], dwords * 4);
        for (uint32_t &v : w) v = __builtin_bswap32(v);
        return w;
    };
    recipe.pairs.push_back({.vertex = without_rest(normal_form(code(DIRECT3D_VERTEX, 27))), .pixel = without_rest(code(DIRECT3D_PIXEL, 9)), .rectangle = true, .states = {.masks = 2, .alpha_test = false}});

    for (const auto &[id, s] : shaders) if (!s.shader.pixel) recipe.originals.push_back(s.shader);
    recipe.blends = {OPAQUE};
    recipe.float_scene = recipe.ten_bit = true;
    x360_log("game", "%zu packages, %zu shaders, %zu pairs of materials, %zu in all; %zu without an open form", files.size(), shaders.size(), pairs.size(), recipe.pairs.size(), closed);
    return true;
}
