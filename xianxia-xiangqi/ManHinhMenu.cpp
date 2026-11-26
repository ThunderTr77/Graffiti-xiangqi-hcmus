#include "ManHinhMenu.h"

#include "NutQuayLai.h"
#include "UiDungChung.h"

#include <algorithm>

namespace
{
Rectangle khungNutMenu(int w, int h, int i)
{
    const float rong = std::clamp(w * 0.285f, 305.0f, 420.0f);
    const float cao = std::clamp(h * 0.102f, 68.0f, 92.0f);
    const float khoang = std::clamp(h * 0.016f, 9.0f, 14.0f);
    const float x = w - rong - std::clamp(w * 0.025f, 20.0f, 42.0f);
    const float yDau = std::clamp(h * 0.205f, 145.0f, 190.0f);
    return { x, yDau + i * (cao + khoang), rong, cao };
}

Rectangle nguonMenu(int i)
{
    if (i == 1) return { 180, 320, 2400, 900 };
    if (i == 0) return { 34, 18, 1725, 585 };
    if (i == 2) return { 34, 24, 1725, 550 };
    if (i == 3) return { 34, 26, 1725, 548 };
    return { 34, 18, 1725, 520 };
}
}

ManHinhMenuUi::ManHinhMenuUi(const TaiNguyenGame& taiNguyen) : taiNguyen_(taiNguyen) {}

void ManHinhMenuUi::veCanhMenu() const
{
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Color{ 10, 10, 12, 255 });
    const Texture2D& texture = taiNguyen_.canhMenu();
    const float cao = static_cast<float>(GetScreenHeight());
    const float rong = cao * texture.width / static_cast<float>(texture.height);
    DrawTexturePro(texture, { 0, 0, static_cast<float>(texture.width), static_cast<float>(texture.height) },
        { 0, 0, rong, cao }, {}, 0, WHITE);
    DrawRectangleGradientH(static_cast<int>(GetScreenWidth() * 0.63f), 0,
        GetScreenWidth() - static_cast<int>(GetScreenWidth() * 0.63f), GetScreenHeight(),
        Color{ 7, 7, 9, 20 }, Color{ 7, 7, 9, 232 });
}

bool ManHinhMenuUi::veNutAnh(Font font, const Texture2D& texture, Rectangle nguon, Rectangle dich,
    const char* nhan, bool dangChon, Color mauNen) const
{
    const bool hover = CheckCollisionPointRec(GetMousePosition(), dich);
    DrawTexturePro(texture, nguon, dich, {}, 0, WHITE);
    const Rectangle vungChu{ dich.x + dich.width * 0.23f, dich.y + dich.height * 0.06f,
        dich.width * 0.74f, dich.height * 0.88f };
    DrawRectangleRounded(vungChu, 0.13f, 6, Color{ mauNen.r, mauNen.g, mauNen.b, 255 });
    if (hover || dangChon)
        DrawRectangleRoundedLinesEx(dich, 0.1f, 6, dangChon ? 4.0f : 3.0f, Color{ 255, 238, 135, 245 });
    const float co = std::clamp(dich.height * 0.34f, 22.0f, 31.0f);
    const Color mauChu = mauNen.r > 100 ? Color{ 18, 18, 19, 255 } : RAYWHITE;
    Ui::veChu(font, nhan, vungChu.x + (vungChu.width - Ui::rongChu(font, nhan, co)) * 0.5f,
        vungChu.y + (vungChu.height - co) * 0.43f, co, mauChu);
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
    const Color nen[] = { Color{ 194, 232, 16, 255 }, Color{ 226, 226, 220, 255 },
        Color{ 226, 226, 220, 255 }, Color{ 226, 226, 220, 255 }, Color{ 225, 77, 50, 255 } };
    for (int i = 0; i < 5; ++i)
        if (veNutAnh(font, *texture[i], nguonMenu(i), khungNutMenu(GetScreenWidth(), GetScreenHeight(), i),
            d.lay(nhan[i]), mucChon == i, nen[i])) return i;
    return std::nullopt;
}

std::optional<int> ManHinhMenuUi::veChonVan(Font font, const BanDich& d, int mucChon,
    CheDoChoi cheDo, CauHinhCo cauHinh) const
{
    veCanhMenu();
    const Rectangle dau = khungNutMenu(GetScreenWidth(), GetScreenHeight(), 0);
    const char* title = d.lay(KhoaChu::VanMoi);
    Ui::veChu(font, title, dau.x + (dau.width - Ui::rongChu(font, title, 43)) * 0.5f, 62, 43, RAYWHITE);
    const char* mode = cheDo == CheDoChoi::HaiNguoi ? d.lay(KhoaChu::HaiNguoi) : d.lay(KhoaChu::DauMay);
    const char* setup = cauHinh == CauHinhCo::TieuChuan ? d.lay(KhoaChu::CoTieuChuan) : d.lay(KhoaChu::CoChap);
    const char* nhan[] = { mode, setup, d.lay(KhoaChu::BatDau) };
    const Texture2D* texture[] = { &taiNguyen_.nutMenuGuide(), &taiNguyen_.nutMenuSetting(), &taiNguyen_.nutMenuPlay() };
    for (int i = 0; i < 3; ++i)
    {
        Rectangle r = khungNutMenu(GetScreenWidth(), GetScreenHeight(), i + 1);
        if (veNutAnh(font, *texture[i], nguonMenu(i == 2 ? 0 : i + 2), r, nhan[i], mucChon == i,
            i == 2 ? Color{ 194, 232, 16, 255 } : Color{ 226, 226, 220, 255 })) return i;
    }
    if (cauHinh == CauHinhCo::ChapXeDo)
        Ui::veChu(font, d.lay(KhoaChu::PheChap), dau.x, khungNutMenu(GetScreenWidth(), GetScreenHeight(), 4).y + 8,
            16, Color{ 255, 207, 100, 255 });
    if (NutQuayLai::ve(taiNguyen_.muiTenQuayLai(), font, d)) return 3;
    return std::nullopt;
}
