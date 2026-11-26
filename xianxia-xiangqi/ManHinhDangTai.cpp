#include "ManHinhDangTai.h"

#include "UiDungChung.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>

namespace
{
void veHinhBinhHanh(Rectangle khung, float doNghieng, Color mau)
{
    const Vector2 a{ khung.x + doNghieng, khung.y };
    const Vector2 b{ khung.x + khung.width, khung.y };
    const Vector2 c{ khung.x + khung.width - doNghieng, khung.y + khung.height };
    const Vector2 d{ khung.x, khung.y + khung.height };
    DrawTriangle(a, d, b, mau);
    DrawTriangle(b, d, c, mau);
}

void veVienHinhBinhHanh(Rectangle khung, float doNghieng, float doDay, Color mau)
{
    const std::array<Vector2, 4> diem{ Vector2{ khung.x + doNghieng, khung.y },
        Vector2{ khung.x + khung.width, khung.y },
        Vector2{ khung.x + khung.width - doNghieng, khung.y + khung.height },
        Vector2{ khung.x, khung.y + khung.height } };
    for (int i = 0; i < 4; ++i) DrawLineEx(diem[i], diem[(i + 1) % 4], doDay, mau);
}

void veBieuTrung(Vector2 tam, float kichThuoc, float xuatHien)
{
    const Color den = Fade(Color{ 10, 12, 15, 255 }, xuatHien);
    const Color vang = Fade(Color{ 200, 243, 29, 255 }, xuatHien);
    DrawCircleV(tam, kichThuoc * 0.48f, Fade(Color{ 242, 239, 222, 255 }, xuatHien));
    DrawCircleLinesV(tam, kichThuoc * 0.48f, den);
    DrawCircleLinesV(tam, kichThuoc * 0.40f, den);
    DrawLineEx({ tam.x - kichThuoc * 0.23f, tam.y }, { tam.x + kichThuoc * 0.23f, tam.y },
        kichThuoc * 0.09f, den);
    DrawLineEx({ tam.x, tam.y - kichThuoc * 0.23f }, { tam.x, tam.y + kichThuoc * 0.23f },
        kichThuoc * 0.09f, den);
    DrawCircleV({ tam.x + kichThuoc * 0.30f, tam.y - kichThuoc * 0.30f }, kichThuoc * 0.08f, vang);
}

void veBanVaQuan(float tienDo)
{
    const float w = static_cast<float>(GetScreenWidth());
    const float h = static_cast<float>(GetScreenHeight());
    const float rong = std::clamp(w * 0.42f, 260.0f, 520.0f);
    const float cao = std::clamp(h * 0.19f, 112.0f, 165.0f);
    const Rectangle ban{ (w - rong) * 0.5f, h * 0.36f, rong, cao };
    const Vector2 a{ ban.x + ban.width * 0.11f, ban.y };
    const Vector2 b{ ban.x + ban.width * 0.89f, ban.y };
    const Vector2 c{ ban.x + ban.width, ban.y + ban.height };
    const Vector2 d{ ban.x, ban.y + ban.height };
    DrawTriangle(a, d, b, Color{ 13, 15, 18, 218 });
    DrawTriangle(b, d, c, Color{ 13, 15, 18, 218 });
    DrawLineEx(a, b, 3.0f, Color{ 236, 232, 215, 180 });
    DrawLineEx(d, c, 3.0f, Color{ 236, 232, 215, 180 });
    for (int i = 0; i < 5; ++i)
    {
        const float t = i / 4.0f;
        DrawLineEx({ a.x + (d.x - a.x) * t, a.y + (d.y - a.y) * t },
            { b.x + (c.x - b.x) * t, b.y + (c.y - b.y) * t }, 1.5f,
            Color{ 129, 139, 137, 135 });
    }
    for (int i = 0; i < 7; ++i)
    {
        const float t = i / 6.0f;
        DrawLineEx({ a.x + (b.x - a.x) * t, a.y }, { d.x + (c.x - d.x) * t, d.y },
            1.5f, Color{ 129, 139, 137, 135 });
    }

    for (int i = 0; i < 10; ++i)
    {
        const float batDau = i / 12.0f;
        const float cucBo = std::clamp((tienDo - batDau) * 6.0f, 0.0f, 1.0f);
        if (cucBo <= 0.0f) continue;
        const float mem = 1.0f - std::pow(1.0f - cucBo, 3.0f);
        const bool doSide = i >= 5;
        const int cot = doSide ? i - 5 : i;
        const float x = ban.x + ban.width * (0.19f + cot * 0.155f);
        const float yDich = ban.y + ban.height * (doSide ? 0.73f : 0.27f);
        const float y = yDich - (1.0f - mem) * h * 0.42f;
        const float banKinh = std::clamp(ban.height * 0.105f, 12.0f, 20.0f);
        const Color mau = doSide ? Color{ 229, 55, 50, 255 } : Color{ 26, 204, 193, 255 };
        DrawCircleV({ x, y }, banKinh + 3.0f, Color{ 7, 8, 10, 220 });
        DrawCircleV({ x, y }, banKinh, Fade(mau, 0.94f));
        DrawCircleLinesV({ x, y }, banKinh * 0.72f, Color{ 247, 240, 215, 230 });
    }
}

void veThanhSon(Rectangle khung, float tienDo)
{
    const float nghieng = khung.height * 0.52f;
    veHinhBinhHanh(khung, nghieng, Color{ 8, 10, 13, 245 });
    const Rectangle longThanh{ khung.x + 7.0f, khung.y + 7.0f,
        khung.width - 14.0f, khung.height - 14.0f };
    const float rongMau = longThanh.width * tienDo;
    if (rongMau > 1.0f)
    {
        const float nghiengMau = std::min(nghieng * 0.70f, rongMau * 0.42f);
        veHinhBinhHanh({ longThanh.x, longThanh.y, rongMau, longThanh.height }, nghiengMau,
            Color{ 200, 243, 29, 255 });
        for (int i = 0; i < 8; ++i)
        {
            const float x = longThanh.x + rongMau - 3.0f - i * 4.0f;
            const float y = longThanh.y + 2.0f + std::fmod(i * 7.0f, std::max(2.0f, longThanh.height - 4.0f));
            DrawCircleV({ x, y }, 1.5f + (i % 3), Color{ 200, 243, 29, 180 });
        }
    }
    veVienHinhBinhHanh(khung, nghieng, 3.0f, Color{ 248, 248, 242, 255 });
}
}

void ManHinhDangTai::ve(Font fontTieuDe, Font fontNoiDung, const BanDich& d,
    const Texture2D* nen, float tienDo)
{
    const int rong = GetScreenWidth();
    const int cao = GetScreenHeight();
    const float tienDoHopLe = std::clamp(tienDo, 0.0f, 1.0f);

    if (nen != nullptr && nen->id != 0 && nen->width > 0 && nen->height > 0)
        Ui::veNenPhuKin(*nen, Color{ 4, 5, 8, 194 }, rong < 700 ? 0.22f : 0.5f, 0.5f);
    else
        DrawRectangleGradientV(0, 0, rong, cao, Color{ 29, 32, 39, 255 }, Color{ 4, 5, 8, 255 });

    const float xuatHien = std::clamp(0.18f + tienDoHopLe * 3.2f, 0.0f, 1.0f);
    const float coBieuTrung = std::clamp(std::min(rong, cao) * 0.115f, 54.0f, 90.0f);
    const Vector2 tamLogo{ rong * 0.5f, cao * 0.145f };
    veBieuTrung(tamLogo, coBieuTrung, xuatHien);

    const char* tieuDe = d.lay(KhoaChu::TieuDe);
    const float coTieuDe = Ui::coChuVuaKhung(fontTieuDe, tieuDe,
        std::clamp(rong * 0.060f, 43.0f, 82.0f), rong * 0.62f, 34.0f);
    const float xTieuDe = (rong - Ui::rongChu(fontTieuDe, tieuDe, coTieuDe)) * 0.5f;
    const float yTieuDe = tamLogo.y + coBieuTrung * 0.55f;
    Ui::veChu(fontTieuDe, tieuDe, xTieuDe + 3.0f, yTieuDe + 4.0f, coTieuDe,
        Fade(BLACK, 0.75f * xuatHien));
    Ui::veChu(fontTieuDe, tieuDe, xTieuDe, yTieuDe, coTieuDe,
        Fade(Color{ 247, 243, 224, 255 }, xuatHien));

    veBanVaQuan(tienDoHopLe);

    const float rongThanh = std::clamp(rong * 0.61f, 280.0f, 780.0f);
    const float caoThanh = std::clamp(cao * 0.058f, 30.0f, 48.0f);
    const Rectangle khungThanh{ (rong - rongThanh) * 0.5f, cao * 0.66f, rongThanh, caoThanh };
    veThanhSon(khungThanh, tienDoHopLe);

    char dongTrangThai[96]{};
    std::snprintf(dongTrangThai, sizeof(dongTrangThai), "%s %d%%", d.lay(KhoaChu::DangTai),
        static_cast<int>(tienDoHopLe * 100.0f + 0.5f));
    const float coTrangThai = std::clamp(cao * 0.038f, 22.0f, 32.0f);
    Ui::veChu(fontNoiDung, dongTrangThai,
        (rong - Ui::rongChu(fontNoiDung, dongTrangThai, coTrangThai)) * 0.5f,
        khungThanh.y + khungThanh.height + 20.0f, coTrangThai, Color{ 246, 246, 239, 255 });
}
