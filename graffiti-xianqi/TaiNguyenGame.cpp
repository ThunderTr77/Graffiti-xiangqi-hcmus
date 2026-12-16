#include "TaiNguyenGame.h"

#include "BanDich.h"
#include "DuongDanTaiNguyen.h"
#include "HopThoai.h"
#include "ManHinhDangTai.h"

#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

namespace
{
constexpr const char* FontNoiDung = "BeVietnamPro-Regular.ttf";
constexpr const char* FontNoiDungDam = "BeVietnamPro-Bold.ttf";

// Longest texture edge kept in memory for each display role.
constexpr int CanhQuanCo = 192;
constexpr int CanhAvatar = 384;
constexpr int CanhNutVaThe = 768;
constexpr int CanhBanCo = 1536;
constexpr int CanhNen = 1920;
constexpr int TongBuoc = 56;

bool hopLe(Texture2D texture)
{
    return texture.id != 0 && texture.width > 0 && texture.height > 0;
}

std::filesystem::path tenAnhGiaoDien()
{
    return std::filesystem::path(L"game") / L"backgrounds" / L"background-clean.png";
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
        for (int i = 0; i <= static_cast<int>(KhoaChu::LichSuVan); ++i)
        {
            vanBan += banDich.lay(static_cast<KhoaChu>(i));
            vanBan.push_back(' ');
        }
    }
    vanBan += u8"Trương Toàn Thịnh Trần Gia Sang Trương Hoài Đức Cao Thanh Danh "
        "NGƯỜI CHƠI ĐỎ NGƯỜI CHƠI XANH MÁY Xe Tượng Mã Pháo Tướng Sĩ Tốt Quân cờ "
        "ẮẰẲẴẶ ắằẳẵặ Ơơ Ưư Đđ ·";

    int soMa = 0;
    int* maRaylib = LoadCodepoints(vanBan.c_str(), &soMa);
    std::vector<int> ketQua;
    if (maRaylib && soMa > 0) ketQua.assign(maRaylib, maRaylib + soMa);
    if (maRaylib) UnloadCodepoints(maRaylib);
    ketQua.erase(std::remove_if(ketQua.begin(), ketQua.end(), [](int ma) { return ma < 32; }), ketQua.end());
    // Complete Vietnamese letters, including user names absent from UI labels.
    for (int ma = 0x00c0; ma <= 0x017f; ++ma) ketQua.push_back(ma);
    for (int ma = 0x1ea0; ma <= 0x1ef9; ++ma) ketQua.push_back(ma);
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
    if (maChu.empty()) return {};
    std::ifstream vao(tep, std::ios::binary | std::ios::ate);
    if (!vao) return {};
    const std::streamoff kichThuoc = vao.tellg();
    if (kichThuoc <= 0 || kichThuoc > std::numeric_limits<int>::max()) return {};
    std::vector<unsigned char> duLieu(static_cast<std::size_t>(kichThuoc));
    vao.seekg(0);
    if (!vao.read(reinterpret_cast<char*>(duLieu.data()), kichThuoc)) return {};
    Font font = LoadFontFromMemory(".ttf", duLieu.data(), static_cast<int>(kichThuoc), coGoc,
        maChu.data(), static_cast<int>(maChu.size()));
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

bool TaiNguyenGame::taiTexture(const std::filesystem::path& tep, Texture2D& dich, int canhToiDa, Rectangle* khungAlpha)
{
    std::ifstream vao(tep, std::ios::binary | std::ios::ate);
    if (!vao)
    {
        TraceLog(LOG_ERROR, "[TaiNguyenGame] Khong mo duoc: %s", tep.u8string().c_str());
        return false;
    }
    const std::streamoff kichThuoc = vao.tellg();
    if (kichThuoc <= 0 || kichThuoc > std::numeric_limits<int>::max()) return false;
    Image anh{};
    {
        std::vector<unsigned char> duLieu(static_cast<std::size_t>(kichThuoc));
        vao.seekg(0);
        if (!vao.read(reinterpret_cast<char*>(duLieu.data()), kichThuoc)) return false;
        const std::string duoi = tep.extension().string();
        anh = LoadImageFromMemory(duoi.c_str(), duLieu.data(), static_cast<int>(kichThuoc));
    }
    if (anh.data == nullptr)
    {
        TraceLog(LOG_ERROR, "[TaiNguyenGame] Raylib khong doc duoc: %s", tep.u8string().c_str());
        return false;
    }
    const int canhDai = std::max(anh.width, anh.height);
    if (canhToiDa > 0 && canhDai > canhToiDa)
    {
        ImageResize(&anh, std::max(1, anh.width * canhToiDa / canhDai),
            std::max(1, anh.height * canhToiDa / canhDai));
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
    if (soHuuFontNoiDung_) UnloadFont(fontNoiDung_);
    if (soHuuFontNoiDungDam_) UnloadFont(fontNoiDungDam_);
    if (soHuuFontQuanCo_) UnloadFont(fontQuanCo_);

    const auto goc = DuongDanTaiNguyen::timThuMucTaiNguyen();
    if (goc) thuMucGoc_ = *goc;
    const std::filesystem::path thuMucFont = thuMucGoc_ / "asset" / "game" / "fonts";
    const std::vector<int> maGiaoDien = maChuGiaoDien();
    fontNoiDung_ = taiFontTuTep(thuMucFont / FontNoiDung, 64,
        maGiaoDien, soHuuFontNoiDung_);
    if (!soHuuFontNoiDung_)
        fontNoiDung_ = taiFontTuTep(fontWindows(L"segoeui.ttf"), 64,
            maGiaoDien, soHuuFontNoiDung_);
    fontNoiDungDam_ = taiFontTuTep(thuMucFont / FontNoiDungDam, 64,
        maGiaoDien, soHuuFontNoiDungDam_);
    if (!soHuuFontNoiDungDam_)
        fontNoiDungDam_ = taiFontTuTep(fontWindows(L"seguisb.ttf"), 64,
            maGiaoDien, soHuuFontNoiDungDam_);

    const std::vector<int> maQuan = maChuQuanCo();
    fontQuanCo_ = taiFontTuTep(thuMucGoc_ / "vendor" / "fonts" / "NotoSansTC-Xiangqi.ttf", 42,
        maQuan, soHuuFontQuanCo_);
    if (!soHuuFontQuanCo_)
        fontQuanCo_ = taiFontTuTep(fontWindows(L"ARIALUNI.ttf"), 42, maQuan, soHuuFontQuanCo_);
    if (!soHuuFontNoiDung_) fontNoiDung_ = GetFontDefault();
    if (!soHuuFontNoiDungDam_) fontNoiDungDam_ = fontNoiDung_;
    if (!soHuuFontQuanCo_) fontQuanCo_ = GetFontDefault();
    return IsFontValid(fontNoiDung_) &&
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
        buocTai_ = TongBuoc;
        return false;
    }
    thuMucGoc_ = *goc;
    return true;
}

bool TaiNguyenGame::taiBuocTiepTheo()
{
    if (buocTai_ >= TongBuoc) return false;

    const auto asset = thuMucGoc_ / L"asset";
    bool ok = false;
    switch (buocTai_ - 3)
    {
    case -3:
        ok = !std::filesystem::exists(asset / L"game" / L"backgrounds" / L"menu-hero-bg.png") ||
            taiTexture(asset / L"game" / L"backgrounds" / L"menu-hero-bg.png", nenMenuHero_);
        ManHinhDangTai::datNenHero(hopLe(nenMenuHero_) ? &nenMenuHero_ : nullptr);
        break;
    case -2:
        ok = !std::filesystem::exists(asset / L"game" / L"backgrounds" / L"menu-hero-bg-narrow.png") ||
            taiTexture(asset / L"game" / L"backgrounds" / L"menu-hero-bg-narrow.png", nenMenuHeroDoc_);
        ManHinhDangTai::datNenHeroDoc(hopLe(nenMenuHeroDoc_) ? &nenMenuHeroDoc_ : nullptr);
        break;
    case -1:
        ok = !std::filesystem::exists(asset / L"game" / L"branding" / L"logo-xiangqi.png") ||
            taiTexture(asset / L"game" / L"branding" / L"logo-xiangqi.png", logoXiangqi_);
        break;
    case 0: ok = taiTexture(asset / L"game" / L"backgrounds" / L"menu-scene-clean.png", canhMenu_, CanhNen); break;
    case 1: ok = taiTexture(asset / L"game" / L"boards" / L"board-clean.png", banCo_, CanhBanCo, &khungAnhBanCo_); break;
    case 2: ok = taiTexture(asset / tenAnhGiaoDien(), nenGiaoDien_, CanhNen); break;
    case 3: ok = taiTexture(asset / L"game" / L"avatars" / L"avatar-red-concept.png", avatarDo_, CanhAvatar); break;
    case 4: ok = taiTexture(asset / L"game" / L"avatars" / L"avatar-teal-concept.png", avatarXanh_, CanhAvatar); break;
    case 5: ok = taiTexture(asset / L"game" / L"pieces" / L"piece-red-base.png", quanDo_, CanhQuanCo); break;
    case 6: ok = taiTexture(asset / L"game" / L"pieces" / L"piece-teal-base.png", quanXanh_, CanhQuanCo); break;
    case 7: ok = taiTexture(asset / L"game" / L"pieces" / L"piece-general-red-candidate-v1.png", tuongDoThuNghiem_, CanhQuanCo); break;
    case 8: ok = taiTexture(asset / L"game" / L"pieces" / L"piece-general-teal-candidate-v1.png", tuongXanhThuNghiem_, CanhQuanCo); break;
    case 9: ok = taiTexture(asset / L"game" / L"ui" / L"match-components-clean.png", thanhPhanVanDau_); break;
    case 10: ok = taiTexture(asset / L"game" / L"ui" / L"hud-player-frame.png", khungHud_, CanhNutVaThe); break;
    case 11: ok = taiTexture(asset / L"game" / L"ui" / L"settings-guide-panel.png", bangGiay_); break;
    case 12: ok = taiTexture(asset / L"game" / L"ui" / L"guide-text-only-clean.png", anhHuongDanSach_); break;
    case 13: ok = taiTexture(asset / L"game" / L"buttons" / L"back-arrow-clean.png", muiTenQuayLai_); break;
    case 14: ok = taiTexture(asset / L"game" / L"buttons" / L"menu-play-clean.png", nutMenuPlay_, CanhNutVaThe); break;
    case 15: ok = taiTexture(asset / L"game" / L"buttons" / L"menu-load-clean.png", nutMenuLoad_, CanhNutVaThe); break;
    case 16: ok = taiTexture(asset / L"game" / L"buttons" / L"menu-guide-clean.png", nutMenuGuide_, CanhNutVaThe); break;
    case 17: ok = taiTexture(asset / L"game" / L"buttons" / L"menu-settings-clean.png", nutMenuSetting_, CanhNutVaThe); break;
    case 18: ok = taiTexture(asset / L"game" / L"buttons" / L"menu-exit-clean.png", nutMenuExit_, CanhNutVaThe); break;
    case 19: ok = taiTexture(asset / L"game" / L"buttons" / L"match-save-button-clean.png", nutLuuVan_, CanhNutVaThe); break;
    case 20:
    {
        const auto tep = asset / L"game" / L"branding" / L"logo-emblem.png";
        ok = !std::filesystem::exists(tep) || taiTexture(tep, logo_);
        ManHinhDangTai::datLogo(hopLe(logo_) ? &logo_ : nullptr);
        break;
    }
    case 21: case 22: case 23: case 24: case 25: case 26:
    case 27: case 28: case 29: case 30: case 31: case 32:
    {
        static const std::array<const wchar_t*, 4> ThuMucSkin{
            L"graffiti", L"go-co-dien", L"dem-neon", L"giay-muc"
        };
        const int chiSoTai = buocTai_ - 3 - 21;
        const int chiSoSkin = chiSoTai / 3;
        const int loaiAnh = chiSoTai % 3;
        const auto thuMuc = asset / L"game" / L"skins" / ThuMucSkin[static_cast<std::size_t>(chiSoSkin)];
        const auto tep = thuMuc / (loaiAnh == 0 ? L"board.png" :
            (loaiAnh == 1 ? L"piece-red.png" : L"piece-teal.png"));
        Texture2D& dich = loaiAnh == 0 ? banCoTheoSkin_[static_cast<std::size_t>(chiSoSkin)] :
            (loaiAnh == 1 ? quanDoTheoSkin_[static_cast<std::size_t>(chiSoSkin)] :
                quanXanhTheoSkin_[static_cast<std::size_t>(chiSoSkin)]);
        ok = !std::filesystem::exists(tep) || taiTexture(tep, dich, loaiAnh == 0 ? CanhBanCo : CanhQuanCo);
        break;
    }
    case 33: ok = !std::filesystem::exists(asset / L"game" / L"buttons" / L"btn-resign.png") ||
        taiTexture(asset / L"game" / L"buttons" / L"btn-resign.png", nutXinThuaConcept_, CanhNutVaThe); break;
    case 34: ok = !std::filesystem::exists(asset / L"game" / L"buttons" / L"btn-draw.png") ||
        taiTexture(asset / L"game" / L"buttons" / L"btn-draw.png", nutCauHoaConcept_, CanhNutVaThe); break;
    case 35: ok = !std::filesystem::exists(asset / L"game" / L"buttons" / L"btn-undo.png") ||
        taiTexture(asset / L"game" / L"buttons" / L"btn-undo.png", nutHoanNuocConcept_, CanhNutVaThe); break;
    case 36: ok = !std::filesystem::exists(asset / L"game" / L"ui" / L"player-plate.png") ||
        taiTexture(asset / L"game" / L"ui" / L"player-plate.png", khungNguoiChoiConcept_); break;
    case 37: ok = !std::filesystem::exists(asset / L"game" / L"buttons" / L"btn-save.png") ||
        taiTexture(asset / L"game" / L"buttons" / L"btn-save.png", nutLuuConcept_); break;
    case 38: ok = !std::filesystem::exists(asset / L"game" / L"buttons" / L"btn-default.png") ||
        taiTexture(asset / L"game" / L"buttons" / L"btn-default.png", nutMacDinhConcept_, CanhNutVaThe); break;
    case 39: ok = !std::filesystem::exists(asset / L"game" / L"ui" / L"toggle-onoff.png") ||
        taiTexture(asset / L"game" / L"ui" / L"toggle-onoff.png", congTacConcept_); break;
    case 40: ok = !std::filesystem::exists(asset / L"game" / L"ui" / L"label-sound.png") ||
        taiTexture(asset / L"game" / L"ui" / L"label-sound.png", nhanAmThanhConcept_, CanhNutVaThe); break;
    case 41: ok = !std::filesystem::exists(asset / L"game" / L"ui" / L"card-pvp.png") ||
        taiTexture(asset / L"game" / L"ui" / L"card-pvp.png", thePvpConcept_, CanhNutVaThe); break;
    case 42: ok = !std::filesystem::exists(asset / L"game" / L"ui" / L"card-ai.png") ||
        taiTexture(asset / L"game" / L"ui" / L"card-ai.png", theMayConcept_, CanhNutVaThe); break;
    case 43: ok = !std::filesystem::exists(asset / L"game" / L"ui" / L"difficulty-panel.png") ||
        taiTexture(asset / L"game" / L"ui" / L"difficulty-panel.png", bangDoKhoConcept_, CanhNutVaThe); break;
    case 44: ok = !std::filesystem::exists(asset / L"game" / L"buttons" / L"btn-history.png") ||
        taiTexture(asset / L"game" / L"buttons" / L"btn-history.png", nutLichSuConcept_, CanhNutVaThe); break;
    case 45: ok = !std::filesystem::exists(asset / L"game" / L"ui" / L"panel-concrete.png") ||
        taiTexture(asset / L"game" / L"ui" / L"panel-concrete.png", tamBeTongConcept_); break;
    case 46: ok = !std::filesystem::exists(asset / L"game" / L"ui" / L"paper-card.png") ||
        taiTexture(asset / L"game" / L"ui" / L"paper-card.png", theGiayConcept_); break;
    case 47: ok = !std::filesystem::exists(asset / L"game" / L"ui" / L"tape-strip.png") ||
        taiTexture(asset / L"game" / L"ui" / L"tape-strip.png", bangKeoConcept_); break;
    case 48: ok = !std::filesystem::exists(asset / L"game" / L"buttons" / L"btn-redo.png") ||
        taiTexture(asset / L"game" / L"buttons" / L"btn-redo.png", nutLamLaiConcept_, CanhNutVaThe); break;
    case 49: ok = !std::filesystem::exists(asset / L"game" / L"buttons" / L"btn-hint.png") ||
        taiTexture(asset / L"game" / L"buttons" / L"btn-hint.png", nutGoiYConcept_, CanhNutVaThe); break;
    case 50: ok = !std::filesystem::exists(asset / L"game" / L"buttons" / L"btn-menu.png") ||
        taiTexture(asset / L"game" / L"buttons" / L"btn-menu.png", nutMenuPhuConcept_); break;
    case 51: ok = !std::filesystem::exists(asset / L"game" / L"ui" / L"archive-frame.png") ||
        taiTexture(asset / L"game" / L"ui" / L"archive-frame.png", khungLichSu_); break;
    case 52: ok = taiTexture(asset / L"game" / L"backgrounds" / L"focus.png", nenTapTrung_, CanhNen); break;
    default: ok = true; break;
    }
    if (buocTai_ >= 3 && buocTai_ < 23) cacBuocTaiThanhCong_ = cacBuocTaiThanhCong_ && ok;
    ++buocTai_;
    if (buocTai_ == TongBuoc)
    {
        sanSang_ = cacBuocTaiThanhCong_;
        HopThoai::datTaiNguyen(this);
    }
    return ok;
}

bool TaiNguyenGame::daTaiXong() const { return buocTai_ >= TongBuoc; }
float TaiNguyenGame::tienDoTai() const { return std::clamp(static_cast<float>(buocTai_) / TongBuoc, 0.0f, 1.0f); }

void TaiNguyenGame::giaiPhongAnh()
{
    Texture2D* textures[] = { &banCo_, &nenGiaoDien_, &nenTapTrung_, &avatarDo_, &avatarXanh_, &quanDo_, &quanXanh_,
        &tuongDoThuNghiem_, &tuongXanhThuNghiem_, &thanhPhanVanDau_, &khungHud_, &bangGiay_,
        &canhMenu_, &nenMenuHero_, &nenMenuHeroDoc_, &logoXiangqi_, &anhHuongDanSach_, &muiTenQuayLai_, &nutMenuPlay_, &nutMenuLoad_, &nutMenuGuide_,
        &nutMenuSetting_, &nutMenuExit_, &nutLuuVan_, &nutXinThuaConcept_, &nutCauHoaConcept_,
        &nutHoanNuocConcept_, &nutLamLaiConcept_, &nutGoiYConcept_, &nutMenuPhuConcept_,
        &khungNguoiChoiConcept_, &nutLuuConcept_, &nutMacDinhConcept_,
        &congTacConcept_, &nhanAmThanhConcept_, &thePvpConcept_, &theMayConcept_, &bangDoKhoConcept_,
        &khungLichSu_, &nutLichSuConcept_, &tamBeTongConcept_, &theGiayConcept_, &bangKeoConcept_ };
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
    ManHinhDangTai::datLogo(nullptr);
    ManHinhDangTai::datNenHero(nullptr);
    ManHinhDangTai::datNenHeroDoc(nullptr);
    if (hopLe(logo_)) UnloadTexture(logo_);
    logo_ = {};
    khungAnhBanCo_ = {};
    buocTai_ = 0;
    cacBuocTaiThanhCong_ = false;
    sanSang_ = false;
}

void TaiNguyenGame::giaiPhong()
{
    HopThoai::datTaiNguyen(nullptr);
    giaiPhongAnh();
    if (soHuuFontQuanCo_) UnloadFont(fontQuanCo_);
    if (soHuuFontNoiDungDam_) UnloadFont(fontNoiDungDam_);
    if (soHuuFontNoiDung_) UnloadFont(fontNoiDung_);
    fontQuanCo_ = {};
    fontNoiDung_ = {};
    fontNoiDungDam_ = {};
    soHuuFontQuanCo_ = false;
    soHuuFontNoiDung_ = false;
    soHuuFontNoiDungDam_ = false;
}

bool TaiNguyenGame::sanSang() const { return sanSang_; }
const std::filesystem::path& TaiNguyenGame::thuMucGoc() const { return thuMucGoc_; }
Font TaiNguyenGame::fontTieuDe() const { return fontNoiDungDam_; }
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
bool TaiNguyenGame::coQuanSkin(SkinBanCo skin, Phe phe) const
{
    const std::size_t i = static_cast<std::size_t>(skin);
    const auto& bo = phe == Phe::Do ? quanDoTheoSkin_ : quanXanhTheoSkin_;
    return i < bo.size() && hopLe(bo[i]);
}
const Texture2D& TaiNguyenGame::logo() const { return logo_; }
const Texture2D& TaiNguyenGame::logoXiangqi() const { return logoXiangqi_; }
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
const Texture2D& TaiNguyenGame::nenMenuHero() const { return nenMenuHero_; }
const Texture2D& TaiNguyenGame::nenMenuHeroDoc() const { return nenMenuHeroDoc_; }
const Texture2D& TaiNguyenGame::anhHuongDanSach() const { return anhHuongDanSach_; }
const Texture2D& TaiNguyenGame::muiTenQuayLai() const { return muiTenQuayLai_; }
const Texture2D& TaiNguyenGame::nutMenuPlay() const { return nutMenuPlay_; }
const Texture2D& TaiNguyenGame::nutMenuLoad() const { return nutMenuLoad_; }
const Texture2D& TaiNguyenGame::nutMenuGuide() const { return nutMenuGuide_; }
const Texture2D& TaiNguyenGame::nutMenuSetting() const { return nutMenuSetting_; }
const Texture2D& TaiNguyenGame::nutMenuExit() const { return nutMenuExit_; }
const Texture2D& TaiNguyenGame::nutLuuVan() const { return nutLuuVan_; }
const Texture2D& TaiNguyenGame::nutXinThuaConcept() const { return nutXinThuaConcept_; }
const Texture2D& TaiNguyenGame::nutCauHoaConcept() const { return nutCauHoaConcept_; }
const Texture2D& TaiNguyenGame::nutHoanNuocConcept() const { return nutHoanNuocConcept_; }
const Texture2D& TaiNguyenGame::nutLamLaiConcept() const { return nutLamLaiConcept_; }
const Texture2D& TaiNguyenGame::nutGoiYConcept() const { return nutGoiYConcept_; }
const Texture2D& TaiNguyenGame::nutMenuPhuConcept() const { return nutMenuPhuConcept_; }
const Texture2D& TaiNguyenGame::khungNguoiChoiConcept() const { return khungNguoiChoiConcept_; }
const Texture2D& TaiNguyenGame::nutLuuConcept() const
{
    return hopLe(nutLuuConcept_) ? nutLuuConcept_ : nutLuuVan_;
}
const Texture2D& TaiNguyenGame::nutMacDinhConcept() const { return nutMacDinhConcept_; }
const Texture2D& TaiNguyenGame::congTacConcept() const { return congTacConcept_; }
const Texture2D& TaiNguyenGame::nhanAmThanhConcept() const { return nhanAmThanhConcept_; }
const Texture2D& TaiNguyenGame::thePvpConcept() const { return thePvpConcept_; }
const Texture2D& TaiNguyenGame::theMayConcept() const { return theMayConcept_; }
const Texture2D& TaiNguyenGame::bangDoKhoConcept() const { return bangDoKhoConcept_; }
const Texture2D& TaiNguyenGame::nutLichSuConcept() const
{
    return hopLe(nutLichSuConcept_) ? nutLichSuConcept_ : nutMenuLoad_;
}
const Texture2D& TaiNguyenGame::tamBeTongConcept() const
{
    return hopLe(tamBeTongConcept_) ? tamBeTongConcept_ : bangGiay_;
}
const Texture2D& TaiNguyenGame::theGiayConcept() const
{
    return hopLe(theGiayConcept_) ? theGiayConcept_ : bangGiay_;
}
const Texture2D& TaiNguyenGame::bangKeoConcept() const { return bangKeoConcept_; }
