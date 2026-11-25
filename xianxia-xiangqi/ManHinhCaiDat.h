#pragma once

#include "BanDich.h"
#include "CaiDatGame.h"
#include "TaiNguyenGame.h"
#include "ThanhTruotAmLuong.h"

struct TuongTacCaiDat
{
    bool daThayDoi = false;
    bool xemTruocHieuUng = false;
    bool apDung = false;
    bool quayLai = false;
};

class ManHinhCaiDat
{
public:
    explicit ManHinhCaiDat(const TaiNguyenGame& taiNguyen);
    void dongBo(const CaiDatGame& caiDat);
    TuongTacCaiDat capNhatVaVe(Font font, const BanDich& banDich, CaiDatGame& caiDat);

private:
    const TaiNguyenGame& taiNguyen_;
    TrangThaiThanhTruot nhac_{};
    TrangThaiThanhTruot hieuUng_{};
    int mucChon_ = 0;
};
