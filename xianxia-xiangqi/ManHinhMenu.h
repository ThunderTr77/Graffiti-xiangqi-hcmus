#pragma once

#include "BanDich.h"
#include "BoDieuKhienVan.h"
#include "TaiNguyenGame.h"

#include <optional>
#include <string>

class ManHinhMenuUi
{
public:
    explicit ManHinhMenuUi(const TaiNguyenGame& taiNguyen);
    std::optional<int> veMenuChinh(Font font, const BanDich& banDich, int mucChon, bool coVanLuu) const;
    std::optional<int> veChonVan(Font font, const BanDich& banDich, int mucChon,
        CheDoChoi cheDo, CauHinhCo cauHinh, std::string& tenDo, std::string& tenXanh,
        int& oNhapTen) const;
private:
    void veCanhMenu() const;
    bool veNutAnh(Font font, const Texture2D& texture, Rectangle dich,
        const char* nhan, bool dangChon) const;
    const TaiNguyenGame& taiNguyen_;
};
