#include "ManHinhDangTai.h"

#include "GiaoDienGraffiti.h"
#include "UiDungChung.h"
#include "DuongDanTaiNguyen.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>

namespace
{
const Texture2D* NenHero = nullptr;
const Texture2D* NenHeroDoc = nullptr;
const Texture2D* LogoXiangqi = nullptr;

float gioiHan(float giaTri, float thap, float cao)
{
    return std::clamp(giaTri, thap, std::max(thap, cao));
}

// Each band follows the same slant, from the printed track to the wet paint.
void veThanhSon(Rectangle khung, float tienDo, bool hep)
{
    const float cao = hep ? 23.0f : 32.0f;
    const float y = khung.y + (khung.height - cao) * 0.5f;
    const float nghieng = cao * 0.42f;
    const float dai = khung.width - nghieng;
    if (dai <= 0.0f) return;

    const auto diem = [&](float u, float v) -> Vector2 {
        return { khung.x + dai * u + nghieng * (1.0f - v), y + cao * v };
    };
    const auto daiSon = [&](float dau, float cuoi, float tren, float duoi, Color mau) {
        if (cuoi <= dau) return;
        const Vector2 a = diem(dau, tren), b = diem(cuoi, tren);
        const Vector2 c = diem(cuoi, duoi), d = diem(dau, duoi);
        DrawTriangle(a, d, c, mau);
        DrawTriangle(a, c, b, mau);
    };

    // Offset teal ink beneath the cream keyline, like a misregistered print.
    daiSon(0.008f, 1.008f, 0.15f, 1.15f, GiaoDien::Teal);
    daiSon(0, 1, 0, 1, GiaoDien::Kem);
    const float le = 2.0f / dai;
    daiSon(le, 1 - le, 0.07f, 0.93f, GiaoDien::Than);
    const int soVach = hep ? 8 : 16;
    for (int i = 1; i < soVach; ++i)
    {
        const float u = static_cast<float>(i) / soVach;
        daiSon(u, u + 1.2f / dai, 0.19f, 0.81f, Color{ 85, 83, 77, 255 });
    }

    const float p = gioiHan(tienDo, 0.0f, 1.0f);
    const float ngon = le + (1 - 2 * le) * p;
    if (p <= 0) return;
    // Unequal bristles meet at both endpoints, so 0% and 100% stay exact.
    constexpr std::array<float, 7> vetCo{ 0.32f, 0.06f, 0.48f, 0, 0.24f, 0.10f, 0.42f };
    const float tua = std::min({ cao / dai, ngon - le, 1 - le - ngon });
    const float pha = static_cast<float>(std::fmod(GetTime() * 0.85, 1.0));
    const float anh = le + (ngon - le) * (1.45f * pha - 0.25f);
    for (size_t i = 0; i < vetCo.size(); ++i)
    {
        const float tren = 0.13f + 0.74f * static_cast<float>(i) / vetCo.size();
        const float duoi = tren + 0.74f / vetCo.size();
        const float cuoi = ngon - tua * vetCo[i];
        const Color son = i == 0 ? Color{ 235, 255, 128, 255 } :
            (i == vetCo.size() - 1 ? Color{ 161, 192, 28, 255 } : GiaoDien::Chanh);
        daiSon(le, cuoi, tren, duoi, son);
        if (p < 1)
        {
            daiSon(std::max(le, anh), std::min(cuoi, anh + cao * 0.46f / dai),
                tren, duoi, Color{ 255, 255, 207, 90 });
            daiSon(std::max(le, cuoi - 2.0f / dai), cuoi, tren, duoi, GiaoDien::Kem);
        }
    }
}
}

void ManHinhDangTai::datLogo(const Texture2D* logo) { LogoXiangqi = logo; }
void ManHinhDangTai::datNenHero(const Texture2D* nenHero) { NenHero = nenHero; }
void ManHinhDangTai::datNenHeroDoc(const Texture2D* nenHeroDoc) { NenHeroDoc = nenHeroDoc; }

void ManHinhDangTai::ve(Font fontTieuDe, Font fontNoiDung, const BanDich& d,
    const Texture2D* nen, float tienDo)
{
    const int rong = GetScreenWidth();
    const int cao = GetScreenHeight();
    const bool hep = rong < 700;
    const float tienDoHopLe = gioiHan(tienDo, 0.0f, 1.0f);

    const bool coHeroDoc = hep && NenHeroDoc && NenHeroDoc->id != 0;
    const Texture2D* hero = coHeroDoc ? NenHeroDoc :
        (NenHero && NenHero->id != 0 ? NenHero : nen);
    if (hero && hero->id != 0 && hero->width > 0 && hero->height > 0)
    {
        Ui::veNenPhuKin(*hero, BLANK);
        DrawRectangleGradientV(0, 0, rong, cao,
            Color{ 5, 6, 8, 0 }, Color{ 5, 6, 8, 150 });
    }
    else
        ClearBackground(GiaoDien::Than);

    const char* tieuDe = d.lay(KhoaChu::TieuDe);
    float coTieuDe = Ui::coChuVuaKhung(fontTieuDe, tieuDe,
        gioiHan(std::min(rong * (hep ? 0.145f : 0.064f), cao * 0.075f),
            hep ? 29.0f : 38.0f, hep ? 48.0f : 66.0f),
        rong - (hep ? 36.0f : 170.0f), hep ? 22.0f : 25.0f);
    const float rongChu = Ui::rongChu(fontTieuDe, tieuDe, coTieuDe);
    const float rongSticker = std::min(rong - (hep ? 30.0f : 100.0f),
        std::max(rongChu + (hep ? 34.0f : 58.0f), hep ? 150.0f : 300.0f));
    const float caoSticker = coTieuDe + (hep ? 24.0f : 34.0f);

    float rongLogo = 0.0f;
    float caoLogo = 0.0f;
    const bool coLogo = LogoXiangqi && LogoXiangqi->id != 0 &&
        LogoXiangqi->width > 0 && LogoXiangqi->height > 0;
    if (coLogo)
    {
        const float rongToiDa = std::min(rong * (hep ? 0.42f : 0.28f), hep ? 190.0f : 270.0f);
        const float caoToiDa = std::min(cao * (hep ? 0.105f : 0.13f), hep ? 92.0f : 112.0f);
        const float tyLeVe = std::min(rongToiDa / LogoXiangqi->width,
            caoToiDa / LogoXiangqi->height);
        rongLogo = LogoXiangqi->width * tyLeVe;
        caoLogo = LogoXiangqi->height * tyLeVe;
    }

    const float rongThanh = std::min(rong - (hep ? 16.0f : 150.0f),
        rong * (hep ? 0.72f : 0.46f));
    const float caoThanh = hep ? 14.0f : 16.0f;
    char dongTrangThai[96]{};
    std::snprintf(dongTrangThai, sizeof(dongTrangThai), "%s %d%%", d.lay(KhoaChu::DangTai),
        static_cast<int>(tienDoHopLe * 100.0f + 0.5f));
    const float coTrangThai = Ui::coChuVuaKhung(fontNoiDung, dongTrangThai,
        gioiHan(cao * 0.038f, 20.0f, 31.0f), rong - 32.0f, 16.0f);

    const float khoangLogo = coLogo ? gioiHan(cao * 0.025f, 12.0f, 24.0f) : 0.0f;
    const float khoangThanh = gioiHan(cao * (hep ? 0.045f : 0.050f),
        hep ? 32.0f : 40.0f, hep ? 42.0f : 50.0f);
    const float khoangTrangThai = hep ? 25.0f : 32.0f;
    const float tongCao = caoLogo + khoangLogo + caoSticker + khoangThanh +
        caoThanh + khoangTrangThai + coTrangThai;
    float yKhoi = std::max(22.0f, (cao - tongCao) * 0.5f);

    if (coLogo)
    {
        DrawTexturePro(*LogoXiangqi,
            { 0, 0, static_cast<float>(LogoXiangqi->width), static_cast<float>(LogoXiangqi->height) },
            { (rong - rongLogo) * 0.5f, yKhoi, rongLogo, caoLogo }, {}, 0.0f, WHITE);
        yKhoi += caoLogo + khoangLogo;
    }
    const Rectangle sticker{ (rong - rongSticker) * 0.5f, yKhoi, rongSticker, caoSticker };

    const Rectangle vetChanh{ sticker.x + 8.0f, sticker.y + caoSticker * 0.19f,
        sticker.width - 16.0f, caoSticker * 0.69f };
    GiaoDien::veVetSon(vetChanh, GiaoDien::Chanh, -4.0f, 0.82f);

    GiaoDien::veToGiay(sticker, GiaoDien::Kem, true, -1.1f);
    GiaoDien::veChuStencil(fontTieuDe, tieuDe,
        { sticker.x + (sticker.width - rongChu) * 0.5f,
            sticker.y + (sticker.height - coTieuDe) * 0.43f },
        coTieuDe, GiaoDien::Muc, GiaoDien::Kem, hep ? 2.2f : 3.5f);

    const Rectangle khungThanh{ (rong - rongThanh) * 0.5f,
        sticker.y + sticker.height + khoangThanh,
        rongThanh, caoThanh };
    veThanhSon(khungThanh, tienDoHopLe, hep);

    const float rongTrangThai = Ui::rongChu(fontNoiDung, dongTrangThai, coTrangThai);
    GiaoDien::veChuStencil(fontNoiDung, dongTrangThai,
        { (rong - rongTrangThai) * 0.5f, khungThanh.y + khungThanh.height + khoangTrangThai },
        coTrangThai, GiaoDien::Kem, GiaoDien::Muc, hep ? 1.4f : 2.0f);
}
