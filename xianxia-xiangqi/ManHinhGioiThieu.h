#pragma once

#include "BanDich.h"
#include "TaiNguyenGame.h"

#include <raylib.h>

class ManHinhGioiThieu
{
public:
    explicit ManHinhGioiThieu(const TaiNguyenGame& tn);
    bool ve(Font fontTieuDe, Font fontNoiDung, const BanDich& d);

private:
    const TaiNguyenGame& taiNguyen_;
};
