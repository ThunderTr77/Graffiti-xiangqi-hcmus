#include "ManHinhMenu.h"

#include "NutQuayLai.h"
#include "UiDungChung.h"

#include <algorithm>

namespace
{
struct BoCucMenuChinh
{
    float x;
    float yDau;
    float rong;
    float cao;
    float khoang;
    float yTieuDe;
    float yTrangThai;
};

BoCucMenuChinh boCucMenuChinh(int w, int h)
{
    const bool hep = w < 700;
    const float le = hep ? 18.0f : std::clamp(w * 0.022f, 18.0f, 36.0f);
    const float yDau = hep
        ? std::clamp(h * 0.16f, 104.0f, 132.0f)
        : std::clamp(h * 0.18f, 92.0f, 150.0f);
    const float khoang = std::clamp(h * 0.011f, 5.0f, 10.0f);
    const float leDuoi = std::clamp(h * 0.026f, 12.0f, 26.0f);
    const float caoCoThe = (h - yDau - leDuoi - khoang * 5.0f) /
        static_cast<float>(static_cast<int>(MucMenuChinh::SoLuong));
    const float cao = std::clamp(caoCoThe, 52.0f, 86.0f);
    const float rongToiDa = hep
        ? std::max(180.0f, w - le * 2.0f)
        : std::clamp(w * 0.31f, 270.0f, 390.0f);
    const float rong = std::min(rongToiDa, cao * 4.25f);
    const float x = hep ? (w - rong) * 0.5f : w - rong - le;
    return { x, yDau, rong, cao, khoang,
        hep ? std::clamp(h * 0.035f, 20.0f, 34.0f) : std::clamp(h * 0.058f, 22.0f, 52.0f),
        hep ? std::clamp(h * 0.108f, 68.0f, 88.0f) : std::clamp(h * 0.13f, 61.0f, 118.0f) };
}

Rectangle khungNutMenuChinh(int w, int h, int i)
{
    const BoCucMenuChinh boCuc = boCucMenuChinh(w, h);
    return { boCuc.x, boCuc.yDau + i * (boCuc.cao + boCuc.khoang), boCuc.rong, boCuc.cao };
}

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

Rectangle khungNguonNut(const Texture2D& texture, const TaiNguyenGame& taiNguyen)
{
    // The cleaned button images are opaque and still contain a dark export mat.
    // Crop to the painted face so that no rectangular mat is stretched over the
    // graffiti behind the button.
    float trai = 0.025f, tren = 0.085f, phai = 0.965f, duoi = 0.885f;
    if (texture.id == taiNguyen.nutMenuPlay().id)
    {
        trai = 0.023f; tren = 0.068f; phai = 0.920f; duoi = 0.895f;
    }
    else if (texture.id == taiNguyen.nutMenuLoad().id)
    {
        trai = 0.029f; tren = 0.103f; phai = 0.918f; duoi = 0.840f;
    }
    else if (texture.id == taiNguyen.nutMenuGuide().id)
    {
        trai = 0.028f; tren = 0.093f; phai = 0.965f; duoi = 0.890f;
    }
    else if (texture.id == taiNguyen.nutMenuSetting().id)
    {
        trai = 0.055f; tren = 0.104f; phai = 0.920f; duoi = 0.830f;
    }
    else if (texture.id == taiNguyen.nutMenuExit().id)
    {
        trai = 0.031f; tren = 0.073f; phai = 0.981f; duoi = 0.875f;
    }
    return { texture.width * trai, texture.height * tren,
        texture.width * (phai - trai), texture.height * (duoi - tren) };
}

}

ManHinhMenuUi::ManHinhMenuUi(const TaiNguyenGame& taiNguyen) : taiNguyen_(taiNguyen) {}

void ManHinhMenuUi::veCanhMenu() const
{
    const Texture2D& texture = taiNguyen_.canhMenu();
    const int w = GetScreenWidth(), h = GetScreenHeight();
    DrawRectangle(0, 0, w, h, Color{ 10, 10, 12, 255 });
    if (w < 700)
    {
        // A portrait window cannot preserve the source aspect ratio and show the complete
        // scene at once.  Keeping the full source visible is preferable here: it retains
        // both characters, the board and every painted corner without letterboxing.
        DrawTexturePro(texture,
            { 0, 0, static_cast<float>(texture.width), static_cast<float>(texture.height) },
            { 0, 0, static_cast<float>(w), static_cast<float>(h) }, {}, 0, WHITE);
        DrawRectangle(0, 0, w, h, Color{ 6, 6, 9, 86 });
    }
    else
    {
        // Preserve the characters and most of the illustrated board at their natural
        // aspect ratio.  Only the right-hand graffiti field is expanded to absorb wider
        // aspect ratios, so there is never a black strip at the window edge.
        const float xTachNguon = texture.width * 0.75f;
        float xTachDich = xTachNguon * h / static_cast<float>(texture.height);
        xTachDich = std::clamp(xTachDich, w * 0.48f, w * 0.82f);
        DrawTexturePro(texture, { 0, 0, xTachNguon, static_cast<float>(texture.height) },
            { 0, 0, xTachDich, static_cast<float>(h) }, {}, 0, WHITE);
        DrawTexturePro(texture,
            { xTachNguon, 0, texture.width - xTachNguon, static_cast<float>(texture.height) },
            { xTachDich, 0, w - xTachDich, static_cast<float>(h) }, {}, 0, WHITE);
    }
}

bool ManHinhMenuUi::veNutAnh(Font font, const Texture2D& texture, Rectangle dich,
    const char* nhan, bool dangChon, bool huyHieuThongTin) const
{
    const bool hover = CheckCollisionPointRec(GetMousePosition(), dich);
    DrawTexturePro(texture, khungNguonNut(texture, taiNguyen_),
        dich, {}, 0, WHITE);
    const Rectangle vienKhung{ dich.x + 1.0f, dich.y + 1.0f,
        dich.width - 2.0f, dich.height - 2.0f };
    DrawRectangleRoundedLinesEx(vienKhung, 0.055f, 5, 2.0f,
        Color{ 17, 17, 18, 225 });
    if (huyHieuThongTin)
    {
        const Vector2 tam{ dich.x + dich.width * 0.185f, dich.y + dich.height * 0.50f };
        const float banKinh = dich.height * 0.285f;
        DrawCircleV(tam, banKinh + 3.0f, Color{ 12, 13, 15, 255 });
        DrawCircleV(tam, banKinh, Color{ 231, 237, 226, 255 });
        DrawCircleLines(static_cast<int>(tam.x), static_cast<int>(tam.y), banKinh,
            Color{ 18, 18, 19, 255 });
        const float coI = std::clamp(dich.height * 0.48f, 22.0f, 38.0f);
        Ui::veChu(font, "i", tam.x - Ui::rongChu(font, "i", coI) * 0.5f,
            tam.y - coI * 0.54f, coI, Color{ 18, 18, 19, 255 });
    }
    const Rectangle vungChu{ dich.x + dich.width * 0.34f, dich.y + dich.height * 0.08f,
        dich.width * 0.61f, dich.height * 0.84f };
    if (hover || dangChon)
    {
        const Rectangle vien{ dich.x + 3.0f, dich.y + 3.0f, dich.width - 6.0f, dich.height - 6.0f };
        DrawRectangleRounded(vien, 0.1f, 6, Color{ 255, 238, 135,
            static_cast<unsigned char>(dangChon ? 34 : 20) });
        DrawRectangleRoundedLinesEx(vien, 0.1f, 6, dangChon ? 4.0f : 3.0f,
            dangChon ? Color{ 255, 238, 135, 255 } : Color{ 255, 248, 198, 235 });
    }
    float co = std::clamp(dich.height * 0.34f, 17.0f, 31.0f);
    const float rongChoPhep = std::max(1.0f, vungChu.width - 12.0f);
    const float rongBanDau = Ui::rongChu(font, nhan, co);
    if (rongBanDau > rongChoPhep) co = std::max(13.0f, co * rongChoPhep / rongBanDau);
    Ui::veChu(font, nhan, vungChu.x + (vungChu.width - Ui::rongChu(font, nhan, co)) * 0.5f,
        vungChu.y + (vungChu.height - co) * 0.47f, co, Color{ 18, 18, 19, 255 });
    return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

std::optional<int> ManHinhMenuUi::veMenuChinh(Font fontTieuDe, Font font, const BanDich& d,
    int mucChon, bool coVanLuu) const
{
    veCanhMenu();
    const int w = GetScreenWidth(), h = GetScreenHeight();
    const BoCucMenuChinh boCuc = boCucMenuChinh(w, h);
    const Rectangle dau = khungNutMenuChinh(w, h, 0);
    const char* title = d.lay(KhoaChu::TieuDe);
    float coTieuDe = std::clamp(h * 0.064f, 30.0f, 56.0f);
    const float rongTieuDe = Ui::rongChu(fontTieuDe, title, coTieuDe);
    if (rongTieuDe > dau.width - 8.0f) coTieuDe *= (dau.width - 8.0f) / rongTieuDe;
    coTieuDe = std::max(coTieuDe, 21.0f);
    Ui::veChu(fontTieuDe, title,
        dau.x + (dau.width - Ui::rongChu(fontTieuDe, title, coTieuDe)) * 0.5f,
        boCuc.yTieuDe, coTieuDe, Color{ 255, 243, 202, 255 });
    const char* trangThaiLuu = d.lay(coVanLuu ? KhoaChu::CoVanLuu : KhoaChu::ChuaCoVanLuu);
    float coTrangThai = std::clamp(h * 0.021f, 14.0f, 18.0f);
    const float rongTrangThai = Ui::rongChu(font, trangThaiLuu, coTrangThai);
    if (rongTrangThai > dau.width) coTrangThai *= dau.width / rongTrangThai;
    Ui::veChu(font, trangThaiLuu,
        dau.x + (dau.width - Ui::rongChu(font, trangThaiLuu, coTrangThai)) * 0.5f,
        boCuc.yTrangThai, coTrangThai,
        coVanLuu ? Color{ 154, 202, 27, 255 } : Color{ 205, 198, 182, 255 });

    const Texture2D* texture[] = { &taiNguyen_.nutMenuPlay(), &taiNguyen_.nutMenuLoad(),
        &taiNguyen_.nutMenuGuide(), &taiNguyen_.nutMenuSetting(), &taiNguyen_.nutMenuSetting(),
        &taiNguyen_.nutMenuExit() };
    const KhoaChu nhan[] = { KhoaChu::VanMoi, KhoaChu::TaiVan, KhoaChu::MoHuongDan,
        KhoaChu::CaiDat, KhoaChu::GioiThieu, KhoaChu::Thoat };
    for (int i = 0; i < static_cast<int>(MucMenuChinh::SoLuong); ++i)
        if (veNutAnh(fontTieuDe, *texture[i], khungNutMenuChinh(w, h, i),
            d.lay(nhan[i]), mucChon == i, i == static_cast<int>(MucMenuChinh::GioiThieu))) return i;
    return std::nullopt;
}

std::optional<int> ManHinhMenuUi::veChonVan(Font fontTieuDe, Font font, const BanDich& d, int mucChon,
    CheDoChoi cheDo, CauHinhCo cauHinh, std::string& tenDo, std::string& tenXanh,
    int& oNhapTen) const
{
    veCanhMenu();
    const Rectangle dau = khungNutMenu(GetScreenWidth(), GetScreenHeight(), 0);
    const char* title = d.lay(KhoaChu::VanMoi);
    const bool hep = GetScreenWidth() < 700;
    const float coTieuDe = hep ? 34.0f : 43.0f;
    Ui::veChu(fontTieuDe, title,
        dau.x + (dau.width - Ui::rongChu(fontTieuDe, title, coTieuDe)) * 0.5f,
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
        if (veNutAnh(fontTieuDe, *texture[i], r, nhan[i], mucChon == i)) return i;
    }
    if (cauHinh == CauHinhCo::ChapXeDo)
        Ui::veChu(font, d.lay(KhoaChu::PheChap), dau.x, khungNutMenu(GetScreenWidth(), GetScreenHeight(), 4).y + 8,
            16, Color{ 255, 207, 100, 255 });
    if (NutQuayLai::ve(taiNguyen_.muiTenQuayLai(), font, d)) return 3;
    return std::nullopt;
}

std::optional<int> ManHinhMenuUi::veChonVanLuu(Font fontTieuDe, Font font, const BanDich& d,
    const std::vector<MucVanLuu>& cacVan, int mucChon) const
{
    veCanhMenu();
    const int w = GetScreenWidth(), h = GetScreenHeight();
    const float rong = std::min(w - 32.0f, 760.0f);
    const float x = (w - rong) * 0.5f;
    const float coTieuDe = std::clamp(h * 0.058f, 28.0f, 48.0f);
    const char* title = d.lay(KhoaChu::ChonVanLuu);
    Ui::veChu(fontTieuDe, title, (w - Ui::rongChu(fontTieuDe, title, coTieuDe)) * 0.5f,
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
