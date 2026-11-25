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
    void giaiPhong();
    bool sanSang() const;
    const std::filesystem::path& thuMucGoc() const;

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

private:
    bool taiTexture(const std::filesystem::path& tep, Texture2D& dich, Rectangle* khungAlpha = nullptr);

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
    bool sanSang_ = false;
};
