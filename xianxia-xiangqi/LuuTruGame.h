#pragma once

#include <filesystem>
#include <vector>

class LuuTruGame
{
public:
    static std::filesystem::path thuMucDuLieu();
    static std::filesystem::path tepLuuTuongThichCu();
    static std::filesystem::path thuMucVanLuu();
    static std::filesystem::path tepCaiDat();
    static std::vector<std::filesystem::path> lietKeVanLuu();
    static std::filesystem::path taoTepVanLuuMoi();
};
