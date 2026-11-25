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
}

bool CaiDatGame::tai(const std::filesystem::path& tep)
{
    std::ifstream in(tep);
    if (!in) return false;

    int ngonNguSo = 0;
    if (!(in >> ngonNguSo)) return false;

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
    }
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
        << (batHieuUng ? 1 : 0) << '\n';
    return static_cast<bool>(out);
}
