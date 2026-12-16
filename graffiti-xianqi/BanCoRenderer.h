#pragma once

#include "BanDich.h"
#include "BoDieuKhienVan.h"
#include "TaiNguyenGame.h"

#include <raylib.h>

class BanCoRenderer
{
public:
    explicit BanCoRenderer(const TaiNguyenGame& taiNguyen);

    void datSkinBanCo(SkinBanCo skin, bool latBanCo);
    void datTapTrung(bool bat) { tapTrung_ = bat; }
    bool tapTrung() const { return tapTrung_; }
    bool latBanCo() const { return latBanCo_; }
    void ve(const BoDieuKhienVan& van, Font font, const BanDich& banDich, bool hienNuocDi) const;
    bool oDuoiChuot(Vector2 chuot, ViTri& ketQua) const;
    bool tuKiemTraPicking() const;
    Rectangle vungBanCo() const;
    static void veDauNuocDi(Vector2 tu, Vector2 den, float duongKinhQuan, Phe phe);

private:
    Vector2 tamO(ViTri viTri) const;
    float duongKinhQuan() const;
    void veNen() const;
    void veQuan(const QuanCo& quan, Font font) const;
    const TaiNguyenGame& taiNguyen_;
    SkinBanCo skin_ = SkinBanCo::Graffiti;
    bool latBanCo_ = false;
    bool tapTrung_ = false;
};
