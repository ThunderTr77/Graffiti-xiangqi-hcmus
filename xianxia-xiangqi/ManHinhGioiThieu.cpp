#include "ManHinhGioiThieu.h"

#include "NutQuayLai.h"
#include "UiDungChung.h"

#include <algorithm>
#include <array>
#include <string>

namespace
{
constexpr std::array<const char*, 3> ThanhVienNhom = {
    "Trần Gia Sang - 25310031",
    "Trương Hoài Đức - 25310050",
    "Cao Thanh Danh - 25310004"
};

Rectangle boCucBang(int rong, int cao)
{
    const Rectangle quayLai = NutQuayLai::boCuc(rong, cao);
    if (rong < 700)
    {
        const float y = std::clamp(cao * 0.235f, 168.0f, 198.0f);
        return { 12.0f, y, rong - 24.0f, quayLai.y - y - 12.0f };
    }
    const float x = std::clamp(rong * 0.37f, 360.0f, 500.0f);
    const float y = std::clamp(cao * 0.16f, 78.0f, 132.0f);
    return { x, y, rong - x - 28.0f, std::min(quayLai.y - y - 16.0f, cao * 0.58f) };
}

void veTieuDeCanGiua(Font font, const char* text, Rectangle khung, float y,
    float coMongMuon, float coNhoNhat, Color mau)
{
    const float co = Ui::coChuVuaKhung(font, text, coMongMuon, khung.width - 36.0f, coNhoNhat);
    Ui::veChu(font, text, khung.x + (khung.width - Ui::rongChu(font, text, co)) * 0.5f,
        y, co, mau);
}
}

ManHinhGioiThieu::ManHinhGioiThieu(const TaiNguyenGame& tn)
    : taiNguyen_(tn)
{
}

bool ManHinhGioiThieu::ve(Font fontTieuDe, Font fontNoiDung, const BanDich& d)
{
    const int rong = GetScreenWidth();
    const int cao = GetScreenHeight();
    Ui::veNenPhuKin(taiNguyen_.nenGiaoDien(), Color{ 5, 6, 9, 78 }, rong < 700 ? 0.22f : 0.5f, 0.5f);

    const Rectangle bang = boCucBang(rong, cao);
    DrawRectangleRounded({ bang.x + 7.0f, bang.y + 9.0f, bang.width, bang.height },
        0.055f, 10, Color{ 0, 0, 0, 150 });
    DrawRectangleRounded(bang, 0.055f, 10, Color{ 18, 20, 24, 246 });
    DrawRectangleRoundedLinesEx(bang, 0.055f, 10, 3.0f, Color{ 200, 243, 29, 255 });
    DrawLineEx({ bang.x + 24.0f, bang.y + bang.height * 0.285f },
        { bang.x + bang.width - 24.0f, bang.y + bang.height * 0.285f }, 3.0f,
        Color{ 51, 213, 203, 230 });

    const Texture2D& logo = taiNguyen_.logo();
    if (logo.id != 0)
    {
        const float kichLogo = std::clamp(bang.height * 0.19f, 46.0f, 76.0f);
        DrawTexturePro(logo, { 0, 0, static_cast<float>(logo.width), static_cast<float>(logo.height) },
            { bang.x + 20.0f, bang.y + 14.0f, kichLogo, kichLogo }, {}, 0.0f, WHITE);
    }

    const float coGame = std::clamp(std::min(bang.width * 0.095f, bang.height * 0.15f), 32.0f, 58.0f);
    veTieuDeCanGiua(fontTieuDe, d.lay(KhoaChu::TieuDe), bang, bang.y + bang.height * 0.055f,
        coGame, 26.0f, Color{ 247, 243, 225, 255 });
    const float coAbout = std::clamp(bang.height * 0.065f, 20.0f, 30.0f);
    veTieuDeCanGiua(fontTieuDe, d.lay(KhoaChu::GioiThieu), bang,
        bang.y + bang.height * 0.19f, coAbout, 18.0f, Color{ 200, 243, 29, 255 });

    const float coMuc = std::clamp(std::min(bang.width * 0.052f, bang.height * 0.075f), 19.0f, 30.0f);
    const float coNoiDung = std::clamp(std::min(bang.width * 0.038f, bang.height * 0.058f), 15.0f, 23.0f);
    veTieuDeCanGiua(fontTieuDe, d.lay(KhoaChu::NhomThucHien), bang,
        bang.y + bang.height * 0.33f, coMuc, 17.0f, Color{ 247, 206, 76, 255 });

    const std::string giangVien = std::string(d.lay(KhoaChu::GiangVienHuongDan)) + ": Trương Toàn Thịnh";
    veTieuDeCanGiua(fontNoiDung, giangVien.c_str(), bang,
        bang.y + bang.height * 0.44f, coNoiDung, 13.0f, Color{ 238, 238, 232, 255 });

    veTieuDeCanGiua(fontTieuDe, d.lay(KhoaChu::ThanhVien), bang,
        bang.y + bang.height * 0.555f, coMuc * 0.92f, 17.0f, Color{ 83, 226, 215, 255 });
    for (std::size_t i = 0; i < ThanhVienNhom.size(); ++i)
        veTieuDeCanGiua(fontNoiDung, ThanhVienNhom[i], bang,
            bang.y + bang.height * (0.675f + static_cast<float>(i) * 0.09f),
            coNoiDung, 13.0f, Color{ 248, 247, 242, 255 });

    const bool bamQuayLai = NutQuayLai::ve(taiNguyen_.muiTenQuayLai(), fontNoiDung, d);
    return bamQuayLai || IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_BACKSPACE);
}
