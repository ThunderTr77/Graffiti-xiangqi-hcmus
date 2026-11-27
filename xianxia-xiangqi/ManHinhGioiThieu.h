#pragma once

#include "BanDich.h"
#include "TaiNguyenGame.h"

#include <raylib.h>

class ManHinhGioiThieu
{
public:
    explicit ManHinhGioiThieu(const TaiNguyenGame& tn);
    ~ManHinhGioiThieu();
    ManHinhGioiThieu(const ManHinhGioiThieu&) = delete;
    ManHinhGioiThieu& operator=(const ManHinhGioiThieu&) = delete;
    bool ve(Font fontTieuDe, Font fontNoiDung, const BanDich& d);

private:
    const TaiNguyenGame& taiNguyen_;
    Texture2D anhGioiThieu_{};
    Font fontGioiThieu_{};
    bool soHuuFontGioiThieu_ = false;
};
