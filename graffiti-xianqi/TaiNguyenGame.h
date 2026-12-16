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
    bool coQuanSkin(SkinBanCo skin, Phe phe) const;
    const Texture2D& logo() const;
    const Texture2D& logoXiangqi() const;

    const Texture2D& banCo() const;
    Rectangle khungAnhBanCo() const;
    const Texture2D& nenGiaoDien() const;
    const Texture2D& nenTapTrung() const { return nenTapTrung_; }
    const Texture2D& avatarDo() const;
    const Texture2D& avatarXanh() const;
    const Texture2D& quanDo() const;
    const Texture2D& quanXanh() const;
    const Texture2D& tuongDoThuNghiem() const;
    const Texture2D& tuongXanhThuNghiem() const;
    const Texture2D& thanhPhanVanDau() const;
    const Texture2D& khungHud() const;
    const Texture2D& khungLichSu() const { return khungLichSu_; }
    const Texture2D& bangGiay() const;
    const Texture2D& canhMenu() const;
    const Texture2D& nenMenuHero() const;
    const Texture2D& nenMenuHeroDoc() const;
    const Texture2D& anhHuongDanSach() const;
    const Texture2D& muiTenQuayLai() const;
    const Texture2D& nutMenuPlay() const;
    const Texture2D& nutMenuLoad() const;
    const Texture2D& nutMenuGuide() const;
    const Texture2D& nutMenuSetting() const;
    const Texture2D& nutMenuExit() const;
    const Texture2D& nutLuuVan() const;
    const Texture2D& nutXinThuaConcept() const;
    const Texture2D& nutCauHoaConcept() const;
    const Texture2D& nutHoanNuocConcept() const;
    const Texture2D& nutLamLaiConcept() const;
    const Texture2D& nutGoiYConcept() const;
    const Texture2D& nutMenuPhuConcept() const;
    const Texture2D& khungNguoiChoiConcept() const;
    const Texture2D& nutLuuConcept() const;
    const Texture2D& nutMacDinhConcept() const;
    const Texture2D& congTacConcept() const;
    const Texture2D& nhanAmThanhConcept() const;
    const Texture2D& thePvpConcept() const;
    const Texture2D& theMayConcept() const;
    const Texture2D& bangDoKhoConcept() const;
    const Texture2D& nutLichSuConcept() const;
    const Texture2D& tamBeTongConcept() const;
    const Texture2D& theGiayConcept() const;
    const Texture2D& bangKeoConcept() const;

private:
    bool taiTexture(const std::filesystem::path& tep, Texture2D& dich, int canhToiDa = 0, Rectangle* khungAlpha = nullptr);
    void giaiPhongAnh();

    std::filesystem::path thuMucGoc_;
    Texture2D banCo_{};
    Rectangle khungAnhBanCo_{};
    Texture2D nenGiaoDien_{};
    Texture2D nenTapTrung_{};
    Texture2D avatarDo_{};
    Texture2D avatarXanh_{};
    Texture2D quanDo_{};
    Texture2D quanXanh_{};
    Texture2D tuongDoThuNghiem_{};
    Texture2D tuongXanhThuNghiem_{};
    Texture2D thanhPhanVanDau_{};
    Texture2D khungHud_{};
    Texture2D khungLichSu_{};
    Texture2D bangGiay_{};
    Texture2D canhMenu_{};
    Texture2D nenMenuHero_{};
    Texture2D nenMenuHeroDoc_{};
    Texture2D anhHuongDanSach_{};
    Texture2D muiTenQuayLai_{};
    Texture2D nutMenuPlay_{};
    Texture2D nutMenuLoad_{};
    Texture2D nutMenuGuide_{};
    Texture2D nutMenuSetting_{};
    Texture2D nutMenuExit_{};
    Texture2D nutLuuVan_{};
    Texture2D nutXinThuaConcept_{};
    Texture2D nutCauHoaConcept_{};
    Texture2D nutHoanNuocConcept_{};
    Texture2D nutLamLaiConcept_{};
    Texture2D nutGoiYConcept_{};
    Texture2D nutMenuPhuConcept_{};
    Texture2D khungNguoiChoiConcept_{};
    Texture2D nutLuuConcept_{};
    Texture2D nutMacDinhConcept_{};
    Texture2D congTacConcept_{};
    Texture2D nhanAmThanhConcept_{};
    Texture2D thePvpConcept_{};
    Texture2D theMayConcept_{};
    Texture2D bangDoKhoConcept_{};
    Texture2D nutLichSuConcept_{};
    Texture2D tamBeTongConcept_{};
    Texture2D theGiayConcept_{};
    Texture2D bangKeoConcept_{};
    Font fontNoiDung_{};
    Font fontNoiDungDam_{};
    Font fontQuanCo_{};
    bool soHuuFontNoiDung_ = false;
    bool soHuuFontNoiDungDam_ = false;
    bool soHuuFontQuanCo_ = false;
    std::array<Texture2D, static_cast<std::size_t>(SkinBanCo::SoLuong)> banCoTheoSkin_{};
    std::array<Texture2D, static_cast<std::size_t>(SkinBanCo::SoLuong)> quanDoTheoSkin_{};
    std::array<Texture2D, static_cast<std::size_t>(SkinBanCo::SoLuong)> quanXanhTheoSkin_{};
    Texture2D logo_{};
    Texture2D logoXiangqi_{};
    int buocTai_ = 0;
    bool cacBuocTaiThanhCong_ = false;
    bool sanSang_ = false;
};
