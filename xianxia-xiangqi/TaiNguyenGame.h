#pragma once

#include "GameTypes.h"

#include <raylib.h>

#include <array>
#include <filesystem>

class TaiNguyenGame
{
public:
    TaiNguyenGame() = default;
    ~TaiNguyenGame();

    TaiNguyenGame(const TaiNguyenGame&) = delete;
    TaiNguyenGame& operator=(const TaiNguyenGame&) = delete;

    bool tai();
    bool batDauTai();
    bool taiBuocTiepTheo();
    bool daTaiXong() const;
    float tienDoTai() const;
    bool taiPhongChu();
    void giaiPhong();
    bool sanSang() const;
    const std::filesystem::path& thuMucGoc() const;
    Font fontTieuDe() const;
    Font fontNoiDung() const;
    Font fontNoiDungDam() const;
    Font fontQuanCo() const;

    const Texture2D& banCoSkin(SkinBanCo skin) const;
    const Texture2D& quanSkin(SkinBanCo skin, Phe phe) const;
    const Texture2D& logo() const;

    const Texture2D& banCo() const;
    Rectangle khungAnhBanCo() const;
    const Texture2D& nenGiaoDien() const;
    const Texture2D& avatarDo() const;
    const Texture2D& avatarXanh() const;
    const Texture2D& quanDo() const;
    const Texture2D& quanXanh() const;
    const Texture2D& tuongDoThuNghiem() const;
    const Texture2D& tuongXanhThuNghiem() const;
    const Texture2D& thanhPhanVanDau() const;
    const Texture2D& khungHud() const;
    const Texture2D& bangGiay() const;
    const Texture2D& canhMenu() const;
    const Texture2D& anhHuongDanSach() const;
    const Texture2D& muiTenQuayLai() const;
    const Texture2D& nutMenuPlay() const;
    const Texture2D& nutMenuLoad() const;
    const Texture2D& nutMenuGuide() const;
    const Texture2D& nutMenuSetting() const;
    const Texture2D& nutMenuExit() const;
    const Texture2D& nutLuuVan() const;

private:
    bool taiTexture(const std::filesystem::path& tep, Texture2D& dich, Rectangle* khungAlpha = nullptr);
    void giaiPhongAnh();

    std::filesystem::path thuMucGoc_;
    Texture2D banCo_{};
    Rectangle khungAnhBanCo_{};
    Texture2D nenGiaoDien_{};
    Texture2D avatarDo_{};
    Texture2D avatarXanh_{};
    Texture2D quanDo_{};
    Texture2D quanXanh_{};
    Texture2D tuongDoThuNghiem_{};
    Texture2D tuongXanhThuNghiem_{};
    Texture2D thanhPhanVanDau_{};
    Texture2D khungHud_{};
    Texture2D bangGiay_{};
    Texture2D canhMenu_{};
    Texture2D anhHuongDanSach_{};
    Texture2D muiTenQuayLai_{};
    Texture2D nutMenuPlay_{};
    Texture2D nutMenuLoad_{};
    Texture2D nutMenuGuide_{};
    Texture2D nutMenuSetting_{};
    Texture2D nutMenuExit_{};
    Texture2D nutLuuVan_{};
    Font fontTieuDe_{};
    Font fontNoiDung_{};
    Font fontNoiDungDam_{};
    Font fontQuanCo_{};
    bool soHuuFontTieuDe_ = false;
    bool soHuuFontNoiDung_ = false;
    bool soHuuFontNoiDungDam_ = false;
    bool soHuuFontQuanCo_ = false;
    std::array<Texture2D, static_cast<std::size_t>(SkinBanCo::SoLuong)> banCoTheoSkin_{};
    std::array<Texture2D, static_cast<std::size_t>(SkinBanCo::SoLuong)> quanDoTheoSkin_{};
    std::array<Texture2D, static_cast<std::size_t>(SkinBanCo::SoLuong)> quanXanhTheoSkin_{};
    Texture2D logo_{};
    int buocTai_ = 0;
    bool cacBuocTaiThanhCong_ = false;
    bool sanSang_ = false;
};
