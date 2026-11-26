#include "LuuTruGame.h"

#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <iomanip>
#include <sstream>
#include <string>

std::filesystem::path LuuTruGame::thuMucDuLieu()
{
    char* local = nullptr;
    std::size_t doDai = 0;
    _dupenv_s(&local, &doDai, "LOCALAPPDATA");
    if (local && doDai > 1)
    {
        const auto ketQua = std::filesystem::path(local) / "XianxiaXiangqi";
        std::free(local);
        return ketQua;
    }
    std::free(local);
    return std::filesystem::current_path() / "XianxiaXiangqiData";
}

std::filesystem::path LuuTruGame::tepLuuTuongThichCu()
{
    return thuMucDuLieu() / "savegame.txt";
}

std::filesystem::path LuuTruGame::thuMucVanLuu()
{
    return thuMucDuLieu() / "saves";
}

std::filesystem::path LuuTruGame::tepCaiDat()
{
    return thuMucDuLieu() / "settings.cfg";
}

std::vector<std::filesystem::path> LuuTruGame::lietKeVanLuu()
{
    std::vector<std::filesystem::path> ketQua;
    if (std::filesystem::exists(tepLuuTuongThichCu())) ketQua.push_back(tepLuuTuongThichCu());

    std::error_code loi;
    if (std::filesystem::exists(thuMucVanLuu(), loi))
    {
        for (const auto& muc : std::filesystem::directory_iterator(thuMucVanLuu(), loi))
        {
            if (loi || !muc.is_regular_file()) continue;
            const auto duoi = muc.path().extension();
            if (duoi == ".txt" || duoi == ".save") ketQua.push_back(muc.path());
        }
    }

    std::sort(ketQua.begin(), ketQua.end(), [](const auto& a, const auto& b)
    {
        std::error_code loiA, loiB;
        const auto lucA = std::filesystem::last_write_time(a, loiA);
        const auto lucB = std::filesystem::last_write_time(b, loiB);
        if (loiA != loiB) return !loiA;
        if (loiA && loiB) return a.native() < b.native();
        return lucA > lucB;
    });
    return ketQua;
}

std::filesystem::path LuuTruGame::taoTepVanLuuMoi()
{
    std::error_code loi;
    std::filesystem::create_directories(thuMucVanLuu(), loi);
    const std::time_t luc = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
    std::tm gio{};
    localtime_s(&gio, &luc);
    std::ostringstream ten;
    ten << "van-" << std::put_time(&gio, "%Y%m%d-%H%M%S");
    std::filesystem::path tep = thuMucVanLuu() / (ten.str() + ".txt");
    for (int i = 2; std::filesystem::exists(tep); ++i)
        tep = thuMucVanLuu() / (ten.str() + "-" + std::to_string(i) + ".txt");
    return tep;
}
