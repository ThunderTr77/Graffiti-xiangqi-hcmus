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

void veThanhSon(Rectangle khung, float tienDo, bool hep)
{
    const float p=gioiHan(tienDo,0.0f,1.0f);
    const float height=hep ? 32.0f : 44.0f;
    const float top=khung.y+(khung.height-height)*0.5f;
    // Hand-cut paint strip matching the supplied sketch: slanted ends,
    // a high left shoulder and a gently dipping, uneven top edge.
    constexpr std::array<Vector2,14> outline{{
        {0.00f,0.90f},{0.045f,0.28f},{0.085f,0.04f},
        {0.20f,0.12f},{0.46f,0.12f},{0.57f,0.29f},
        {0.75f,0.43f},{0.91f,0.43f},{1.00f,0.36f},
        {0.965f,0.68f},{0.94f,0.93f},{0.43f,0.93f},
        {0.39f,0.98f},{0.21f,0.98f}
    }};
    std::array<Vector2,14> points{};
    for(std::size_t i=0;i<outline.size();++i)
        points[i]={khung.x+outline[i].x*khung.width,top+outline[i].y*height};
    auto paint=[&](Color color,Vector2 offset) {
        const Vector2 center{khung.x+khung.width*0.5f+offset.x,top+height*0.63f+offset.y};
        for(std::size_t i=0;i<points.size();++i) {
            Vector2 left{points[i].x+offset.x,points[i].y+offset.y};
            Vector2 right{points[(i+1)%points.size()].x+offset.x,
                points[(i+1)%points.size()].y+offset.y};
            if((left.x-center.x)*(right.y-center.y)-(left.y-center.y)*(right.x-center.x)>0)
                std::swap(left,right);
            DrawTriangle(center,left,right,color);
        }
    };
    paint(Color{0,0,0,105},{3,5});
    paint(Color{26,27,29,245},{});
    if(p>0) {
        BeginScissorMode(static_cast<int>(khung.x-1),static_cast<int>(top-2),
            std::max(1,static_cast<int>(khung.width*p)+1),static_cast<int>(height+4));
        paint(Color{210,245,35,255},{});
        // Moving highlights stay inside the filled polygon.
        const float pulse=0.5f+0.5f*std::sin(static_cast<float>(GetTime())*4);
        paint(Color{255,247,173,static_cast<unsigned char>(pulse*25)},{});
        EndScissorMode();
    }
    for(std::size_t i=0;i<points.size();++i)
        DrawLineEx(points[i],points[(i+1)%points.size()],hep ? 1.7f : 2.2f,
            Color{245,236,207,255});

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
