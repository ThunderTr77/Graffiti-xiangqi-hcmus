#include "TaiNguyenGame.h"

#include "DuongDanTaiNguyen.h"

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

std::filesystem::path tenAnhBanCo()
{
    return std::filesystem::path(L"\u1ea2nh b\u00e0n c\u1edd.png");
}

std::filesystem::path tenAnhGiaoDien()
{
    return std::filesystem::path(L"\u1ea2nh Giao Di\u1ec7n.png");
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
        std::wcerr << L"[TaiNguyenGame] Khong mo duoc: " << tep.native() << L'\n';
        return false;
    }
    std::vector<unsigned char> duLieu((std::istreambuf_iterator<char>(vao)), std::istreambuf_iterator<char>());
    if (duLieu.empty())
    {
        std::wcerr << L"[TaiNguyenGame] Tep rong: " << tep.native() << L'\n';
        return false;
    }

    const std::string duoi = tep.extension().string();
    Image anh = LoadImageFromMemory(duoi.c_str(), duLieu.data(), static_cast<int>(duLieu.size()));
    if (anh.data == nullptr)
    {
        std::wcerr << L"[TaiNguyenGame] Raylib khong doc duoc: " << tep.native() << L'\n';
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
        std::wcerr << L"[TaiNguyenGame] Khong tao duoc texture: " << tep.native() << L'\n';
        return false;
    }
    SetTextureFilter(dich, TEXTURE_FILTER_BILINEAR);
    std::wcout << L"[TaiNguyenGame] Da tai: " << tep.native() << L'\n';
    return true;
}

bool TaiNguyenGame::tai()
{
    giaiPhong();
    const auto goc = DuongDanTaiNguyen::timThuMucTaiNguyen();
    if (!goc) return false;
    thuMucGoc_ = *goc;
    const auto asset = thuMucGoc_ / L"asset";

    bool ok = true;
    ok = taiTexture(asset / tenAnhBanCo(), banCo_, &khungAnhBanCo_) && ok;
    ok = taiTexture(asset / tenAnhGiaoDien(), nenGiaoDien_) && ok;
    ok = taiTexture(asset / L"Generated Concepts" / L"avatar-red-concept.png", avatarDo_) && ok;
    ok = taiTexture(asset / L"Generated Concepts" / L"avatar-teal-concept.png", avatarXanh_) && ok;
    ok = taiTexture(asset / L"Generated Runtime" / L"piece-red-base.png", quanDo_) && ok;
    ok = taiTexture(asset / L"Generated Runtime" / L"piece-teal-base.png", quanXanh_) && ok;
    ok = taiTexture(asset / L"Generated Runtime" / L"hud-player-frame.png", khungHud_) && ok;
    sanSang_ = ok;
    return sanSang_;
}

void TaiNguyenGame::giaiPhong()
{
    Texture2D* textures[] = { &banCo_, &nenGiaoDien_, &avatarDo_, &avatarXanh_, &quanDo_, &quanXanh_, &khungHud_ };
    for (Texture2D* texture : textures)
    {
        if (hopLe(*texture)) UnloadTexture(*texture);
        *texture = {};
    }
    khungAnhBanCo_ = {};
    sanSang_ = false;
}

bool TaiNguyenGame::sanSang() const { return sanSang_; }
const std::filesystem::path& TaiNguyenGame::thuMucGoc() const { return thuMucGoc_; }
const Texture2D& TaiNguyenGame::banCo() const { return banCo_; }
Rectangle TaiNguyenGame::khungAnhBanCo() const { return khungAnhBanCo_; }
const Texture2D& TaiNguyenGame::nenGiaoDien() const { return nenGiaoDien_; }
const Texture2D& TaiNguyenGame::avatarDo() const { return avatarDo_; }
const Texture2D& TaiNguyenGame::avatarXanh() const { return avatarXanh_; }
const Texture2D& TaiNguyenGame::quanDo() const { return quanDo_; }
const Texture2D& TaiNguyenGame::quanXanh() const { return quanXanh_; }
const Texture2D& TaiNguyenGame::khungHud() const { return khungHud_; }
