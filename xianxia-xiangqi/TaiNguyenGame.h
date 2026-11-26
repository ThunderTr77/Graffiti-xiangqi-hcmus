#pragma once

#include <raylib.h>

#include <filesystem>

class TaiNguyenGame
{
public:
    TaiNguyenGame() = default;
    ~TaiNguyenGame();

    TaiNguyenGame(const TaiNguyenGame&) = delete;
    TaiNguyenGame& operator=(const TaiNguyenGame&) = delete;

    bool tai();
    bool taiPhongChu();
    void giaiPhong();
    bool sanSang() const;
    const std::filesystem::path& thuMucGoc() const;
    Font fontGiaoDien() const;
    Font fontQuanCo() const;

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
    Font taiFontHeThong(bool choQuanCo, bool& soHuu);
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
    Font fontGiaoDien_{};
    Font fontQuanCo_{};
    bool soHuuFontGiaoDien_ = false;
    bool soHuuFontQuanCo_ = false;
    bool sanSang_ = false;
};
