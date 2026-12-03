#pragma once

#include <filesystem>
#include <fstream>
#include <limits>
#include <vector>
#include <raylib.h>

inline std::vector<unsigned char> docTepUnicode(const std::filesystem::path& tep)
{
    std::ifstream in(tep, std::ios::binary | std::ios::ate);
    if (!in) return {};
    const std::streamoff size = in.tellg();
    if (size <= 0 || size > std::numeric_limits<int>::max()) return {};
    std::vector<unsigned char> data(static_cast<std::size_t>(size));
    in.seekg(0);
    if (!in.read(reinterpret_cast<char*>(data.data()), size)) return {};
    return data;
}

inline Texture2D taiTextureUnicode(const std::filesystem::path& tep)
{
    const auto data = docTepUnicode(tep);
    if (data.empty()) return {};
    const auto duoi = tep.extension().u8string();
    Image anh = LoadImageFromMemory(duoi.c_str(), data.data(), static_cast<int>(data.size()));
    if (!anh.data) return {};
    Texture2D texture = LoadTextureFromImage(anh);
    UnloadImage(anh);
    return texture;
}
