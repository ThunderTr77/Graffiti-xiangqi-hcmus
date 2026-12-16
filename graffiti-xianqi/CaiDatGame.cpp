#include "CaiDatGame.h"

#include <algorithm>
#include <fstream>

void CaiDatGame::macDinh()
{
    ngonNgu = NgonNgu::TiengViet;
    amLuongNhac = 0.55f;
    amLuongHieuUng = 0.80f;
    batNhac = true;
    batHieuUng = true;
    skin = SkinBanCo::Graffiti;
    latBanCo = false;
    tapTrung = false;
    giayMoiBen = 600;
    mucDoMay = MucDoMay::TrungBinh;
}

bool CaiDatGame::tai(const std::filesystem::path& tep)
{
    std::ifstream in(tep);
    if (!in) return false;

    int ngonNguSo = 0;
    if (!(in >> ngonNguSo)) return false;
    tapTrung = false; // Các phiên bản cũ chưa có tùy chọn này.

    // Tương thích với settings.cfg cũ chỉ chứa một dòng ngôn ngữ.
    float nhac = amLuongNhac;
    float hieuUng = amLuongHieuUng;
    int nhacBat = batNhac ? 1 : 0;
    int hieuUngBat = batHieuUng ? 1 : 0;
    if (in >> nhac >> hieuUng >> nhacBat >> hieuUngBat)
    {
        amLuongNhac = std::clamp(nhac, 0.0f, 1.0f);
        amLuongHieuUng = std::clamp(hieuUng, 0.0f, 1.0f);
        batNhac = nhacBat != 0;
        batHieuUng = hieuUngBat != 0;

        int skinSo = static_cast<int>(skin);
        int lat = latBanCo ? 1 : 0;
        int giay = giayMoiBen;
        int mucDo = static_cast<int>(mucDoMay);
        if (in >> skinSo >> lat >> giay >> mucDo)
        {
            skinSo = std::clamp(skinSo, 0, static_cast<int>(SkinBanCo::SoLuong) - 1);
            skin = static_cast<SkinBanCo>(skinSo);
            latBanCo = lat != 0;
            giayMoiBen = std::clamp(giay, 0, 86400);
            mucDo = std::clamp(mucDo, static_cast<int>(MucDoMay::De), static_cast<int>(MucDoMay::Kho));
            mucDoMay = static_cast<MucDoMay>(mucDo);
            int batTapTrung = 0;
            if (in >> batTapTrung) tapTrung = batTapTrung == 1;
        }
    }
    ngonNguSo = std::clamp(ngonNguSo, 0, 1);
    ngonNgu = ngonNguSo == 1 ? NgonNgu::English : NgonNgu::TiengViet;
    return true;
}

bool CaiDatGame::luu(const std::filesystem::path& tep) const
{
    std::error_code loi;
    std::filesystem::create_directories(tep.parent_path(), loi);
    if (loi) return false;
    std::ofstream out(tep, std::ios::trunc);
    if (!out) return false;
    out << (ngonNgu == NgonNgu::English ? 1 : 0) << '\n'
        << std::clamp(amLuongNhac, 0.0f, 1.0f) << '\n'
        << std::clamp(amLuongHieuUng, 0.0f, 1.0f) << '\n'
        << (batNhac ? 1 : 0) << '\n'
        << (batHieuUng ? 1 : 0) << '\n'
        << static_cast<int>(skin) << '\n'
        << (latBanCo ? 1 : 0) << '\n'
        << std::clamp(giayMoiBen, 0, 86400) << '\n'
        << static_cast<int>(mucDoMay) << '\n'
        << (tapTrung ? 1 : 0) << '\n';
    return static_cast<bool>(out);
}
