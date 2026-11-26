#include "ManHinhMenu.h"

#include "NutQuayLai.h"
#include "UiDungChung.h"

#include <algorithm>

namespace
{
Rectangle khungNutMenu(int w, int h, int i)
{
    const bool hep = w < 700;
    const float rong = hep ? std::max(180.0f, w - 32.0f) : std::clamp(w * 0.285f, 305.0f, 420.0f);
    const float cao = std::clamp(h * 0.102f, 68.0f, 92.0f);
    const float khoang = std::clamp(h * 0.016f, 9.0f, 14.0f);
    const float x = hep ? (w - rong) * 0.5f : w - rong - std::clamp(w * 0.025f, 20.0f, 42.0f);
    const float yDau = std::clamp(h * 0.205f, 145.0f, 190.0f);
    return { x, yDau + i * (cao + khoang), rong, cao };
}

Rectangle khungNhapTen(int w, int h, int i)
{
    const Rectangle neo = khungNutMenu(w, h, 0);
    const float y = (w < 700 ? 84.0f : std::clamp(h * 0.128f, 86.0f, 112.0f)) + i * 48.0f;
    return { neo.x + 12.0f, y, neo.width - 24.0f, 39.0f };
}

void themKyTu(std::string& text, int codepoint)
{
    if (codepoint < 32 || text.size() >= 36) return;
    int doDai = 0;
    const char* utf8 = CodepointToUTF8(codepoint, &doDai);
    if (utf8 && doDai > 0 && text.size() + doDai <= 36) text.append(utf8, doDai);
}

}

ManHinhMenuUi::ManHinhMenuUi(const TaiNguyenGame& taiNguyen) : taiNguyen_(taiNguyen) {}

void ManHinhMenuUi::veCanhMenu() const
{
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Color{ 10, 10, 12, 255 });
    const Texture2D& texture = taiNguyen_.canhMenu();
    const int w = GetScreenWidth(), h = GetScreenHeight();
    if (w < 700)
    {
        const float tiLe = std::max(w / static_cast<float>(texture.width), h / static_cast<float>(texture.height));
        const float rongNguon = w / tiLe, caoNguon = h / tiLe;
        const Rectangle nguon{ (texture.width - rongNguon) * 0.36f,
            (texture.height - caoNguon) * 0.5f, rongNguon, caoNguon };
        DrawTexturePro(texture, nguon, { 0, 0, static_cast<float>(w), static_cast<float>(h) }, {}, 0, WHITE);
        DrawRectangle(0, 0, w, h, Color{ 6, 6, 9, 148 });
    }
    else
    {
        const float cao = static_cast<float>(h);
        const float rong = cao * texture.width / static_cast<float>(texture.height);
        DrawTexturePro(texture, { 0, 0, static_cast<float>(texture.width), static_cast<float>(texture.height) },
            { 0, 0, rong, cao }, {}, 0, WHITE);
        DrawRectangleGradientH(static_cast<int>(w * 0.63f), 0,
            w - static_cast<int>(w * 0.63f), h,
            Color{ 7, 7, 9, 20 }, Color{ 7, 7, 9, 232 });
    }
}

bool ManHinhMenuUi::veNutAnh(Font font, const Texture2D& texture, Rectangle dich,
    const char* nhan, bool dangChon) const
{
    const bool hover = CheckCollisionPointRec(GetMousePosition(), dich);
    DrawTexturePro(texture, { 0, 0, static_cast<float>(texture.width), static_cast<float>(texture.height) },
        dich, {}, 0, WHITE);
    const Rectangle vungChu{ dich.x + dich.width * 0.34f, dich.y + dich.height * 0.08f,
        dich.width * 0.61f, dich.height * 0.84f };
    if (hover || dangChon)
        DrawRectangleRoundedLinesEx(dich, 0.1f, 6, dangChon ? 4.0f : 3.0f, Color{ 255, 238, 135, 245 });
    const float co = std::clamp(dich.height * 0.34f, 22.0f, 31.0f);
    Ui::veChu(font, nhan, vungChu.x + (vungChu.width - Ui::rongChu(font, nhan, co)) * 0.5f,
        vungChu.y + (vungChu.height - co) * 0.43f, co, Color{ 18, 18, 19, 255 });
    return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

std::optional<int> ManHinhMenuUi::veMenuChinh(Font font, const BanDich& d, int mucChon, bool coVanLuu) const
{
    veCanhMenu();
    const Rectangle dau = khungNutMenu(GetScreenWidth(), GetScreenHeight(), 0);
    const char* title = d.lay(KhoaChu::TieuDe);
    const float coTieuDe = std::clamp(GetScreenHeight() * 0.065f, 38.0f, 56.0f);
    Ui::veChu(font, title, dau.x + (dau.width - Ui::rongChu(font, title, coTieuDe)) * 0.5f,
        std::clamp(GetScreenHeight() * 0.075f, 42.0f, 68.0f), coTieuDe, Color{ 255, 243, 202, 255 });
    const char* trangThaiLuu = d.lay(coVanLuu ? KhoaChu::CoVanLuu : KhoaChu::ChuaCoVanLuu);
    Ui::veChu(font, trangThaiLuu, dau.x + (dau.width - Ui::rongChu(font, trangThaiLuu, 17)) * 0.5f,
        std::clamp(GetScreenHeight() * 0.15f, 105.0f, 130.0f), 17,
        coVanLuu ? Color{ 154, 202, 27, 255 } : Color{ 205, 198, 182, 255 });

    const Texture2D* texture[] = { &taiNguyen_.nutMenuPlay(), &taiNguyen_.nutMenuLoad(),
        &taiNguyen_.nutMenuGuide(), &taiNguyen_.nutMenuSetting(), &taiNguyen_.nutMenuExit() };
    const KhoaChu nhan[] = { KhoaChu::VanMoi, KhoaChu::TaiVan, KhoaChu::MoHuongDan, KhoaChu::CaiDat, KhoaChu::Thoat };
    for (int i = 0; i < 5; ++i)
        if (veNutAnh(font, *texture[i], khungNutMenu(GetScreenWidth(), GetScreenHeight(), i),
            d.lay(nhan[i]), mucChon == i)) return i;
    return std::nullopt;
}

std::optional<int> ManHinhMenuUi::veChonVan(Font font, const BanDich& d, int mucChon,
    CheDoChoi cheDo, CauHinhCo cauHinh, std::string& tenDo, std::string& tenXanh,
    int& oNhapTen) const
{
    veCanhMenu();
    const Rectangle dau = khungNutMenu(GetScreenWidth(), GetScreenHeight(), 0);
    const char* title = d.lay(KhoaChu::VanMoi);
    const bool hep = GetScreenWidth() < 700;
    const float coTieuDe = hep ? 34.0f : 43.0f;
    Ui::veChu(font, title, dau.x + (dau.width - Ui::rongChu(font, title, coTieuDe)) * 0.5f,
        hep ? 28.0f : 62.0f, coTieuDe, RAYWHITE);

    std::string* ten[] = { &tenDo, &tenXanh };
    const KhoaChu nhanTen[] = { KhoaChu::TenNguoiChoiDo, KhoaChu::TenNguoiChoiXanh };
    for (int i = 0; i < 2; ++i)
    {
        const Rectangle r = khungNhapTen(GetScreenWidth(), GetScreenHeight(), i);
        const bool khoa = i == 1 && cheDo == CheDoChoi::DauMay;
        const bool hover = !khoa && CheckCollisionPointRec(GetMousePosition(), r);
        if (hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) oNhapTen = i;
        const Color mau = i == 0 ? Color{ 255, 92, 82, 255 } : Color{ 71, 226, 216, 255 };
        Ui::veChu(font, d.lay(nhanTen[i]), r.x, r.y, 13, Color{ 230, 225, 213, 255 });
        const char* giaTri = khoa ? (d.ngonNgu() == NgonNgu::TiengViet ? "MÁY" : "COMPUTER") : ten[i]->c_str();
        Ui::veChu(font, giaTri, r.x, r.y + 16.0f, 18, RAYWHITE);
        DrawLineEx({ r.x, r.y + r.height }, { r.x + r.width, r.y + r.height },
            oNhapTen == i ? 3.0f : 1.5f, oNhapTen == i ? mau : Color{ mau.r, mau.g, mau.b, 145 });
    }
    if (oNhapTen >= 0)
    {
        std::string& dangNhap = *ten[oNhapTen];
        for (int codepoint = GetCharPressed(); codepoint > 0; codepoint = GetCharPressed())
            themKyTu(dangNhap, codepoint);
        if (IsKeyPressed(KEY_BACKSPACE) && !dangNhap.empty())
        {
            do { dangNhap.pop_back(); } while (!dangNhap.empty() &&
                (static_cast<unsigned char>(dangNhap.back()) & 0xC0) == 0x80);
        }
        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER) || IsKeyPressed(KEY_ESCAPE)) oNhapTen = -1;
    }
    const char* mode = cheDo == CheDoChoi::HaiNguoi ? d.lay(KhoaChu::HaiNguoi) : d.lay(KhoaChu::DauMay);
    const char* setup = cauHinh == CauHinhCo::TieuChuan ? d.lay(KhoaChu::CoTieuChuan) : d.lay(KhoaChu::CoChap);
    const char* nhan[] = { mode, setup, d.lay(KhoaChu::BatDau) };
    const Texture2D* texture[] = { &taiNguyen_.nutMenuGuide(), &taiNguyen_.nutMenuSetting(), &taiNguyen_.nutMenuPlay() };
    for (int i = 0; i < 3; ++i)
    {
        Rectangle r = khungNutMenu(GetScreenWidth(), GetScreenHeight(), i + 1);
        if (veNutAnh(font, *texture[i], r, nhan[i], mucChon == i)) return i;
    }
    if (cauHinh == CauHinhCo::ChapXeDo)
        Ui::veChu(font, d.lay(KhoaChu::PheChap), dau.x, khungNutMenu(GetScreenWidth(), GetScreenHeight(), 4).y + 8,
            16, Color{ 255, 207, 100, 255 });
    if (NutQuayLai::ve(taiNguyen_.muiTenQuayLai(), font, d)) return 3;
    return std::nullopt;
}

std::optional<int> ManHinhMenuUi::veChonVanLuu(Font font, const BanDich& d,
    const std::vector<MucVanLuu>& cacVan, int mucChon) const
{
    veCanhMenu();
    const int w = GetScreenWidth(), h = GetScreenHeight();
    const float rong = std::min(w - 32.0f, 760.0f);
    const float x = (w - rong) * 0.5f;
    const float coTieuDe = std::clamp(h * 0.058f, 28.0f, 48.0f);
    const char* title = d.lay(KhoaChu::ChonVanLuu);
    Ui::veChu(font, title, (w - Ui::rongChu(font, title, coTieuDe)) * 0.5f,
        std::clamp(h * 0.055f, 24.0f, 52.0f), coTieuDe, RAYWHITE);

    if (cacVan.empty())
    {
        const char* trong = d.lay(KhoaChu::KhongCoTepLuu);
        Ui::veChu(font, trong, (w - Ui::rongChu(font, trong, 24)) * 0.5f,
            h * 0.38f, 24, Color{ 226, 218, 198, 255 });
    }
    else
    {
        const int toiDa = h < 700 ? 4 : 6;
        const int dau = std::max(0, std::min(mucChon - toiDa + 1,
            static_cast<int>(cacVan.size()) - toiDa));
        const int cuoi = std::min(static_cast<int>(cacVan.size()), dau + toiDa);
        const float cao = std::clamp(h * 0.095f, 60.0f, 78.0f);
        const float yDau = std::clamp(h * 0.16f, 105.0f, 138.0f);
        for (int i = dau; i < cuoi; ++i)
        {
            const Rectangle r{ x, yDau + (i - dau) * (cao + 10.0f), rong, cao };
            const bool hover = CheckCollisionPointRec(GetMousePosition(), r);
            const bool chon = i == mucChon;
            DrawRectangleRounded(r, 0.12f, 8, Color{ 16, 16, 20,
                static_cast<unsigned char>(hover || chon ? 244 : 218) });
            DrawRectangleRoundedLinesEx(r, 0.12f, 8, chon ? 3.0f : 1.5f,
                cacVan[i].hopLe ? Color{ 18, 202, 193, static_cast<unsigned char>(chon ? 255 : 190) } :
                Color{ 238, 49, 49, 230 });
            Ui::veChu(font, cacVan[i].ten.c_str(), r.x + 18, r.y + 10, 21, RAYWHITE);
            Ui::veChu(font, cacVan[i].chiTiet.c_str(), r.x + 18, r.y + 38, 15,
                cacVan[i].hopLe ? Color{ 205, 216, 210, 255 } : Color{ 255, 145, 132, 255 });
            if (hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) return i;
        }
    }
    if (NutQuayLai::ve(taiNguyen_.muiTenQuayLai(), font, d)) return -1;
    return std::nullopt;
}
