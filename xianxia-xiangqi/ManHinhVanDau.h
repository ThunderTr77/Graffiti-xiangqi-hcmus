#pragma once

#include "BanCoRenderer.h"

struct TuongTacVanDau
{
    bool luuVan = false;
    bool doiLichSu = false;
    bool moHuongDan = false;
    bool moCaiDat = false;
};

class ManHinhVanDau
{
public:
    explicit ManHinhVanDau(const TaiNguyenGame& taiNguyen);
    TuongTacVanDau ve(const BoDieuKhienVan& van, Font font, const BanDich& banDich, bool hienLichSu) const;
    bool oDuoiChuot(Vector2 chuot, ViTri& ketQua) const;
    bool tuKiemTraPicking() const;

private:
    BanCoRenderer renderer_;
};
