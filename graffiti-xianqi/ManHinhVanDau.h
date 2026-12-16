#pragma once

#include "BanCoRenderer.h"
#include "HieuUng.h"

struct TuongTacVanDau
{
    bool luuVan = false;
    bool doiLichSu = false;
    bool moHuongDan = false;
    bool moCaiDat = false;
    bool xinThua = false;
    bool chapNhanHoa = false;
    bool hoanNuoc = false;
    bool lamLai = false;
    bool veMenu = false;
};

class ManHinhVanDau
{
public:
    explicit ManHinhVanDau(const TaiNguyenGame& taiNguyen);
    void datSkinBanCo(SkinBanCo skin, bool latBanCo);
    void datTapTrung(bool bat);
    TuongTacVanDau ve(const BoDieuKhienVan& van, Font font, Font fontQuan,
        const BanDich& banDich, bool hienLichSu, bool khoaTuongTac = false);
    bool oDuoiChuot(Vector2 chuot, ViTri& ketQua) const;
    bool tuKiemTraPicking() const;
    bool dangMoModal() const;
    void moMenuPhu() { menuPhu_ = true; }
    void moXacNhanXinThua();
    void moXacNhanCauHoa();

private:
    enum class Modal { Khong, XinThua, CauHoa };
    void veBangNguoiChoi(const BoDieuKhienVan& van) const;
    void veLichSu(const BoDieuKhienVan& van, Font font, const BanDich& d, bool khoaNen);
    bool veNutAnh(Font font, const char* nhan, Rectangle nguon, Rectangle dich, Color mauChu) const;
    bool veNutTexture(Font font, const Texture2D& texture, const char* nhan,
        Rectangle dich, Color mauChu, bool latNgang = false, Color mauAnh = WHITE) const;
    TuongTacVanDau veModal(const BoDieuKhienVan& van, Font font, const BanDich& d);

    const TaiNguyenGame& taiNguyen_;
    BanCoRenderer renderer_;
    Modal modal_ = Modal::Khong;
    bool menuPhu_ = false;
    bool hienNuocDi_ = true;
    int cuonLichSu_ = 0;
    HieuUng hieuUng_;
    int theHeThongBao_ = -1;
};
