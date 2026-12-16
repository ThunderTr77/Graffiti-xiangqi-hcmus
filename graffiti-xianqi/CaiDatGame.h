#pragma once

#include "BanDich.h"
#include "GameTypes.h"

#include <filesystem>

struct CaiDatGame
{
    NgonNgu ngonNgu = NgonNgu::TiengViet;
    float amLuongNhac = 0.55f;
    float amLuongHieuUng = 0.80f;
    bool batNhac = true;
    bool batHieuUng = true;
    SkinBanCo skin = SkinBanCo::Graffiti;
    bool latBanCo = false;
    bool tapTrung = false;
    int giayMoiBen = 600;
    MucDoMay mucDoMay = MucDoMay::TrungBinh;

    void macDinh();
    bool tai(const std::filesystem::path& tep);
    bool luu(const std::filesystem::path& tep) const;
};
