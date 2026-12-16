#pragma once

#include "BanDich.h"
#include "BoDieuKhienVan.h"
#include "LuuTruGame.h"
#include "TaiNguyenGame.h"

#include <optional>
#include <string>
#include <vector>

enum class MucMenuChinh
{
    VanMoi,
    TaiVan,
    HuongDan,
    CaiDat,
    GioiThieu,
    Thoat,
    SoLuong
};

struct MucVanLuu
{
    std::string ten;
    std::string chiTiet;
    bool hopLe = true;
};

class ManHinhMenuUi
{
public:
    explicit ManHinhMenuUi(const TaiNguyenGame& taiNguyen);
    void datSkinBanCo(SkinBanCo skin);
    std::optional<int> veMenuChinh(Font fontTieuDe, Font font, const BanDich& banDich,
        int mucChon, bool coVanLuu) const;
    std::optional<int> veChonVan(Font fontTieuDe, Font font, const BanDich& banDich, int mucChon,
        CheDoChoi cheDo, CauHinhCo cauHinh, std::string& tenDo, std::string& tenXanh,
        int& oNhapTen) const;
    std::optional<int> veChonVan(Font fontTieuDe, Font font, const BanDich& banDich, int mucChon,
        CheDoChoi cheDo, CauHinhCo cauHinh, std::string& tenDo, std::string& tenXanh,
        int& oNhapTen, MucDoMay& mucDoMay) const;
    std::optional<int> veChonVanLuu(Font fontTieuDe, Font font, const BanDich& banDich,
        const std::vector<MucVanLuu>& cacVan, int mucChon) const;
    std::optional<int> veChonVanLuu(Font fontTieuDe, Font font, const BanDich& banDich,
        const std::vector<ThongTinVanLuu>& cacVan, int& mucChon) const;
private:
    void veCanhMenu() const;
    bool veNutAnh(Font font, const Texture2D& texture, Rectangle dich,
        const char* nhan, bool dangChon, bool huyHieuThongTin = false) const;
    const TaiNguyenGame& taiNguyen_;
    SkinBanCo skinBanCo_ = SkinBanCo::Graffiti;
    mutable MucDoMay mucDoMayTam_ = MucDoMay::TrungBinh;
    mutable int dauVanLuu_ = 0;
};
