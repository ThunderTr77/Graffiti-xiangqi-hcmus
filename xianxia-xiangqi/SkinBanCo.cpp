#include "SkinBanCo.h"

#include <array>

const BangMauSkin& bangMau(SkinBanCo skin)
{
    static const std::array<BangMauSkin, static_cast<int>(SkinBanCo::SoLuong)> BangMau{
        BangMauSkin{ Color{ 38, 31, 27, 255 }, Color{ 124, 10, 18, 255 }, Color{ 1, 67, 73, 255 },
            Color{ 255, 225, 79, 255 }, Color{ 177, 238, 41, 235 }, Color{ 255, 75, 66, 245 } },
        BangMauSkin{ Color{ 73, 43, 21, 255 }, Color{ 154, 25, 25, 255 }, Color{ 26, 64, 74, 255 },
            Color{ 240, 188, 74, 255 }, Color{ 96, 156, 58, 235 }, Color{ 194, 47, 37, 245 } },
        BangMauSkin{ Color{ 82, 235, 224, 255 }, Color{ 255, 78, 109, 255 }, Color{ 72, 236, 255, 255 },
            Color{ 255, 237, 80, 255 }, Color{ 174, 255, 66, 245 }, Color{ 255, 62, 104, 250 } },
        BangMauSkin{ Color{ 44, 45, 41, 255 }, Color{ 139, 32, 31, 255 }, Color{ 27, 73, 76, 255 },
            Color{ 192, 132, 45, 255 }, Color{ 70, 135, 78, 235 }, Color{ 180, 47, 41, 245 } }
    };
    int i = static_cast<int>(skin);
    if (i < 0 || i >= static_cast<int>(BangMau.size())) i = 0;
    return BangMau[i];
}

KhoaChu tenSkin(SkinBanCo skin)
{
    switch (skin)
    {
    case SkinBanCo::Graffiti: return KhoaChu::SkinGraffiti;
    case SkinBanCo::GoCoDien: return KhoaChu::SkinGoCoDien;
    case SkinBanCo::DemNeon: return KhoaChu::SkinDemNeon;
    case SkinBanCo::GiayMuc: return KhoaChu::SkinGiayMuc;
    case SkinBanCo::SoLuong: break;
    }
    return KhoaChu::SkinGraffiti;
}
