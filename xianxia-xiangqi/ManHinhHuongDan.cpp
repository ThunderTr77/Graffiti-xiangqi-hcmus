#include "ManHinhHuongDan.h"

#include "UiDungChung.h"

#include <algorithm>
#include <cstdio>
#include <string>
#include <vector>

namespace
{
void veTextureFit(const Texture2D& texture, Rectangle dich, Color mau = WHITE)
{
    DrawTexturePro(texture, { 0, 0, static_cast<float>(texture.width), static_cast<float>(texture.height) },
        dich, { 0, 0 }, 0, mau);
}

void veDoan(Font font, const char* text, Rectangle khung, float co, Color mau)
{
    std::string dong;
    std::string tu;
    std::string nguon(text);
    float y = khung.y;
    auto veDong = [&]()
    {
        if (!dong.empty())
        {
            Ui::veChu(font, dong.c_str(), khung.x, y, co, mau);
            y += co * 1.35f;
            dong.clear();
        }
    };
    for (std::size_t i = 0; i <= nguon.size(); ++i)
    {
        const char c = i < nguon.size() ? nguon[i] : ' ';
        if (c == ' ' || c == '\n')
        {
            if (!tu.empty())
            {
                const std::string thu = dong.empty() ? tu : dong + " " + tu;
                if (Ui::rongChu(font, thu.c_str(), co) > khung.width) veDong();
                dong = dong.empty() ? tu : dong + " " + tu;
                tu.clear();
            }
            if (c == '\n') veDong();
        }
        else tu += c;
        if (y + co > khung.y + khung.height) break;
    }
    veDong();
}

void veKhoi(Font font, const BanDich& d, KhoaChu tieuDe, KhoaChu noiDung,
    Rectangle r, Color mau)
{
    DrawRectangleRounded(r, 0.08f, 8, Color{ 245, 242, 232, 215 });
    DrawRectangleRec({ r.x, r.y, 8, r.height }, mau);
    Ui::veChu(font, d.lay(tieuDe), r.x + 24, r.y + 17, 27, Color{ 25, 25, 28, 255 });
    veDoan(font, d.lay(noiDung), { r.x + 24, r.y + 57, r.width - 45, r.height - 70 }, 20, Color{ 50, 49, 51, 255 });
}

void veQuan(Font font, const Texture2D& texture, const char* text, Rectangle r, Color mau)
{
    DrawRectangleRounded(r, 0.08f, 8, Color{ 244, 241, 232, 215 });
    const Rectangle token{ r.x + 17, r.y + 14, 63, 63 };
    veTextureFit(texture, token, WHITE);
    DrawCircleLines(static_cast<int>(token.x + 31), static_cast<int>(token.y + 31), 30, mau);
    veDoan(font, text, { r.x + 96, r.y + 13, r.width - 112, r.height - 20 }, 18, Color{ 40, 39, 42, 255 });
}
}

ManHinhHuongDan::ManHinhHuongDan(const TaiNguyenGame& taiNguyen) : taiNguyen_(taiNguyen) {}

void ManHinhHuongDan::mo() { trang_ = 0; }
void ManHinhHuongDan::datTrang(int trang) { trang_ = std::clamp(trang, 0, 3); }

TuongTacHuongDan ManHinhHuongDan::capNhatVaVe(Font font, const BanDich& d)
{
    TuongTacHuongDan kq;
    if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D) || IsKeyPressed(KEY_PAGE_DOWN)) trang_ = (trang_ + 1) % 4;
    if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A) || IsKeyPressed(KEY_PAGE_UP)) trang_ = (trang_ + 3) % 4;
    if (IsKeyPressed(KEY_ESCAPE)) kq.quayLai = true;

    Ui::veNenTexture(taiNguyen_.nenGiaoDien(), Color{ 5, 5, 8, 78 });
    const char* title = d.lay(KhoaChu::TieuDeHuongDan);
    Ui::veChu(font, title, GetScreenWidth() - Ui::rongChu(font, title, 54) - 52, 38, 54, Color{ 255, 245, 221, 255 });

    const Rectangle panel{ GetScreenWidth() * 0.5f - 500.0f, 110, 1000, 610 };
    veTextureFit(taiNguyen_.bangGiay(), panel);
    DrawRectangleRounded({ panel.x + 72, panel.y + 42, panel.width - 144, 61 }, 0.12f, 8, Color{ 15, 15, 18, 238 });
    Ui::veChu(font, d.lay(KhoaChu::TieuDeHuongDan), panel.x + 104, panel.y + 57, 29, Color{ 249, 209, 63, 255 });

    for (int i = 0; i < 4; ++i)
    {
        char so[8]{};
        std::snprintf(so, sizeof(so), "%d", i + 1);
        const Rectangle tab{ panel.x + 690 + i * 43.0f, panel.y + 55, 32, 32 };
        const bool hover = CheckCollisionPointRec(GetMousePosition(), tab);
        DrawCircle(static_cast<int>(tab.x + 16), static_cast<int>(tab.y + 16), 15,
            i == trang_ ? Color{ 238, 49, 49, 255 } : Color{ 65, 64, 68, 255 });
        Ui::veChu(font, so, tab.x + 11, tab.y + 5, 18, RAYWHITE);
        if (hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) trang_ = i;
    }

    const float x = panel.x + 90;
    const float y = panel.y + 130;
    if (trang_ == 0)
    {
        veKhoi(font, d, KhoaChu::MucTieu, KhoaChu::MucTieuNoiDung, { x, y, 820, 145 }, Color{ 238, 49, 49, 255 });
        veKhoi(font, d, KhoaChu::LuotVaBatQuan, KhoaChu::LuotVaBatQuanNoiDung, { x, y + 169, 820, 165 }, Color{ 18, 202, 193, 255 });
    }
    else if (trang_ == 1)
    {
        Ui::veChu(font, d.lay(KhoaChu::BayQuanCo), x, y, 28, Color{ 25, 25, 28, 255 });
        const KhoaChu noiDung[] = { KhoaChu::XeMoTa, KhoaChu::VoiMoTa, KhoaChu::MaMoTa, KhoaChu::PhaoMoTa };
        for (int i = 0; i < 4; ++i)
            veQuan(font, i % 2 == 0 ? taiNguyen_.quanDo() : taiNguyen_.quanXanh(), d.lay(noiDung[i]),
                { x, y + 43 + i * 92.0f, 820, 82 }, i % 2 == 0 ? Color{ 238, 49, 49, 255 } : Color{ 18, 202, 193, 255 });
    }
    else if (trang_ == 2)
    {
        const KhoaChu noiDung[] = { KhoaChu::TuongMoTa, KhoaChu::SiMoTa, KhoaChu::TotMoTa };
        for (int i = 0; i < 3; ++i)
            veQuan(font, i % 2 == 0 ? taiNguyen_.quanDo() : taiNguyen_.quanXanh(), d.lay(noiDung[i]),
                { x, y + i * 91.0f, 820, 81 }, i % 2 == 0 ? Color{ 238, 49, 49, 255 } : Color{ 18, 202, 193, 255 });
        veKhoi(font, d, KhoaChu::ChieuVaKetThuc, KhoaChu::ChieuVaKetThucNoiDung,
            { x, y + 290, 820, 122 }, Color{ 232, 156, 35, 255 });
    }
    else
    {
        veKhoi(font, d, KhoaChu::DieuKhien, KhoaChu::DieuKhienNoiDung, { x, y, 820, 145 }, Color{ 18, 202, 193, 255 });
        veKhoi(font, d, KhoaChu::LuuTaiLichSu, KhoaChu::LuuTaiLichSuNoiDung, { x, y + 169, 820, 165 }, Color{ 238, 49, 49, 255 });
    }

    const Rectangle truoc{ panel.x + 92, panel.y + 540, 170, 46 };
    const Rectangle sau{ panel.x + 282, panel.y + 540, 170, 46 };
    const Rectangle lui{ panel.x + 710, panel.y + 540, 200, 46 };
    if (Ui::veNut(font, truoc, d.lay(KhoaChu::TrangTruoc), false, Color{ 18, 202, 193, 255 })) trang_ = (trang_ + 3) % 4;
    if (Ui::veNut(font, sau, d.lay(KhoaChu::TrangSau), false, Color{ 232, 156, 35, 255 })) trang_ = (trang_ + 1) % 4;
    if (Ui::veNut(font, lui, d.lay(KhoaChu::QuayLai), false, Color{ 238, 49, 49, 255 })) kq.quayLai = true;
    char trang[32]{};
    std::snprintf(trang, sizeof(trang), "%s %d / 4", d.lay(KhoaChu::Trang), trang_ + 1);
    Ui::veChu(font, trang, panel.x + 490, panel.y + 551, 18, Color{ 55, 54, 58, 255 });
    return kq;
}
