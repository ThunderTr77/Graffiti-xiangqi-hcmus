#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif

#ifndef _WIN32
#error "DuongDanTaiNguyen requires Windows."
#endif

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include "DuongDanTaiNguyen.h"

#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <string>
#include <unordered_set>
#include <vector>

namespace DuongDanTaiNguyen
{
namespace
{
const std::filesystem::path TepChungThuc =
    std::filesystem::path(L"asset") / L"game" / L"branding" / L"logo-emblem.png";

std::filesystem::path duongDanExe()
{
    std::wstring boDem(32768, L'\0');
    const DWORD doDai = GetModuleFileNameW(nullptr, boDem.data(), static_cast<DWORD>(boDem.size()));
    if (doDai == 0 || doDai >= boDem.size()) return {};
    boDem.resize(doDai);
    return std::filesystem::path(boDem);
}

std::vector<std::filesystem::path> tuDayLenGoc(std::filesystem::path batDau)
{
    std::vector<std::filesystem::path> ketQua;
    std::error_code loi;
    batDau = std::filesystem::absolute(batDau, loi);
    if (loi) return ketQua;
    while (true)
    {
        ketQua.push_back(batDau.lexically_normal());
        const auto cha = batDau.parent_path();
        if (cha == batDau) break;
        batDau = cha;
    }
    return ketQua;
}

std::optional<std::filesystem::path> thuUngVien(const std::filesystem::path& ungVien)
{
    std::error_code loi;
    auto tuyetDoi = std::filesystem::absolute(ungVien, loi).lexically_normal();
    if (loi) return std::nullopt;
    if (std::filesystem::is_regular_file(tuyetDoi / TepChungThuc, loi) && !loi) return tuyetDoi;
    loi.clear();
    // XIANGQI_ASSET_DIR cung co the tro thang vao asset/.
    if (tuyetDoi.filename() == L"asset" &&
        std::filesystem::is_regular_file(tuyetDoi / TepChungThuc.lexically_relative(L"asset"), loi) && !loi)
        return tuyetDoi.parent_path();
    return std::nullopt;
}
}

std::optional<std::filesystem::path> timThuMucTaiNguyen() noexcept
{
    try
    {
        std::vector<std::filesystem::path> ungVien;
        wchar_t* bien = nullptr;
        std::size_t doDai = 0;
        if (_wdupenv_s(&bien, &doDai, L"XIANGQI_ASSET_DIR") == 0 && bien && *bien)
            ungVien.emplace_back(bien);
        std::free(bien);

        const auto exe = duongDanExe();
        if (!exe.empty())
        {
            auto danhSach = tuDayLenGoc(exe.parent_path());
            ungVien.insert(ungVien.end(), danhSach.begin(), danhSach.end());
        }
        std::error_code loi;
        const auto hienTai = std::filesystem::current_path(loi);
        if (!loi)
        {
            auto danhSach = tuDayLenGoc(hienTai);
            ungVien.insert(ungVien.end(), danhSach.begin(), danhSach.end());
        }

        std::unordered_set<std::wstring> daThu;
        std::vector<std::filesystem::path> thatBai;
        for (const auto& duongDan : ungVien)
        {
            std::error_code loiTuyetDoi;
            const auto tuyetDoi = std::filesystem::absolute(duongDan, loiTuyetDoi).lexically_normal();
            if (loiTuyetDoi || !daThu.insert(tuyetDoi.native()).second) continue;
            if (auto ketQua = thuUngVien(tuyetDoi)) return ketQua;
            thatBai.push_back(tuyetDoi / TepChungThuc);
        }

        std::cerr << "[DuongDanTaiNguyen] Khong tim thay asset. Cac tep da thu:\n";
        for (const auto& tep : thatBai) std::cerr << "  - " << tep.u8string() << '\n';
        std::cerr << "[DuongDanTaiNguyen] Hay dat XIANGQI_ASSET_DIR tro vao project hoac asset/.\n";
    }
    catch (...)
    {
        std::cerr << "[DuongDanTaiNguyen] Loi khong xac dinh khi tim asset.\n";
    }
    return std::nullopt;
}

std::filesystem::path layThuMucTaiNguyen()
{
    const auto ketQua = timThuMucTaiNguyen();
    if (!ketQua) throw std::runtime_error("Khong tim thay asset; xem stderr de biet duong dan da thu.");
    return *ketQua;
}
}
