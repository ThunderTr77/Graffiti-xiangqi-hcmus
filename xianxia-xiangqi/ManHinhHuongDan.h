#pragma once

#include "BanDich.h"
#include "TaiNguyenGame.h"

struct TuongTacHuongDan
{
    bool quayLai = false;
};

class ManHinhHuongDan
{
public:
    explicit ManHinhHuongDan(const TaiNguyenGame& taiNguyen);
    void mo();
    void datTrang(int trang);
    TuongTacHuongDan capNhatVaVe(Font font, const BanDich& banDich);

private:
    const TaiNguyenGame& taiNguyen_;
    int trang_ = 0;
};
