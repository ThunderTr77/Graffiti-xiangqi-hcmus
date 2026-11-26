#include "ManHinhHuongDan.h"

#include "NutQuayLai.h"
#include "UiDungChung.h"

#include <algorithm>
#include <string>

namespace
{
struct BoCucHuongDan
{
    Rectangle tieuDe;
    Rectangle header;
    Rectangle trai;
    Rectangle phai;
};

void veNen(const Texture2D& texture)
{
    const float s = std::max(GetScreenWidth() / static_cast<float>(texture.width),
        GetScreenHeight() / static_cast<float>(texture.height));
    const Rectangle dich{ (GetScreenWidth() - texture.width * s) * 0.5f,
        (GetScreenHeight() - texture.height * s) * 0.5f, texture.width * s, texture.height * s };
    DrawTexturePro(texture, { 0, 0, static_cast<float>(texture.width), static_cast<float>(texture.height) },
        dich, {}, 0, WHITE);
}

void veChuKhongCard(Font font, const char* text, float x, float y, float co, Color mau)
{
    const Color bong{ 8, 8, 10, 210 };
    Ui::veChu(font, text, x + 2.0f, y + 2.0f, co, bong);
    Ui::veChu(font, text, x, y, co, mau);
}

BoCucHuongDan taoBoCucHuongDan(int w, int h)
{
    const float le = std::clamp(std::min(w, h) * 0.035f, 14.0f, 28.0f);
    const float caoTieuDe = std::clamp(h * 0.09f, 44.0f, 68.0f);
    const float caoHeader = std::clamp(h * 0.105f, 48.0f, 72.0f);
    const float rongTieuDe = std::min(w - le * 2.0f, 520.0f);
    const float rongHeader = std::min(w - le * 2.0f, 520.0f);
    const Rectangle tieuDe{ (w - rongTieuDe) * 0.5f, le, rongTieuDe, caoTieuDe };
    const Rectangle header{ (w - rongHeader) * 0.5f, tieuDe.y + tieuDe.height + 6.0f,
        rongHeader, caoHeader };

    const Rectangle nutQuayLai = NutQuayLai::boCuc(w, h);
    const float noiDungTren = header.y + header.height + 10.0f;
    const float noiDungDuoi = nutQuayLai.y - 10.0f;
    const float caoNoiDung = std::max(120.0f, noiDungDuoi - noiDungTren);

    if (w >= 760)
    {
        const float khoang = std::clamp(w * 0.03f, 18.0f, 36.0f);
        const float leTrai = std::max(le, w * 0.19f);
        const float rong = (w - leTrai - le - khoang) * 0.5f;
        return { tieuDe, header,
            { leTrai, noiDungTren, rong, caoNoiDung },
            { leTrai + rong + khoang, noiDungTren, rong, caoNoiDung } };
    }

    const float khoang = 10.0f;
    const float cao = (caoNoiDung - khoang) * 0.5f;
    return { tieuDe, header,
        { le, noiDungTren, w - le * 2.0f, cao },
        { le, noiDungTren + cao + khoang, w - le * 2.0f, cao } };
}

void veDoan(Font font, const char* text, Rectangle khung, float co, Color mau)
{
    std::string dong, tu, nguon(text);
    float y = khung.y;
    auto xuatDong = [&]()
    {
        if (!dong.empty()) { veChuKhongCard(font, dong.c_str(), khung.x, y, co, mau); y += co * 1.38f; dong.clear(); }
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
    veDoan(font, text, { r.x + 8, r.y + 8, r.width - 16, r.height - 16 },
        std::clamp(r.height * 0.27f, 12.0f, 20.0f), mau);
}

bool veNutChu(Font font, Rectangle r, const char* text, Color mau)
{
    const bool hover = CheckCollisionPointRec(GetMousePosition(), r);
    const float co = std::clamp(r.height * 0.42f, 16.0f, 22.0f);
    const float x = r.x + (r.width - Ui::rongChu(font, text, co)) * 0.5f;
    veChuKhongCard(font, text, x, r.y + (r.height - co) * 0.42f, co, hover ? WHITE : mau);
    DrawLineEx({ r.x + 12.0f, r.y + r.height - 3.0f },
        { r.x + r.width - 12.0f, r.y + r.height - 3.0f }, hover ? 3.0f : 2.0f, mau);
    return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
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
    const int w = GetScreenWidth(), h = GetScreenHeight();
    const BoCucHuongDan boCuc = taoBoCucHuongDan(w, h);
    const char* title = d.lay(KhoaChu::TieuDeHuongDan);
    const float coTitle = std::clamp(boCuc.tieuDe.height * 0.48f, 23.0f, 38.0f);
    veChuKhongCard(font, title,
        boCuc.tieuDe.x + (boCuc.tieuDe.width - Ui::rongChu(font, title, coTitle)) * 0.5f,
        boCuc.tieuDe.y + (boCuc.tieuDe.height - coTitle) * 0.45f, coTitle, RAYWHITE);

    const Rectangle header = boCuc.header;
    const char* tabTitle = d.lay(trang_ == 0 ? KhoaChu::TongQuan : KhoaChu::LuatTungQuan);
    const float coHeader = std::clamp(header.height * 0.38f, 20.0f, 31.0f);
    veChuKhongCard(font, tabTitle, header.x + (header.width - Ui::rongChu(font, tabTitle, coHeader)) * 0.5f,
        header.y + (header.height - coHeader) * 0.45f, coHeader, Color{ 249, 220, 42, 255 });

    const Rectangle trai = boCuc.trai;
    const Rectangle phai = boCuc.phai;
    if (trang_ == 0)
    {
        const float pad = std::clamp(trai.width * 0.05f, 16.0f, 28.0f);
        const float coMuc = std::clamp(std::min(trai.height * 0.105f, trai.width * 0.055f), 16.0f, 28.0f);
        const float coNoiDung = std::clamp(std::min(trai.height * 0.078f, trai.width * 0.038f), 13.0f, 22.0f);
        const float caoNutDoiTrang = std::clamp(trai.height * 0.17f, 38.0f, 52.0f);
        veChuKhongCard(font, d.lay(KhoaChu::MucTieu), trai.x + pad, trai.y + pad, coMuc,
            Color{ 249, 220, 42, 255 });
        veDoan(font, d.lay(KhoaChu::CachChoiNgan),
            { trai.x + pad, trai.y + pad + coMuc + 18.0f, trai.width - pad * 2.0f,
                trai.height - pad * 2.0f - coMuc - caoNutDoiTrang - 28.0f }, coNoiDung, RAYWHITE);
        veChuKhongCard(font, d.lay(KhoaChu::DieuKhien), phai.x + pad, phai.y + pad, coMuc,
            Color{ 56, 241, 225, 255 });
        veDoan(font, d.lay(KhoaChu::DieuKhienNgan),
            { phai.x + pad, phai.y + pad + coMuc + 18.0f, phai.width - pad * 2.0f,
                phai.height - pad * 2.0f - coMuc - 18.0f }, coNoiDung, RAYWHITE);
    }
    else
    {
        const KhoaChu luat[] = { KhoaChu::XeMoTa, KhoaChu::VoiMoTa, KhoaChu::MaMoTa, KhoaChu::PhaoMoTa,
            KhoaChu::TuongMoTa, KhoaChu::SiMoTa, KhoaChu::TotMoTa };
        const float caoDong = std::min(82.0f, (trai.height - 52.0f) / 4.0f);
        for (int i = 0; i < 4; ++i)
            veDongLuat(font, d.lay(luat[i]), { trai.x + 16, trai.y + 14 + i * (caoDong + 6), trai.width - 32, caoDong },
                i % 2 == 0 ? Color{ 255, 210, 82, 255 } : Color{ 93, 245, 230, 255 });
        const float caoPhai = std::min(96.0f, (phai.height - 40.0f) / 3.0f);
        for (int i = 0; i < 3; ++i)
            veDongLuat(font, d.lay(luat[i + 4]), { phai.x + 16, phai.y + 14 + i * (caoPhai + 6), phai.width - 32, caoPhai },
                i % 2 == 0 ? Color{ 255, 210, 82, 255 } : Color{ 93, 245, 230, 255 });
    }

    const float caoNut = std::clamp(trai.height * 0.17f, 38.0f, 52.0f);
    const Rectangle doiTrang = { trai.x + 18.0f, trai.y + trai.height - caoNut - 14.0f,
        std::min(trai.width - 36.0f, std::max(210.0f, trai.width * 0.56f)), caoNut };
    if (veNutChu(font, doiTrang, d.lay(trang_ == 0 ? KhoaChu::LuatTungQuan : KhoaChu::TongQuan),
        Color{ 255, 190, 47, 255 })) trang_ = 1 - trang_;
    if (NutQuayLai::ve(taiNguyen_.muiTenQuayLai(), font, d)) kq.quayLai = true;
    return kq;
}
