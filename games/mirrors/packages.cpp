// SPDX-License-Identifier: MIT
// Copyright (c) 2026 sanyokkua and contributors
#include "packages.h"
#include <algorithm>
#include <cstring>
#include <fstream>
#include <map>
#include <stdexcept>
#include <utility>

bool lzo_unpack(const uint8_t *data, size_t length, uint8_t *out, size_t size)
{
    const uint8_t *at = data, *const end = data + length;
    size_t written = 0;
    enum { START, FEW_LITERALS, MANY_LITERALS } before = START;
    auto byte = [&]() -> size_t { if (at >= end) throw std::out_of_range("lzo"); return *at++; };
    auto literals = [&](size_t n) {
        if ((size_t)(end - at) < n || size - written < n) throw std::out_of_range("lzo");
        memcpy(out + written, at, n), at += n, written += n;
    };
    auto long_length = [&](size_t base) { size_t v; while (!(v = byte())) base += 255; return base + v; };
    auto two_bytes = [&] { const size_t low = byte(); return low | byte() << 8; };
    try
    {
        if (length && *at > 17)
        {
            const size_t n = byte() - 17;
            literals(n), before = n < 4 ? FEW_LITERALS : MANY_LITERALS;
        }
        for (;;)
        {
            const size_t code = byte();
            size_t distance, count, after;                      // after: up to 3 literals that follow the copy
            if (code < 16 && before == START) { literals(code ? code + 3 : long_length(18)), before = MANY_LITERALS; continue; }
            if (code < 16) distance = (code >> 2) + (byte() << 2) + (before == MANY_LITERALS ? 2049 : 1), count = before == MANY_LITERALS ? 3 : 2, after = code & 3;
            else if (code < 32)
            {
                count = (code & 7 ? code & 7 : long_length(7)) + 2;
                const size_t v = two_bytes();
                distance = 16384 + ((code & 8) << 11) + (v >> 2), after = v & 3;
                if (distance == 16384) return at == end && written == size;             // the end mark
            }
            else if (code < 64)
            {
                count = (code & 31 ? code & 31 : long_length(31)) + 2;
                const size_t v = two_bytes();
                distance = (v >> 2) + 1, after = v & 3;
            }
            else count = code < 128 ? 3 + (code >> 5 & 1) : 5 + (code >> 5 & 3), distance = (byte() << 3) + (code >> 2 & 7) + 1, after = code & 3;
            if (distance > written || size - written < count) return false;
            for (; count; count--, written++) out[written] = out[written - distance];       // may overlap itself
            literals(after), before = after ? FEW_LITERALS : START;
        }
    }
    catch (const std::out_of_range &) { return false; }
}

namespace
{
constexpr uint32_t PACKAGE = 0x9E2A83C1, VERSION = 536;
constexpr uint8_t CONSOLE = 2;                                 // the platform's number

struct Bytes                                                    // big-endian, every read checked
{
    const uint8_t *data;
    size_t size, at = 0;
    const uint8_t *take(size_t n)
    {
        if (at > size || size - at < n) throw std::runtime_error("it ends too early");
        return data + std::exchange(at, at + n);
    }
    uint32_t word() { uint32_t v; memcpy(&v, take(4), 4); return __builtin_bswap32(v); }
    uint32_t count(size_t each) { const uint32_t n = word(); if (n > (size - at) / each) throw std::runtime_error("a list is too long"); return n; }
};

class Package                                                   // unpacks only the chunks that are asked for
{
public:
    explicit Package(const std::string &path) : file(path, std::ios::binary)
    {
        std::vector<uint8_t> head(1 << 16);
        file.read((char *)head.data(), (std::streamsize)head.size());
        head.resize((size_t)file.gcount()), file.clear();
        Bytes b{head.data(), head.size()};
        if (b.word() != PACKAGE || (b.word() & 0xFFFF) != VERSION) throw std::runtime_error("not a package of this game");
        b.word();
        const auto folder = (int32_t)b.word();
        b.take(folder < 0 ? (size_t)-(int64_t)folder * 2 : (size_t)folder), b.word();
        for (uint32_t *v : {&names, &names_at, &exports, &exports_at, &imports, &imports_at, &depends_at}) *v = b.word();
        b.take(16), b.take((size_t)b.count(12) * 12), b.take(8);
        const bool packed = b.word() != 0;
        for (uint32_t n = b.count(16); n; n--) { Chunk c; for (uint32_t *v : {&c.start, &c.size, &c.file_at, &c.file_size}) *v = b.word(); chunks.push_back(c); }
        if (packed == chunks.empty()) throw std::runtime_error("its list of chunks is wrong");
    }
    std::vector<uint8_t> read(size_t start, size_t size)
    {
        if (chunks.empty()) return raw(start, size);
        size_t held = 0;                                        // before the memory for it is taken: a damaged file may ask for gigabytes
        for (const Chunk &c : chunks) held += c.size;
        if (size > held) throw std::runtime_error("a part lies in no chunk");
        std::vector<uint8_t> out(size);
        size_t done = 0;
        for (const Chunk &c : chunks)
        {
            const size_t from = std::max<size_t>(start, c.start), to = std::min(start + size, (size_t)c.start + c.size);
            if (from >= to) continue;
            const std::vector<uint8_t> &all = unpacked(c);
            memcpy(&out[from - start], &all[from - c.start], to - from), done += to - from;
        }
        if (done != size) throw std::runtime_error("a part lies in no chunk");
        return out;
    }
    uint32_t names, names_at, exports, exports_at, imports, imports_at, depends_at;

private:
    struct Chunk { uint32_t start, size, file_at, file_size; };
    std::vector<uint8_t> raw(size_t start, size_t size)
    {
        if (size > 1u << 30) throw std::runtime_error("a part is too long");
        std::vector<uint8_t> out(size);
        file.clear(), file.seekg((std::streamoff)start);
        if (!file.read((char *)out.data(), (std::streamsize)size)) throw std::runtime_error("it ends too early");
        return out;
    }
    const std::vector<uint8_t> &unpacked(const Chunk &c)
    {
        const auto [slot, fresh] = cache.try_emplace(&c);
        if (!fresh) return slot->second;
        const std::vector<uint8_t> packed = raw(c.file_at, c.file_size);
        Bytes b{packed.data(), packed.size()};
        const uint32_t magic = b.word(), block = b.word();
        b.word();
        const uint32_t total = b.word();
        if (magic != PACKAGE || !block || total != c.size || total > 1u << 30) throw std::runtime_error("a chunk's head is wrong");
        std::vector<std::array<uint32_t, 2>> blocks((total + (size_t)block - 1) / block);
        for (auto &s : blocks) s[0] = b.word(), s[1] = b.word();
        std::vector<uint8_t> all(total);
        size_t at = 0;
        for (const auto &[length, size] : blocks)
        {
            if (size > total - at || !lzo_unpack(b.take(length), length, &all[at], size)) throw std::runtime_error("a block cannot be unpacked");
            at += size;
        }
        if (at != total) throw std::runtime_error("a chunk is too short");
        return slot->second = std::move(all);
    }
    std::ifstream file;
    std::vector<Chunk> chunks;
    std::map<const Chunk *, std::vector<uint8_t>> cache;     // the list of chunks never changes after the start
};

std::string name(const std::vector<std::string> &names, Bytes &b)
{
    const uint32_t index = b.word(), number = b.word();
    if (index >= names.size()) throw std::runtime_error("an unknown name");
    return number ? names[index] + "_" + std::to_string(number - 1) : names[index];
}

void read_cache(const std::vector<uint8_t> &bytes, uint32_t start, const std::vector<std::string> &names, PackageShaders &out)
{
    Bytes b{bytes.data(), bytes.size()};
    const auto go_to = [&](uint32_t place) {                    // places count from the package's start
        if (place < start || place - start < b.at || place - start > b.size) throw std::runtime_error("a shader's end is wrong");
        b.at = place - start;
    };
    b.take(13);                                                 // the object's own properties: none; the platform
    b.take((size_t)b.count(12) * 12), b.take((size_t)b.count(12) * 12);     // checksums of the shader and the mesh types
    std::map<std::array<uint8_t, 16>, uint32_t> by_id;
    const auto id = [&] { std::array<uint8_t, 16> v; memcpy(v.data(), b.take(16), 16); return v; };
    for (uint32_t n = b.count(34); n; n--)
    {
        PackageShader s;
        s.type = name(names, b), s.id = id();
        const uint32_t end = b.word();
        // Some classes (the films') write places of their parameters before the common part: 6 bytes each.
        const auto common = [&] { const uint8_t *c = b.take(10); b.at -= 10; return c[0] == CONSOLE && c[1] < 2 && c[6] == 0x10 && c[7] == 0x2A; };
        while (!common()) if (b.take(6); start + b.at > end) throw std::runtime_error("a shader of an unknown kind");
        const bool pixel = b.take(2)[1] == 1;
        const uint32_t size = b.word();
        const uint8_t *code = b.take(size);
        s.pixel = pixel, s.container.assign(code, code + size);
        by_id[s.id] = (uint32_t)out.shaders.size(), out.shaders.push_back(std::move(s));
        go_to(end);
    }
    const auto list = [&](MeshShaders &m) {
        for (uint32_t n = b.count(32); n; n--)
        {
            name(names, b);
            const auto found = by_id.find(id());
            name(names, b);
            if (found != by_id.end()) m.shaders.push_back(found->second);
        }
    };
    for (uint32_t materials = b.count(36); materials; materials--)
    {
        const Id material = id();
        b.take((size_t)b.count(32) * 32), b.take((size_t)b.count(44) * 44);     // switches and masks set in the material
        const uint32_t end = b.word();
        MeshShaders any;
        list(any);
        for (uint32_t n = b.count(12); n; n--)
        {
            MeshShaders m;
            list(m), m.mesh = name(names, b), m.material = material;
            if (!m.shaders.empty()) out.meshes.push_back(std::move(m));
        }
        go_to(end);
    }
}
// A material: its properties, of which only the blend mode matters here, then what the compiler left, with the id its shaders go by.
Material read_material(const std::vector<uint8_t> &bytes, const std::vector<std::string> &names)
{
    static const std::map<std::string, Blend> MODES = {{"BLEND_Opaque", Blend::Opaque}, {"BLEND_Masked", Blend::Masked}, {"BLEND_Translucent", Blend::Translucent},
                                                       {"BLEND_Additive", Blend::Additive}, {"BLEND_Modulate", Blend::Modulate}};
    Bytes b{bytes.data(), bytes.size()};
    Material m = {{}, Blend::Opaque};
    b.take(4);
    for (std::string property; (property = name(names, b)) != "None";)
    {
        const std::string type = name(names, b);
        const uint32_t size = b.word();
        b.take(4);
        if (type == "BoolProperty") { b.take(4); continue; }
        if (type == "StructProperty") b.take(8);
        Bytes value{b.take(size), size};
        if (property != "BlendMode") continue;
        const auto mode = MODES.find(name(names, value));
        if (mode == MODES.end()) throw std::runtime_error("a material of an unknown kind");
        m.blend = mode->second;
    }
    for (uint32_t n = b.count(4); n; n--)                       // messages
    {
        const auto length = (int32_t)b.word();
        b.take(length < 0 ? (size_t)-(int64_t)length * 2 : (size_t)length);
    }
    b.take((size_t)b.count(8) * 8), b.take(4);                  // how its textures depend on each other
    memcpy(m.id.data(), b.take(16), 16);
    return m;
}
}   // namespace

bool belongs_together(const std::string &vertex, const std::string &pixel)
{
    // "TBasePass" + "PixelShader" + "FNoLightMapPolicy" + "SkyLight" goes with "TBasePass" + "VertexShader" + "FNoLightMapPolicy" + the fog's kind.
    static const std::string P = "PixelShader", V = "VertexShader";
    const size_t at = pixel.find(P);
    if (at == std::string::npos) return false;
    std::string kind = pixel.substr(at + P.size());
    for (const char *end : {"NoSkyLight", "SkyLight"})
        if (kind.ends_with(end)) { kind.resize(kind.size() - strlen(end)); break; }
    return vertex.starts_with(pixel.substr(0, at) + V + kind);
}

bool read_package_shaders(const std::string &path, PackageShaders &out, std::string &error)
{
    out = {};
    try
    {
        Package package(path);
        if (package.names_at > package.imports_at || package.imports_at > package.exports_at || package.exports_at > package.depends_at) throw std::runtime_error("its tables are out of order");
        const std::vector<uint8_t> head = package.read(package.names_at, package.depends_at - package.names_at);
        Bytes b{head.data(), head.size()};
        std::vector<std::string> names;
        for (uint32_t n = package.names; n; n--)
        {
            const auto length = (int32_t)b.word();
            if (length < 0) b.take((size_t)-(int64_t)length * 2), names.emplace_back("?");       // no shader's name
            else
            {
                const char *text = (const char *)b.take((size_t)length);
                names.emplace_back(text, strnlen(text, (size_t)length));
            }
            b.take(8);
        }
        if (b.at > package.imports_at - package.names_at) throw std::runtime_error("its tables overlap");
        b.at = package.imports_at - package.names_at;
        std::vector<std::string> classes;
        for (uint32_t n = package.imports; n; n--) b.take(20), classes.push_back(name(names, b));
        if (b.at > package.exports_at - package.names_at) throw std::runtime_error("its tables overlap");
        b.at = package.exports_at - package.names_at;
        for (uint32_t n = package.exports; n; n--)
        {
            const auto type = (int32_t)b.word();
            b.take(8);
            const std::string own = name(names, b);
            b.take(12);
            const uint32_t size = b.word(), start = b.word();
            b.take((size_t)b.count(12) * 12), b.take(4);
            b.take((size_t)b.count(4) * 4), b.take(20);
            if (type >= 0 || (size_t)-(int64_t)type > classes.size()) continue;
            const std::string &is = classes[(size_t)(-(int64_t)type - 1)];
            if (own.starts_with("Default__")) continue;
            out.holds.insert(is);
            if (is == "ShaderCache") read_cache(package.read(start, size), start, names, out);
            else if (is == "Material" || is == "DecalMaterial") out.materials.push_back(read_material(package.read(start, size), names));
        }
        return true;
    }
    catch (const std::exception &e) { return error = path.substr(path.rfind('/') + 1) + ": " + e.what(), false; }
}
