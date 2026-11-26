#include "TaiNguyenGame.h"

#include "BanDich.h"
#include "DuongDanTaiNguyen.h"

#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>

namespace
{
constexpr const char* FontTieuDe = "candidates/ChakraPetch-Bold.ttf";
constexpr const char* FontTieuDeDuPhong = "Anton-Regular.ttf";
constexpr const char* FontNoiDung = "BeVietnamPro-Regular.ttf";
constexpr const char* FontNoiDungDam = "BeVietnamPro-Bold.ttf";

bool hopLe(Texture2D texture)
{
    return texture.id != 0 && texture.width > 0 && texture.height > 0;
}

std::filesystem::path tenAnhGiaoDien()
{
    return std::filesystem::path(L"Clean Runtime") / L"background-clean.png";
}

std::filesystem::path fontWindows(const wchar_t* ten)
{
    char* windows = nullptr;
    std::size_t doDai = 0;
    _dupenv_s(&windows, &doDai, "WINDIR");
    if (!windows || doDai <= 1)
    {
        std::free(windows);
        return {};
    }
    const std::filesystem::path ketQua = std::filesystem::path(windows) / "Fonts" / ten;
    std::free(windows);
    return ketQua;
}

std::vector<int> maChuGiaoDien()
{
    std::string vanBan;
    for (char kyTu = 32; kyTu < 127; ++kyTu) vanBan.push_back(kyTu);
    BanDich banDich;
    for (const NgonNgu ngonNgu : { NgonNgu::TiengViet, NgonNgu::English })
    {
        banDich.datNgonNgu(ngonNgu);
        for (int i = 0; i <= static_cast<int>(KhoaChu::ThanhVien); ++i)
        {
            vanBan += banDich.lay(static_cast<KhoaChu>(i));
            vanBan.push_back(' ');
        }
    }
    vanBan += u8"Trương Toàn Thịnh Trần Gia Sang Trương Hoài Đức Cao Thanh Danh "
        "NGƯỜI CHƠI ĐỎ NGƯỜI CHƠI XANH MÁY Xe Tượng Mã Pháo Tướng Sĩ Tốt Quân cờ •••";

    int soMa = 0;
    int* maRaylib = LoadCodepoints(vanBan.c_str(), &soMa);
    std::vector<int> ketQua;
    if (maRaylib && soMa > 0) ketQua.assign(maRaylib, maRaylib + soMa);
    if (maRaylib) UnloadCodepoints(maRaylib);
    ketQua.erase(std::remove_if(ketQua.begin(), ketQua.end(), [](int ma) { return ma < 32; }), ketQua.end());
    std::sort(ketQua.begin(), ketQua.end());
    ketQua.erase(std::unique(ketQua.begin(), ketQua.end()), ketQua.end());
    return ketQua;
}

std::vector<int> maChuQuanCo()
{
    const char* mauChu = u8"俥車相象傌馬炮砲帥將仕士兵卒";
    int soMa = 0;
    int* maRaylib = LoadCodepoints(mauChu, &soMa);
    std::vector<int> ketQua;
    if (maRaylib && soMa > 0) ketQua.assign(maRaylib, maRaylib + soMa);
    if (maRaylib) UnloadCodepoints(maRaylib);
    return ketQua;
}

Font taiFontTuTep(const std::filesystem::path& tep, int coGoc,
    const std::vector<int>& maChu, bool& soHuu)
{
    soHuu = false;
    if (!std::filesystem::exists(tep) || maChu.empty()) return {};
    Font font = LoadFontEx(tep.string().c_str(), coGoc,
        const_cast<int*>(maChu.data()), static_cast<int>(maChu.size()));
    if (!IsFontValid(font) || font.texture.id == GetFontDefault().texture.id) return {};
    SetTextureFilter(font.texture, TEXTURE_FILTER_BILINEAR);
    soHuu = true;
    return font;
}
}

TaiNguyenGame::~TaiNguyenGame()
{
    giaiPhong();
}

bool TaiNguyenGame::taiTexture(const std::filesystem::path& tep, Texture2D& dich, Rectangle* khungAlpha)
{
    std::ifstream vao(tep, std::ios::binary);
    if (!vao)
    {
        TraceLog(LOG_ERROR, "[TaiNguyenGame] Khong mo duoc: %s", tep.u8string().c_str());
        return false;
    }
    std::vector<unsigned char> duLieu((std::istreambuf_iterator<char>(vao)), std::istreambuf_iterator<char>());
    if (duLieu.empty())
    {
        TraceLog(LOG_ERROR, "[TaiNguyenGame] Tep rong: %s", tep.u8string().c_str());
        return false;
    }

    const std::string duoi = tep.extension().string();
    Image anh = LoadImageFromMemory(duoi.c_str(), duLieu.data(), static_cast<int>(duLieu.size()));
    if (anh.data == nullptr)
    {
        TraceLog(LOG_ERROR, "[TaiNguyenGame] Raylib khong doc duoc: %s", tep.u8string().c_str());
        return false;
    }
    if (khungAlpha)
    {
        *khungAlpha = GetImageAlphaBorder(anh, 0.02f);
        if (khungAlpha->width <= 0 || khungAlpha->height <= 0)
            *khungAlpha = { 0, 0, static_cast<float>(anh.width), static_cast<float>(anh.height) };
    }
    dich = LoadTextureFromImage(anh);
    UnloadImage(anh);
    if (!hopLe(dich))
    {
        TraceLog(LOG_ERROR, "[TaiNguyenGame] Khong tao duoc texture: %s", tep.u8string().c_str());
        return false;
    }
    SetTextureFilter(dich, TEXTURE_FILTER_BILINEAR);
    TraceLog(LOG_INFO, "[TaiNguyenGame] Da tai: %s", tep.u8string().c_str());
    return true;
}

bool TaiNguyenGame::taiPhongChu()
{
    if (soHuuFontTieuDe_) UnloadFont(fontTieuDe_);
    if (soHuuFontNoiDung_) UnloadFont(fontNoiDung_);
    if (soHuuFontNoiDungDam_) UnloadFont(fontNoiDungDam_);
    if (soHuuFontQuanCo_) UnloadFont(fontQuanCo_);

    const auto goc = DuongDanTaiNguyen::timThuMucTaiNguyen();
    if (goc) thuMucGoc_ = *goc;
    const std::filesystem::path thuMucFont = thuMucGoc_ / "asset" / "fonts";
    const std::vector<int> maGiaoDien = maChuGiaoDien();
    fontTieuDe_ = taiFontTuTep(thuMucFont / FontTieuDe, 64,
        maGiaoDien, soHuuFontTieuDe_);
    if (!soHuuFontTieuDe_)
        fontTieuDe_ = taiFontTuTep(thuMucFont / FontTieuDeDuPhong, 64,
            maGiaoDien, soHuuFontTieuDe_);
    if (!soHuuFontTieuDe_)
        fontTieuDe_ = taiFontTuTep(fontWindows(L"bahnschrift.ttf"), 64,
            maGiaoDien, soHuuFontTieuDe_);
    fontNoiDung_ = taiFontTuTep(thuMucFont / FontNoiDung, 64,
        maGiaoDien, soHuuFontNoiDung_);
    if (!soHuuFontNoiDung_)
        fontNoiDung_ = taiFontTuTep(fontWindows(L"bahnschrift.ttf"), 64,
            maGiaoDien, soHuuFontNoiDung_);
    fontNoiDungDam_ = taiFontTuTep(thuMucFont / FontNoiDungDam, 64,
        maGiaoDien, soHuuFontNoiDungDam_);
    if (!soHuuFontNoiDungDam_)
        fontNoiDungDam_ = taiFontTuTep(fontWindows(L"bahnschrift.ttf"), 64,
            maGiaoDien, soHuuFontNoiDungDam_);

    const std::vector<int> maQuan = maChuQuanCo();
    fontQuanCo_ = taiFontTuTep(fontWindows(L"ARIALUNI.ttf"), 42,
        maQuan, soHuuFontQuanCo_);
    if (!soHuuFontTieuDe_) fontTieuDe_ = GetFontDefault();
    if (!soHuuFontNoiDung_) fontNoiDung_ = GetFontDefault();
    if (!soHuuFontNoiDungDam_) fontNoiDungDam_ = fontNoiDung_;
    if (!soHuuFontQuanCo_) fontQuanCo_ = GetFontDefault();
    return IsFontValid(fontTieuDe_) && IsFontValid(fontNoiDung_) &&
        IsFontValid(fontNoiDungDam_) && IsFontValid(fontQuanCo_);
}

bool TaiNguyenGame::tai()
{
    if (!batDauTai()) return false;
    while (!daTaiXong()) taiBuocTiepTheo();
    return sanSang_;
}

bool TaiNguyenGame::batDauTai()
{
    giaiPhongAnh();
    const auto goc = DuongDanTaiNguyen::timThuMucTaiNguyen();
    buocTai_ = 0;
    cacBuocTaiThanhCong_ = goc.has_value();
    if (!goc)
    {
        buocTai_ = 33;
        return false;
    }
    thuMucGoc_ = *goc;
    return true;
}

bool TaiNguyenGame::taiBuocTiepTheo()
{
    constexpr int TongBuoc = 33;
    if (buocTai_ >= TongBuoc) return false;

    const auto asset = thuMucGoc_ / L"asset";
    bool ok = false;
    switch (buocTai_)
    {
    case 0: ok = taiTexture(asset / L"Clean Runtime" / L"menu-scene-clean.png", canhMenu_); break;
    case 1: ok = taiTexture(asset / L"Clean Runtime" / L"board-clean.png", banCo_, &khungAnhBanCo_); break;
    case 2: ok = taiTexture(asset / tenAnhGiaoDien(), nenGiaoDien_); break;
    case 3: ok = taiTexture(asset / L"Generated Concepts" / L"avatar-red-concept.png", avatarDo_); break;
    case 4: ok = taiTexture(asset / L"Generated Concepts" / L"avatar-teal-concept.png", avatarXanh_); break;
    case 5: ok = taiTexture(asset / L"Generated Runtime" / L"piece-red-base.png", quanDo_); break;
    case 6: ok = taiTexture(asset / L"Generated Runtime" / L"piece-teal-base.png", quanXanh_); break;
    case 7: ok = taiTexture(asset / L"Generated Runtime" / L"piece-general-red-candidate-v1.png", tuongDoThuNghiem_); break;
    case 8: ok = taiTexture(asset / L"Generated Runtime" / L"piece-general-teal-candidate-v1.png", tuongXanhThuNghiem_); break;
    case 9: ok = taiTexture(asset / L"Clean Runtime" / L"match-components-clean.png", thanhPhanVanDau_); break;
    case 10: ok = taiTexture(asset / L"Generated Runtime" / L"hud-player-frame.png", khungHud_); break;
    case 11: ok = taiTexture(asset / L"Generated Runtime" / L"settings-guide-panel.png", bangGiay_); break;
    case 12: ok = taiTexture(asset / L"Clean Runtime" / L"guide-text-only-clean.png", anhHuongDanSach_); break;
    case 13: ok = taiTexture(asset / L"Clean Runtime" / L"back-arrow-clean.png", muiTenQuayLai_); break;
    case 14: ok = taiTexture(asset / L"Clean Runtime" / L"menu-play-clean.png", nutMenuPlay_); break;
    case 15: ok = taiTexture(asset / L"Clean Runtime" / L"menu-load-clean.png", nutMenuLoad_); break;
    case 16: ok = taiTexture(asset / L"Clean Runtime" / L"menu-guide-clean.png", nutMenuGuide_); break;
    case 17: ok = taiTexture(asset / L"Clean Runtime" / L"menu-settings-clean.png", nutMenuSetting_); break;
    case 18: ok = taiTexture(asset / L"Clean Runtime" / L"menu-exit-clean.png", nutMenuExit_); break;
    case 19: ok = taiTexture(asset / L"Clean Runtime" / L"match-save-button-clean.png", nutLuuVan_); break;
    case 20:
    {
        const auto tep = asset / L"Brand" / L"logo-emblem.png";
        ok = !std::filesystem::exists(tep) || taiTexture(tep, logo_);
        break;
    }
    default:
    {
        static const std::array<const wchar_t*, 4> ThuMucSkin{
            L"graffiti", L"go-co-dien", L"dem-neon", L"giay-muc"
        };
        const int chiSoTai = buocTai_ - 21;
        const int chiSoSkin = chiSoTai / 3;
        const int loaiAnh = chiSoTai % 3;
        const auto thuMuc = asset / L"Skins" / ThuMucSkin[static_cast<std::size_t>(chiSoSkin)];
        const auto tep = thuMuc / (loaiAnh == 0 ? L"board.png" :
            (loaiAnh == 1 ? L"piece-red.png" : L"piece-teal.png"));
        Texture2D& dich = loaiAnh == 0 ? banCoTheoSkin_[static_cast<std::size_t>(chiSoSkin)] :
            (loaiAnh == 1 ? quanDoTheoSkin_[static_cast<std::size_t>(chiSoSkin)] :
                quanXanhTheoSkin_[static_cast<std::size_t>(chiSoSkin)]);
        ok = !std::filesystem::exists(tep) || taiTexture(tep, dich);
        break;
    }
    }
    if (buocTai_ < 20) cacBuocTaiThanhCong_ = cacBuocTaiThanhCong_ && ok;
    ++buocTai_;
    if (buocTai_ == TongBuoc) sanSang_ = cacBuocTaiThanhCong_;
    return ok;
}

bool TaiNguyenGame::daTaiXong() const { return buocTai_ >= 33; }
float TaiNguyenGame::tienDoTai() const { return std::clamp(buocTai_ / 33.0f, 0.0f, 1.0f); }

void TaiNguyenGame::giaiPhongAnh()
{
    Texture2D* textures[] = { &banCo_, &nenGiaoDien_, &avatarDo_, &avatarXanh_, &quanDo_, &quanXanh_,
        &tuongDoThuNghiem_, &tuongXanhThuNghiem_, &thanhPhanVanDau_, &khungHud_, &bangGiay_,
        &canhMenu_, &anhHuongDanSach_, &muiTenQuayLai_, &nutMenuPlay_, &nutMenuLoad_, &nutMenuGuide_,
        &nutMenuSetting_, &nutMenuExit_, &nutLuuVan_ };
    for (Texture2D* texture : textures)
    {
        if (hopLe(*texture)) UnloadTexture(*texture);
        *texture = {};
    }
    for (auto* boTexture : { &banCoTheoSkin_, &quanDoTheoSkin_, &quanXanhTheoSkin_ })
    {
        for (Texture2D& texture : *boTexture)
        {
            if (hopLe(texture)) UnloadTexture(texture);
            texture = {};
        }
    }
    if (hopLe(logo_)) UnloadTexture(logo_);
    logo_ = {};
    khungAnhBanCo_ = {};
    buocTai_ = 0;
    cacBuocTaiThanhCong_ = false;
    sanSang_ = false;
}

void TaiNguyenGame::giaiPhong()
{
    giaiPhongAnh();
    if (soHuuFontQuanCo_) UnloadFont(fontQuanCo_);
    if (soHuuFontNoiDungDam_) UnloadFont(fontNoiDungDam_);
    if (soHuuFontNoiDung_) UnloadFont(fontNoiDung_);
    if (soHuuFontTieuDe_) UnloadFont(fontTieuDe_);
    fontQuanCo_ = {};
    fontNoiDung_ = {};
    fontNoiDungDam_ = {};
    fontTieuDe_ = {};
    soHuuFontQuanCo_ = false;
    soHuuFontNoiDung_ = false;
    soHuuFontNoiDungDam_ = false;
    soHuuFontTieuDe_ = false;
}

bool TaiNguyenGame::sanSang() const { return sanSang_; }
const std::filesystem::path& TaiNguyenGame::thuMucGoc() const { return thuMucGoc_; }
Font TaiNguyenGame::fontTieuDe() const { return fontTieuDe_; }
Font TaiNguyenGame::fontNoiDung() const { return fontNoiDung_; }
Font TaiNguyenGame::fontNoiDungDam() const { return fontNoiDungDam_; }
Font TaiNguyenGame::fontQuanCo() const { return fontQuanCo_; }
const Texture2D& TaiNguyenGame::banCoSkin(SkinBanCo skin) const
{
    const std::size_t i = static_cast<std::size_t>(skin);
    return i < banCoTheoSkin_.size() && hopLe(banCoTheoSkin_[i]) ? banCoTheoSkin_[i] : banCo_;
}
const Texture2D& TaiNguyenGame::quanSkin(SkinBanCo skin, Phe phe) const
{
    const std::size_t i = static_cast<std::size_t>(skin);
    const auto& bo = phe == Phe::Do ? quanDoTheoSkin_ : quanXanhTheoSkin_;
    if (i < bo.size() && hopLe(bo[i])) return bo[i];
    return phe == Phe::Do ? quanDo_ : quanXanh_;
}
const Texture2D& TaiNguyenGame::logo() const { return logo_; }
const Texture2D& TaiNguyenGame::banCo() const { return banCo_; }
Rectangle TaiNguyenGame::khungAnhBanCo() const { return khungAnhBanCo_; }
const Texture2D& TaiNguyenGame::nenGiaoDien() const { return nenGiaoDien_; }
const Texture2D& TaiNguyenGame::avatarDo() const { return avatarDo_; }
const Texture2D& TaiNguyenGame::avatarXanh() const { return avatarXanh_; }
const Texture2D& TaiNguyenGame::quanDo() const { return quanDo_; }
const Texture2D& TaiNguyenGame::quanXanh() const { return quanXanh_; }
const Texture2D& TaiNguyenGame::tuongDoThuNghiem() const { return tuongDoThuNghiem_; }
const Texture2D& TaiNguyenGame::tuongXanhThuNghiem() const { return tuongXanhThuNghiem_; }
const Texture2D& TaiNguyenGame::thanhPhanVanDau() const { return thanhPhanVanDau_; }
const Texture2D& TaiNguyenGame::khungHud() const { return khungHud_; }
const Texture2D& TaiNguyenGame::bangGiay() const { return bangGiay_; }
const Texture2D& TaiNguyenGame::canhMenu() const { return canhMenu_; }
const Texture2D& TaiNguyenGame::anhHuongDanSach() const { return anhHuongDanSach_; }
const Texture2D& TaiNguyenGame::muiTenQuayLai() const { return muiTenQuayLai_; }
const Texture2D& TaiNguyenGame::nutMenuPlay() const { return nutMenuPlay_; }
const Texture2D& TaiNguyenGame::nutMenuLoad() const { return nutMenuLoad_; }
const Texture2D& TaiNguyenGame::nutMenuGuide() const { return nutMenuGuide_; }
const Texture2D& TaiNguyenGame::nutMenuSetting() const { return nutMenuSetting_; }
const Texture2D& TaiNguyenGame::nutMenuExit() const { return nutMenuExit_; }
const Texture2D& TaiNguyenGame::nutLuuVan() const { return nutLuuVan_; }
