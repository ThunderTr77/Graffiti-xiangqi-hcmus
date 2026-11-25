#pragma once

#include "BanCoRenderer.h"

struct TuongTacVanDau
{
    bool luuVan = false;
    bool doiLichSu = false;
    bool moHuongDan = false;
    bool moCaiDat = false;
    bool xinThua = false;
    bool chapNhanHoa = false;
    bool hoanNuoc = false;
};

class ManHinhVanDau
{
public:
    explicit ManHinhVanDau(const TaiNguyenGame& taiNguyen);
    TuongTacVanDau ve(const BoDieuKhienVan& van, Font font, const BanDich& banDich, bool hienLichSu);
    bool oDuoiChuot(Vector2 chuot, ViTri& ketQua) const;
    bool tuKiemTraPicking() const;
    bool dangMoModal() const;
    void moXacNhanXinThua();
    void moXacNhanCauHoa();

private:
    enum class Modal { Khong, XinThua, CauHoa };
    void veBangNguoiChoi(const BoDieuKhienVan& van, Font font, const BanDich& d) const;
    bool veNutAnh(Font font, const char* nhan, Rectangle nguon, Rectangle dich) const;
    TuongTacVanDau veModal(Font font, const BanDich& d);

    const TaiNguyenGame& taiNguyen_;
    BanCoRenderer renderer_;
    Modal modal_ = Modal::Khong;
    bool menuPhu_ = false;
};
