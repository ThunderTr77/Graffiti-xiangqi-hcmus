#include "ManHinhHuongDan.h"

#include "NutQuayLai.h"
#include "UiDungChung.h"

#include <algorithm>
#include <string>

namespace
{
struct PhongTo
{
    float tyLe;
    float leX;
    float leY;

    Rectangle doi(Rectangle r) const
    {
        return { leX + r.x * tyLe, leY + r.y * tyLe, r.width * tyLe, r.height * tyLe };
    }
};

PhongTo boCucThamChieu()
{
    const float s = std::max(GetScreenWidth() / 2752.0f, GetScreenHeight() / 1536.0f);
    return { s, (GetScreenWidth() - 2752.0f * s) * 0.5f, (GetScreenHeight() - 1536.0f * s) * 0.5f };
}

void veNen(const Texture2D& texture)
{
    const PhongTo t = boCucThamChieu();
    DrawTexturePro(texture, { 0, 0, 2752, 1536 }, t.doi({ 0, 0, 2752, 1536 }), {}, 0, WHITE);
}

void veDoan(Font font, const char* text, Rectangle khung, float co, Color mau)
{
    std::string dong, tu, nguon(text);
    float y = khung.y;
    auto xuatDong = [&]()
    {
        if (!dong.empty()) { Ui::veChu(font, dong.c_str(), khung.x, y, co, mau); y += co * 1.38f; dong.clear(); }
    };
    for (std::size_t i = 0; i <= nguon.size(); ++i)
    {
        const char c = i < nguon.size() ? nguon[i] : ' ';
        if (c == ' ' || c == '\n')
        {
            if (!tu.empty())
            {
                const std::string thu = dong.empty() ? tu : dong + " " + tu;
                if (Ui::rongChu(font, thu.c_str(), co) > khung.width) xuatDong();
                dong = dong.empty() ? tu : dong + " " + tu;
                tu.clear();
            }
            if (c == '\n') xuatDong();
        }
        else tu += c;
        if (y + co > khung.y + khung.height) break;
    }
    xuatDong();
}

void veDongLuat(Font font, const char* text, Rectangle r, Color mau)
{
    DrawRectangleRounded(r, 0.08f, 6, Color{ 244, 241, 232, 246 });
    DrawRectangleRec({ r.x, r.y, 7, r.height }, mau);
    veDoan(font, text, { r.x + 18, r.y + 10, r.width - 30, r.height - 18 },
        std::clamp(r.height * 0.27f, 16.0f, 20.0f), Color{ 35, 34, 37, 255 });
}
}

ManHinhHuongDan::ManHinhHuongDan(const TaiNguyenGame& taiNguyen) : taiNguyen_(taiNguyen) {}

void ManHinhHuongDan::mo() { trang_ = 0; }
void ManHinhHuongDan::datTrang(int trang) { trang_ = std::clamp(trang, 0, 1); }

TuongTacHuongDan ManHinhHuongDan::capNhatVaVe(Font font, const BanDich& d)
{
    TuongTacHuongDan kq;
    if (IsKeyPressed(KEY_ESCAPE)) kq.quayLai = true;
    if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D) || IsKeyPressed(KEY_PAGE_DOWN)) trang_ = 1;
    if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A) || IsKeyPressed(KEY_PAGE_UP)) trang_ = 0;

    veNen(taiNguyen_.anhHuongDanSach());
    const PhongTo t = boCucThamChieu();
    const Rectangle tieuDeNgoai = t.doi({ 1900, 65, 760, 260 });
    const char* title = d.lay(KhoaChu::TieuDeHuongDan);
    const float coTitle = std::clamp(78.0f * t.tyLe, 38.0f, 58.0f);
    Ui::veChu(font, title, tieuDeNgoai.x + (tieuDeNgoai.width - Ui::rongChu(font, title, coTitle)) * 0.5f,
        tieuDeNgoai.y + tieuDeNgoai.height * 0.33f, coTitle, RAYWHITE);

    const Rectangle header = t.doi({ 895, 470, 1000, 175 });
    const char* tabTitle = d.lay(trang_ == 0 ? KhoaChu::TongQuan : KhoaChu::LuatTungQuan);
    const float coHeader = std::clamp(55.0f * t.tyLe, 27.0f, 40.0f);
    Ui::veChu(font, tabTitle, header.x + (header.width - Ui::rongChu(font, tabTitle, coHeader)) * 0.5f,
        header.y + header.height * 0.34f, coHeader, Color{ 249, 220, 42, 255 });

    const Rectangle trai = t.doi({ 565, 720, 900, 620 });
    const Rectangle phai = t.doi({ 1580, 700, 980, 650 });
    DrawRectangleRounded(trai, 0.05f, 8, Color{ 25, 25, 29, 242 });
    DrawRectangleRounded(phai, 0.05f, 8, Color{ 244, 241, 231, 245 });

    if (trang_ == 0)
    {
        const float coMuc = std::clamp(42.0f * t.tyLe, 23.0f, 31.0f);
        Ui::veChu(font, d.lay(KhoaChu::MucTieu), trai.x + 28, trai.y + 25, coMuc, Color{ 249, 220, 42, 255 });
        veDoan(font, d.lay(KhoaChu::CachChoiNgan), { trai.x + 28, trai.y + 82, trai.width - 55, trai.height - 110 },
            std::clamp(34.0f * t.tyLe, 19.0f, 25.0f), RAYWHITE);
        Ui::veChu(font, d.lay(KhoaChu::DieuKhien), phai.x + 28, phai.y + 25, coMuc, Color{ 10, 112, 112, 255 });
        veDoan(font, d.lay(KhoaChu::DieuKhienNgan), { phai.x + 28, phai.y + 82, phai.width - 55, phai.height - 170 },
            std::clamp(31.0f * t.tyLe, 18.0f, 23.0f), Color{ 37, 36, 39, 255 });
    }
    else
    {
        const KhoaChu luat[] = { KhoaChu::XeMoTa, KhoaChu::VoiMoTa, KhoaChu::MaMoTa, KhoaChu::PhaoMoTa,
            KhoaChu::TuongMoTa, KhoaChu::SiMoTa, KhoaChu::TotMoTa };
        const float caoDong = std::min(82.0f, (trai.height - 42.0f) / 4.0f);
        for (int i = 0; i < 4; ++i)
            veDongLuat(font, d.lay(luat[i]), { trai.x + 20, trai.y + 20 + i * (caoDong + 8), trai.width - 40, caoDong },
                i % 2 == 0 ? Color{ 238, 49, 49, 255 } : Color{ 18, 202, 193, 255 });
        const float caoPhai = std::min(96.0f, (phai.height - 42.0f) / 3.0f);
        for (int i = 0; i < 3; ++i)
            veDongLuat(font, d.lay(luat[i + 4]), { phai.x + 20, phai.y + 20 + i * (caoPhai + 10), phai.width - 40, caoPhai },
                i % 2 == 0 ? Color{ 238, 49, 49, 255 } : Color{ 18, 202, 193, 255 });
    }

    const Rectangle doiTrang = { trai.x + 30, trai.y + trai.height - 62, trai.width * 0.48f, 44 };
    if (Ui::veNut(font, doiTrang, d.lay(trang_ == 0 ? KhoaChu::LuatTungQuan : KhoaChu::TongQuan),
        false, Color{ 232, 156, 35, 255 })) trang_ = 1 - trang_;
    if (NutQuayLai::ve(taiNguyen_.muiTenQuayLai(), font, d)) kq.quayLai = true;
    return kq;
}
