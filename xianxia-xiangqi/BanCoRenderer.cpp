#include "BanCoRenderer.h"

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

const char* kyHieu(LoaiQuan loai)
{
    switch (loai)
    {
    case LoaiQuan::Xe: return "X";
    case LoaiQuan::Voi: return "V";
    case LoaiQuan::Ma: return "M";
    case LoaiQuan::Phao: return "P";
    case LoaiQuan::Tuong: return "T";
    case LoaiQuan::Si: return "S";
    case LoaiQuan::Tot: return "C";
    }
    return "?";
}

void veChu(Font font, const char* text, Vector2 viTri, float co, Color mau)
{
    DrawTextEx(font, text, viTri, co, co * 0.03f, mau);
}
}

BanCoRenderer::BanCoRenderer(const TaiNguyenGame& taiNguyen) : taiNguyen_(taiNguyen) {}

Rectangle BanCoRenderer::vungBanCo() const
{
    const float cao = std::min(static_cast<float>(GetScreenHeight()) - 28.0f, 760.0f);
    const Rectangle nguon = taiNguyen_.khungAnhBanCo();
    const float tiLe = nguon.height > 0 ? nguon.width / nguon.height : 0.74f;
    const float rong = cao * tiLe;
    const float xToiThieu = 318.0f;
    const float x = std::max(xToiThieu, (GetScreenWidth() - rong) * 0.5f + 38.0f);
    return { x, (GetScreenHeight() - cao) * 0.5f, rong, cao };
}

Vector2 BanCoRenderer::tamO(ViTri viTri) const
{
    const Rectangle ban = vungBanCo();
    // Artwork co vien son va hoa tiet rong; grid nam trong vung noi bo nay.
    const float trai = ban.x + ban.width * 0.145f;
    const float phai = ban.x + ban.width * 0.855f;
    const float tren = ban.y + ban.height * 0.105f;
    const float duoi = ban.y + ban.height * 0.895f;
    return {
        trai + (phai - trai) * viTri.cot / 8.0f,
        tren + (duoi - tren) * viTri.hang / 9.0f
    };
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
    const float kichThuoc = std::clamp(vungBanCo().width * 0.105f, 43.0f, 58.0f);
    const auto& texture = quan.phe() == Phe::Do ? taiNguyen_.quanDo() : taiNguyen_.quanXanh();
    const Rectangle dich{ tam.x - kichThuoc * 0.5f, tam.y - kichThuoc * 0.5f, kichThuoc, kichThuoc };
    DrawTexturePro(texture, { 0, 0, static_cast<float>(texture.width), static_cast<float>(texture.height) }, dich, {}, 0, WHITE);
    const char* chu = kyHieu(quan.loai());
    const float coChu = kichThuoc * 0.48f;
    const Vector2 doChu = MeasureTextEx(font, chu, coChu, 0.0f);
    veChu(font, chu, { tam.x - doChu.x * 0.5f, tam.y - coChu * 0.49f }, coChu,
        quan.phe() == Phe::Do ? Color{ 117, 16, 20, 255 } : Color{ 3, 74, 78, 255 });
}

void BanCoRenderer::veHudPhe(Phe phe, float y, float thoiGian, Font font, NgonNgu ngonNgu) const
{
    const Rectangle khung{ 10.0f, y, 298.0f, 92.0f };
    const auto& avatar = phe == Phe::Do ? taiNguyen_.avatarDo() : taiNguyen_.avatarXanh();
    DrawTexturePro(avatar, { 0, 0, static_cast<float>(avatar.width), static_cast<float>(avatar.height) },
        { khung.x + 9, khung.y + 7, 79, 79 }, {}, 0, WHITE);
    const auto& frame = taiNguyen_.khungHud();
    DrawTexturePro(frame, { 0, 0, static_cast<float>(frame.width), static_cast<float>(frame.height) }, khung, {}, 0, WHITE);

    const char* ten = phe == Phe::Do ?
        (ngonNgu == NgonNgu::TiengViet ? "NGƯỜI CHƠI ĐỎ" : "RED PLAYER") :
        (ngonNgu == NgonNgu::TiengViet ? "NGƯỜI CHƠI XANH" : "TEAL PLAYER");
    veChu(font, ten, { khung.x + 92, khung.y + 20 }, 18, RAYWHITE);
    char dongHo[16]{};
    std::snprintf(dongHo, sizeof(dongHo), "%02d:%02d", static_cast<int>(thoiGian) / 60, static_cast<int>(thoiGian) % 60);
    veChu(font, dongHo, { khung.x + 225, khung.y + 55 }, 19, Color{ 45, 35, 29, 255 });
    DrawCircle(static_cast<int>(khung.x + 101), static_cast<int>(khung.y + 61), 5, mauPhe(phe));
}

void BanCoRenderer::ve(const BoDieuKhienVan& van, Font font, const BanDich& banDich) const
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

    veHudPhe(Phe::Do, 24.0f, van.thoiGianDo(), font, banDich.ngonNgu());
    veHudPhe(Phe::Xanh, 128.0f, van.thoiGianXanh(), font, banDich.ngonNgu());
}

bool BanCoRenderer::oDuoiChuot(Vector2 chuot, ViTri& ketQua) const
{
    const Vector2 goc = tamO({ 0, 0 });
    const Vector2 cuoi = tamO({ 9, 8 });
    const float dx = (cuoi.x - goc.x) / 8.0f;
    const float dy = (cuoi.y - goc.y) / 9.0f;
    const int cot = static_cast<int>(std::round((chuot.x - goc.x) / dx));
    const int hang = static_cast<int>(std::round((chuot.y - goc.y) / dy));
    if (hang < 0 || hang >= BanCo::SoHang || cot < 0 || cot >= BanCo::SoCot) return false;
    const Vector2 tam = tamO({ hang, cot });
    if (std::abs(chuot.x - tam.x) > dx * 0.48f || std::abs(chuot.y - tam.y) > dy * 0.48f) return false;
    ketQua = { hang, cot };
    return true;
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
