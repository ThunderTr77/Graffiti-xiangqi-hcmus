#include "TaiNguyenGame.h"

#include "DuongDanTaiNguyen.h"

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <iterator>
#include <vector>

namespace
{
bool hopLe(Texture2D texture)
{
    return texture.id != 0 && texture.width > 0 && texture.height > 0;
}

std::filesystem::path tenAnhGiaoDien()
{
    return std::filesystem::path(L"Clean Runtime") / L"background-clean.png";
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

Font TaiNguyenGame::taiFontHeThong(bool choQuanCo, bool& soHuu)
{
    soHuu = false;
    char* windows = nullptr;
    std::size_t doDai = 0;
    _dupenv_s(&windows, &doDai, "WINDIR");
    if (!windows || doDai <= 1)
    {
        std::free(windows);
        return GetFontDefault();
    }
    auto duongDan = std::filesystem::path(windows) / "Fonts" /
        (choQuanCo ? "ARIALUNI.ttf" : "bahnschrift.ttf");
    if (!std::filesystem::exists(duongDan) && !choQuanCo)
        duongDan = std::filesystem::path(windows) / "Fonts" / "segoeuib.ttf";
    if (!std::filesystem::exists(duongDan))
        duongDan = std::filesystem::path(windows) / "Fonts" / "ARIALUNI.ttf";
    std::free(windows);
    if (!std::filesystem::exists(duongDan)) return GetFontDefault();

    const char* mauChu =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789 .,():;/%|!?[]+-Ýý"
        "ÀÁÂÃÈÉÊÌÍÒÓÔÕÙÚĂĐĨŨƠƯàáâãèéêìíòóôõùúăđĩũơư"
        "ẠẢẤẦẨẪẬẮẰẲẴẶẸẺẼẾỀỂỄỆỈỊỌỎỐỒỔỖỘỚỜỞỠỢỤỦỨỪỬỮỰỲỴỶỸ"
        "ạảấầẩẫậắằẳẵặẹẻẽếềểễệỉịọỏốồổỗộớờởỡợụủứừửữựỳỵỷỹ"
        u8"\u4fe5\u8eca\u76f8\u8c61\u508c\u99ac\u70ae\u7832\u5e25\u5c07\u4ed5\u58eb\u5175\u5352";
    int soMa = 0;
    int* maChu = LoadCodepoints(mauChu, &soMa);
    Font font = LoadFontEx(duongDan.string().c_str(), choQuanCo ? 42 : 40, maChu, soMa);
    UnloadCodepoints(maChu);
    if (!IsFontValid(font)) return GetFontDefault();
    SetTextureFilter(font.texture, TEXTURE_FILTER_BILINEAR);
    soHuu = true;
    return font;
}

bool TaiNguyenGame::taiPhongChu()
{
    if (soHuuFontGiaoDien_) UnloadFont(fontGiaoDien_);
    if (soHuuFontQuanCo_) UnloadFont(fontQuanCo_);
    fontGiaoDien_ = taiFontHeThong(false, soHuuFontGiaoDien_);
    fontQuanCo_ = taiFontHeThong(true, soHuuFontQuanCo_);
    return IsFontValid(fontGiaoDien_) && IsFontValid(fontQuanCo_);
}

bool TaiNguyenGame::tai()
{
    giaiPhongAnh();
    const auto goc = DuongDanTaiNguyen::timThuMucTaiNguyen();
    if (!goc) return false;
    thuMucGoc_ = *goc;
    const auto asset = thuMucGoc_ / L"asset";

    bool ok = true;
    ok = taiTexture(asset / L"Clean Runtime" / L"board-clean.png", banCo_, &khungAnhBanCo_) && ok;
    ok = taiTexture(asset / tenAnhGiaoDien(), nenGiaoDien_) && ok;
    ok = taiTexture(asset / L"Generated Concepts" / L"avatar-red-concept.png", avatarDo_) && ok;
    ok = taiTexture(asset / L"Generated Concepts" / L"avatar-teal-concept.png", avatarXanh_) && ok;
    ok = taiTexture(asset / L"Generated Runtime" / L"piece-red-base.png", quanDo_) && ok;
    ok = taiTexture(asset / L"Generated Runtime" / L"piece-teal-base.png", quanXanh_) && ok;
    ok = taiTexture(asset / L"Generated Runtime" / L"piece-general-red-candidate-v1.png", tuongDoThuNghiem_) && ok;
    ok = taiTexture(asset / L"Generated Runtime" / L"piece-general-teal-candidate-v1.png", tuongXanhThuNghiem_) && ok;
    ok = taiTexture(asset / L"Clean Runtime" / L"match-components-clean.png", thanhPhanVanDau_) && ok;
    ok = taiTexture(asset / L"Generated Runtime" / L"hud-player-frame.png", khungHud_) && ok;
    ok = taiTexture(asset / L"Generated Runtime" / L"settings-guide-panel.png", bangGiay_) && ok;
    ok = taiTexture(asset / L"Clean Runtime" / L"menu-scene-clean.png", canhMenu_) && ok;
    ok = taiTexture(asset / L"Clean Runtime" / L"guide-text-only-clean.png", anhHuongDanSach_) && ok;
    ok = taiTexture(asset / L"Clean Runtime" / L"back-arrow-clean.png", muiTenQuayLai_) && ok;
    ok = taiTexture(asset / L"Clean Runtime" / L"menu-play-clean.png", nutMenuPlay_) && ok;
    ok = taiTexture(asset / L"Clean Runtime" / L"menu-load-clean.png", nutMenuLoad_) && ok;
    ok = taiTexture(asset / L"Clean Runtime" / L"menu-guide-clean.png", nutMenuGuide_) && ok;
    ok = taiTexture(asset / L"Clean Runtime" / L"menu-settings-clean.png", nutMenuSetting_) && ok;
    ok = taiTexture(asset / L"Clean Runtime" / L"menu-exit-clean.png", nutMenuExit_) && ok;
    ok = taiTexture(asset / L"Clean Runtime" / L"match-save-button-clean.png", nutLuuVan_) && ok;
    sanSang_ = ok;
    return sanSang_;
}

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
    khungAnhBanCo_ = {};
    sanSang_ = false;
}

void TaiNguyenGame::giaiPhong()
{
    giaiPhongAnh();
    if (soHuuFontQuanCo_) UnloadFont(fontQuanCo_);
    if (soHuuFontGiaoDien_) UnloadFont(fontGiaoDien_);
    fontQuanCo_ = {};
    fontGiaoDien_ = {};
    soHuuFontQuanCo_ = false;
    soHuuFontGiaoDien_ = false;
}

bool TaiNguyenGame::sanSang() const { return sanSang_; }
const std::filesystem::path& TaiNguyenGame::thuMucGoc() const { return thuMucGoc_; }
Font TaiNguyenGame::fontGiaoDien() const { return fontGiaoDien_; }
Font TaiNguyenGame::fontQuanCo() const { return fontQuanCo_; }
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
