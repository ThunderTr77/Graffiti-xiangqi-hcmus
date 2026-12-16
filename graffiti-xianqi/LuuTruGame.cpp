#include "LuuTruGame.h"

#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <iomanip>
#include <sstream>
#include <string>

std::filesystem::path LuuTruGame::thuMucDuLieu()
{
    wchar_t* local = nullptr;
    std::size_t doDai = 0;
    _wdupenv_s(&local, &doDai, L"LOCALAPPDATA");
    const bool coAppData = local && doDai > 1;
    const auto goc = coAppData ? std::filesystem::path(local) : std::filesystem::current_path();
    std::free(local);
    const auto moi = goc / (coAppData ? "GraffitiXianqi" : "GraffitiXianqiData");
    // Giữ ván lưu và cài đặt của người chơi đã cài bản cũ.
    const auto cu = goc / (coAppData ? "XianxiaXiangqi" : "XianxiaXiangqiData");
    std::error_code loi;
    if (!std::filesystem::exists(moi, loi) && std::filesystem::is_directory(cu, loi)) return cu;
    return moi;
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

std::vector<ThongTinVanLuu> LuuTruGame::docDanhSachVanLuu()
{
    std::vector<ThongTinVanLuu> ketQua;
    for (const auto& tep : lietKeVanLuu())
    {
        ThongTinVanLuu thongTin;
        thongTin.tep = tep;
        thongTin.ten = tep.stem().u8string();

        BoDieuKhienVan van;
        std::string loi;
        thongTin.hopLe = van.tai(tep, loi);
        if (thongTin.hopLe)
        {
            if (!van.tenVan().empty()) thongTin.ten = van.tenVan();
            thongTin.ngayLuu = van.ngayLuu();
            thongTin.ketQua = van.ketQua();
            thongTin.cheDo = van.cheDo();
            thongTin.tenDo = van.tenDo();
            thongTin.tenXanh = van.tenXanh();
            thongTin.soNuoc = static_cast<int>(van.lichSu().size());
        }

        if (thongTin.ngayLuu.empty())
        {
            std::error_code loiThoiGian;
            const auto lucTep = std::filesystem::last_write_time(tep, loiThoiGian);
            if (!loiThoiGian)
            {
                const auto lucHeThong = std::chrono::time_point_cast<std::chrono::system_clock::duration>(
                    lucTep - std::filesystem::file_time_type::clock::now() +
                    std::chrono::system_clock::now());
                const std::time_t luc = std::chrono::system_clock::to_time_t(lucHeThong);
                std::tm gio{};
                localtime_s(&gio, &luc);
                std::ostringstream ngay;
                ngay << std::put_time(&gio, "%Y-%m-%d %H:%M");
                thongTin.ngayLuu = ngay.str();
            }
        }
        ketQua.push_back(std::move(thongTin));
    }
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
