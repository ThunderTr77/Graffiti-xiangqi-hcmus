#pragma once

#include "BanDich.h"
#include "BoDieuKhienVan.h"
#include "TaiNguyenGame.h"

#include <optional>

class ManHinhMenuUi
{
public:
    explicit ManHinhMenuUi(const TaiNguyenGame& taiNguyen);
    std::optional<int> veMenuChinh(Font font, const BanDich& banDich, int mucChon) const;
    std::optional<int> veChonVan(Font font, const BanDich& banDich, int mucChon,
        CheDoChoi cheDo, CauHinhCo cauHinh) const;
    std::optional<int> veCaiDat(Font font, const BanDich& banDich, int mucChon) const;

private:
    void veKhungChung(Font font, const BanDich& banDich) const;
    const TaiNguyenGame& taiNguyen_;
};
