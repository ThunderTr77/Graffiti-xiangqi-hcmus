#include "BanCoRenderer.h"

#include "BoCucVanDau.h"
#include "QuanCo.h"

#include <algorithm>
#include <cmath>
#include <cstdio>

namespace
{
Color mauPhe(Phe phe)
{
    return phe == Phe::Do ? Color{ 238, 49, 49, 255 } : Color{ 18, 202, 193, 255 };
}

const char* kyHieu(LoaiQuan loai, Phe phe)
{
    const bool doSide = phe == Phe::Do;
    switch (loai)
    {
    case LoaiQuan::Xe: return doSide ? u8"\u4fe5" : u8"\u8eca";
    case LoaiQuan::Voi: return doSide ? u8"\u76f8" : u8"\u8c61";
    case LoaiQuan::Ma: return doSide ? u8"\u508c" : u8"\u99ac";
    case LoaiQuan::Phao: return doSide ? u8"\u70ae" : u8"\u7832";
    case LoaiQuan::Tuong: return doSide ? u8"\u5e25" : u8"\u5c07";
    case LoaiQuan::Si: return doSide ? u8"\u4ed5" : u8"\u58eb";
    case LoaiQuan::Tot: return doSide ? u8"\u5175" : u8"\u5352";
    }
    return "?";
}

const char* tenQuan(LoaiQuan loai, NgonNgu ngonNgu)
{
    if (ngonNgu == NgonNgu::English) return tenLoaiQuan(loai);
    switch (loai)
    {
    case LoaiQuan::Xe: return "Xe";
    case LoaiQuan::Voi: return "Tượng";
    case LoaiQuan::Ma: return "Mã";
    case LoaiQuan::Phao: return "Pháo";
    case LoaiQuan::Tuong: return "Tướng";
    case LoaiQuan::Si: return "Sĩ";
    case LoaiQuan::Tot: return "Tốt";
    }
    return "Quân cờ";
}

void veChu(Font font, const char* text, Vector2 viTri, float co, Color mau)
{
    DrawTextEx(font, text, viTri, co, co * 0.03f, mau);
}
}

BanCoRenderer::BanCoRenderer(const TaiNguyenGame& taiNguyen) : taiNguyen_(taiNguyen) {}

Rectangle BanCoRenderer::vungBanCo() const
{
    return BoCucVanDau::vungBanCo(GetScreenWidth(), GetScreenHeight());
}

Vector2 BanCoRenderer::tamO(ViTri viTri) const
{
    return BoCucVanDau::tamO(vungBanCo(), viTri);
}

void BanCoRenderer::veNen() const
{
    const auto& texture = taiNguyen_.nenGiaoDien();
    const float tiLe = std::max(GetScreenWidth() / static_cast<float>(texture.width),
        GetScreenHeight() / static_cast<float>(texture.height));
    const float rongNguon = GetScreenWidth() / tiLe;
    const float caoNguon = GetScreenHeight() / tiLe;
    const Rectangle nguon{
        (texture.width - rongNguon) * 0.5f,
        (texture.height - caoNguon) * 0.5f,
        rongNguon, caoNguon
    };
    DrawTexturePro(texture, nguon,
        { 0, 0, static_cast<float>(GetScreenWidth()), static_cast<float>(GetScreenHeight()) }, {}, 0, WHITE);
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Color{ 7, 8, 10, 72 });
}

void BanCoRenderer::veQuan(const QuanCo& quan, Font font) const
{
    const Vector2 tam = tamO(quan.viTri());
    const float kichThuoc = std::clamp(vungBanCo().width * 0.095f, 38.0f, 58.0f);
    const bool laTuong = quan.loai() == LoaiQuan::Tuong;
    const auto& texture = laTuong ?
        (quan.phe() == Phe::Do ? taiNguyen_.tuongDoThuNghiem() : taiNguyen_.tuongXanhThuNghiem()) :
        (quan.phe() == Phe::Do ? taiNguyen_.quanDo() : taiNguyen_.quanXanh());
    const Rectangle dich{ tam.x - kichThuoc * 0.5f, tam.y - kichThuoc * 0.5f, kichThuoc, kichThuoc };
    DrawTexturePro(texture, { 0, 0, static_cast<float>(texture.width), static_cast<float>(texture.height) }, dich, {}, 0, WHITE);
    const char* chu = kyHieu(quan.loai(), quan.phe());
    const float coChu = kichThuoc * 0.51f;
    const Vector2 doChu = MeasureTextEx(font, chu, coChu, 0.0f);
    veChu(font, chu, { tam.x - doChu.x * 0.5f, tam.y - coChu * 0.49f }, coChu,
        quan.phe() == Phe::Do ? Color{ 117, 16, 20, 255 } : Color{ 3, 74, 78, 255 });
}

void BanCoRenderer::ve(const BoDieuKhienVan& van, Font font, const BanDich& banDich, bool hienNuocDi) const
{
    veNen();
    const Rectangle ban = vungBanCo();
    DrawRectangleRounded({ ban.x - 8, ban.y - 7, ban.width + 16, ban.height + 14 }, 0.025f, 8, Color{ 10, 9, 9, 175 });
    DrawTexturePro(taiNguyen_.banCo(), taiNguyen_.khungAnhBanCo(), ban, {}, 0, WHITE);

    if (!van.lichSu().empty())
    {
        const NuocDi& cuoi = van.lichSu().back();
        DrawCircleV(tamO(cuoi.tu), 25, Color{ 255, 176, 34, 75 });
        DrawCircleLinesV(tamO(cuoi.den), 27, Color{ 255, 214, 71, 245 });
    }
    if (hienNuocDi && van.dangChon())
    {
        for (const ViTri den : van.nuocDiHopLeDaChon())
        {
            const Vector2 tam = tamO(den);
            const bool batQuan = van.banCo().quanTai(den.hang, den.cot) != nullptr;
            if (batQuan)
            {
                DrawCircleV(tam, 18, Color{ 238, 49, 49, 72 });
                DrawCircleLinesV(tam, 22, Color{ 255, 105, 92, 245 });
            }
            else
            {
                DrawCircleV(tam, 10, Color{ 154, 232, 46, 205 });
                DrawCircleLinesV(tam, 14, Color{ 242, 255, 184, 235 });
            }
        }
    }
    for (const auto& quan : van.banCo().cacQuan()) veQuan(*quan, font);

    if (van.dangChon())
    {
        const Vector2 tam = tamO(*van.dangChon());
        DrawCircleLinesV(tam, 31, WHITE);
        DrawCircleLinesV(tam, 33, mauPhe(van.luot()));
    }
    const Vector2 conTro = tamO(van.conTro());
    DrawCircleLinesV(conTro, 34, Color{ 252, 224, 77, 255 });
    DrawCircleLinesV(conTro, 36, Color{ 22, 21, 17, 210 });

    if (!van.daKetThuc() && van.banCo().dangBiChieu(van.luot()))
    {
        for (const auto& quan : van.banCo().cacQuan())
            if (quan->phe() == van.luot() && quan->loai() == LoaiQuan::Tuong)
                DrawCircleLinesV(tamO(quan->viTri()), 38, YELLOW);
    }

    ViTri oHover{};
    if (oDuoiChuot(GetMousePosition(), oHover))
    {
        const QuanCo* quanHover = van.banCo().quanTai(oHover.hang, oHover.cot);
        if (quanHover)
        {
            const char* ten = tenQuan(quanHover->loai(), banDich.ngonNgu());
            const float co = 19.0f;
            const float rong = MeasureTextEx(font, ten, co, co * 0.03f).x + 28.0f;
            Vector2 p{ GetMousePosition().x + 16.0f, GetMousePosition().y - 42.0f };
            p.x = std::clamp(p.x, 8.0f, GetScreenWidth() - rong - 8.0f);
            p.y = std::clamp(p.y, 8.0f, GetScreenHeight() - 40.0f);
            const Rectangle tooltip{ p.x, p.y, rong, 34.0f };
            DrawRectangleRounded(tooltip, 0.25f, 8, Color{ 12, 12, 15, 242 });
            DrawRectangleRoundedLinesEx(tooltip, 0.25f, 8, 2.0f, mauPhe(quanHover->phe()));
            veChu(font, ten, { p.x + 14.0f, p.y + 7.0f }, co, RAYWHITE);
        }
    }
}

bool BanCoRenderer::oDuoiChuot(Vector2 chuot, ViTri& ketQua) const
{
    return BoCucVanDau::oDuoiChuot(vungBanCo(), chuot, ketQua);
}

bool BanCoRenderer::tuKiemTraPicking() const
{
    const ViTri diemCanThu[] = { { 0, 0 }, { 0, 8 }, { 9, 0 }, { 9, 8 }, { 4, 4 }, { 5, 4 } };
    for (const ViTri mongDoi : diemCanThu)
    {
        ViTri thucTe{};
        if (!oDuoiChuot(tamO(mongDoi), thucTe) || thucTe != mongDoi) return false;
    }
    return true;
}
