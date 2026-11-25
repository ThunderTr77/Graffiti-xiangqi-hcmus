#pragma once

#include "BanDich.h"
#include "BoDieuKhienVan.h"
#include "TaiNguyenGame.h"

#include <raylib.h>

class BanCoRenderer
{
public:
    explicit BanCoRenderer(const TaiNguyenGame& taiNguyen);

    void ve(const BoDieuKhienVan& van, Font font, const BanDich& banDich) const;
    bool oDuoiChuot(Vector2 chuot, ViTri& ketQua) const;
    bool tuKiemTraPicking() const;
    Rectangle vungBanCo() const;

private:
    Vector2 tamO(ViTri viTri) const;
    void veNen() const;
    void veQuan(const QuanCo& quan, Font font) const;
    void veHudPhe(Phe phe, float y, float thoiGian, Font font, NgonNgu ngonNgu) const;

    const TaiNguyenGame& taiNguyen_;
};
