#pragma once

#include "BanDich.h"
#include "BoDieuKhienVan.h"
#include "TaiNguyenGame.h"

#include <optional>

class ManHinhMenuUi
{
public:
    explicit ManHinhMenuUi(const TaiNguyenGame& taiNguyen);
    std::optional<int> veMenuChinh(Font font, const BanDich& banDich, int mucChon, bool coVanLuu) const;
    std::optional<int> veChonVan(Font font, const BanDich& banDich, int mucChon,
        CheDoChoi cheDo, CauHinhCo cauHinh) const;
private:
    void veCanhMenu() const;
    bool veNutAnh(Font font, const Texture2D& texture, Rectangle nguon, Rectangle dich,
        const char* nhan, bool dangChon, Color mauNen) const;
    const TaiNguyenGame& taiNguyen_;
};
