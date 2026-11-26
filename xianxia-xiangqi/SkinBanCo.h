#pragma once

#include "BanDich.h"
#include "GameTypes.h"

#include <raylib.h>

struct BangMauSkin
{
    Color duongKe;
    Color chuQuanDo;
    Color chuQuanXanh;
    Color vienChon;
    Color diemDi;
    Color vongAn;
};

const BangMauSkin& bangMau(SkinBanCo skin);
KhoaChu tenSkin(SkinBanCo skin);
