#include "BanCoRenderer.h"

#include "BoCucVanDau.h"
#include "QuanCo.h"
#include "SkinBanCo.h"
#include "UiDungChung.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>

namespace
{
Color mauPhe(Phe phe)
{
    return phe == Phe::Do ? Color{ 238, 49, 49, 255 } : Color{ 18, 202, 193, 255 };
}

struct MauQuanSkin
{
    Color nenDo;
    Color nenXanh;
    Color vienDo;
    Color vienXanh;
    Color chuDo;
    Color chuXanh;
    Color bong;
    float tyLeChu;
};

const MauQuanSkin& mauQuanSkin(SkinBanCo skin)
{
    static const std::array<MauQuanSkin, static_cast<int>(SkinBanCo::SoLuong)> BangMauQuan{
        MauQuanSkin{ Color{ 244, 224, 190, 255 }, Color{ 222, 231, 211, 255 },
            Color{ 221, 38, 42, 255 }, Color{ 9, 151, 153, 255 },
            Color{ 150, 16, 22, 255 }, Color{ 12, 38, 40, 255 }, Color{ 8, 8, 10, 175 }, 0.63f },
        MauQuanSkin{ Color{ 246, 231, 193, 255 }, Color{ 225, 210, 170, 255 },
            Color{ 123, 30, 30, 255 }, Color{ 23, 58, 61, 255 },
            Color{ 142, 18, 20, 255 }, Color{ 15, 32, 34, 255 }, Color{ 34, 22, 13, 170 }, 0.62f },
        MauQuanSkin{ Color{ 33, 19, 27, 255 }, Color{ 12, 32, 39, 255 },
            Color{ 255, 78, 120, 255 }, Color{ 67, 243, 229, 255 },
            Color{ 140, 12, 45, 255 }, Color{ 5, 49, 61, 255 }, Color{ 0, 0, 0, 210 }, 0.62f },
        MauQuanSkin{ Color{ 243, 233, 210, 255 }, Color{ 239, 231, 213, 255 },
            Color{ 141, 35, 35, 255 }, Color{ 35, 74, 74, 255 },
            Color{ 145, 19, 20, 255 }, Color{ 15, 34, 36, 255 }, Color{ 48, 42, 32, 155 }, 0.63f }
    };
    int i = static_cast<int>(skin);
    if (i < 0 || i >= static_cast<int>(BangMauQuan.size())) i = 0;
    return BangMauQuan[static_cast<std::size_t>(i)];
}

const char* chuUtf8(const char* text) { return text; }
#if defined(__cpp_char8_t)
const char* chuUtf8(const char8_t* text) { return reinterpret_cast<const char*>(text); }
#endif

const char* kyHieu(LoaiQuan loai, Phe phe)
{
    const bool doSide = phe == Phe::Do;
    switch (loai)
    {
    case LoaiQuan::Xe: return doSide ? chuUtf8(u8"\u4fe5") : chuUtf8(u8"\u8eca");
    case LoaiQuan::Voi: return doSide ? chuUtf8(u8"\u76f8") : chuUtf8(u8"\u8c61");
    case LoaiQuan::Ma: return doSide ? chuUtf8(u8"\u508c") : chuUtf8(u8"\u99ac");
    case LoaiQuan::Phao: return doSide ? chuUtf8(u8"\u70ae") : chuUtf8(u8"\u7832");
    case LoaiQuan::Tuong: return doSide ? chuUtf8(u8"\u5e25") : chuUtf8(u8"\u5c07");
    case LoaiQuan::Si: return doSide ? chuUtf8(u8"\u4ed5") : chuUtf8(u8"\u58eb");
    case LoaiQuan::Tot: return doSide ? chuUtf8(u8"\u5175") : chuUtf8(u8"\u5352");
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

void BanCoRenderer::datSkinBanCo(SkinBanCo skin, bool latBanCo)
{
    skin_ = skin;
    latBanCo_ = latBanCo;
}

Rectangle BanCoRenderer::vungBanCo() const
{
    if (tapTrung_) return BoCucVanDau::banTapTrung(GetScreenWidth(), GetScreenHeight());
    return BoCucVanDau::vungBanCo(GetScreenWidth(), GetScreenHeight());
}

float BanCoRenderer::duongKinhQuan() const
{
    const float co = vungBanCo().width * 0.095f;
    return tapTrung_ ? co : std::clamp(co, 38.0f, 58.0f);
}

Vector2 BanCoRenderer::tamO(ViTri viTri) const
{
    if (latBanCo_) viTri = { 9 - viTri.hang, 8 - viTri.cot };
    return BoCucVanDau::tamO(vungBanCo(), viTri);
}

void BanCoRenderer::veNen() const
{
    if (tapTrung_)
    {
        ClearBackground(Color{ 20, 23, 25, 255 });
        if (taiNguyen_.nenTapTrung().id) Ui::veNenPhuKin(taiNguyen_.nenTapTrung(), BLANK);
        return;
    }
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
    const float kichThuoc = duongKinhQuan();
    const MauQuanSkin& mau = mauQuanSkin(skin_);
    const bool pheDo = quan.phe() == Phe::Do;
    const Color nen = pheDo ? mau.nenDo : mau.nenXanh;
    const Color vien = pheDo ? mau.vienDo : mau.vienXanh;
    const Color mauChu = pheDo ? mau.chuDo : mau.chuXanh;
    const Rectangle dich{ tam.x - kichThuoc * 0.5f, tam.y - kichThuoc * 0.5f, kichThuoc, kichThuoc };
    DrawCircleV({ tam.x + 2.5f, tam.y + 3.5f }, kichThuoc * 0.47f, mau.bong);
    const bool coTexture = taiNguyen_.coQuanSkin(skin_, quan.phe());
    if (coTexture)
    {
        const auto& texture = taiNguyen_.quanSkin(skin_, quan.phe());
        DrawTexturePro(texture, { 0, 0, static_cast<float>(texture.width), static_cast<float>(texture.height) },
            dich, {}, 0, WHITE);
    }
    else
    {
        DrawCircleV(tam, kichThuoc * 0.47f, vien);
        DrawCircleV(tam, kichThuoc * 0.405f, nen);
        DrawCircleV({ tam.x - kichThuoc * 0.11f, tam.y - kichThuoc * 0.13f },
            kichThuoc * 0.12f, Color{ 255, 255, 255, 38 });
        DrawCircleLinesV(tam, kichThuoc * 0.35f, Fade(vien, 0.88f));
    }
    const char* chu = kyHieu(quan.loai(), quan.phe());
    const float coChu = kichThuoc * mau.tyLeChu;
    const Vector2 doChu = MeasureTextEx(font, chu, coChu, coChu * 0.03f);
    const Vector2 viTriChu{ std::round(tam.x - doChu.x * 0.5f),
        std::round(tam.y - doChu.y * 0.5f - kichThuoc * 0.01f) };
    DrawCircleV(tam, kichThuoc * 0.33f, Color{ 251, 240, 212, 255 });
    DrawCircleLinesV(tam, kichThuoc * 0.33f, Fade(vien, 0.75f));
    veChu(font, chu, viTriChu, coChu, mauChu);
}

void BanCoRenderer::veDauNuocDi(Vector2 tu, Vector2 den, float duongKinhQuan, Phe phe)
{
    const float dx = den.x - tu.x, dy = den.y - tu.y;
    const float dai = std::hypot(dx, dy);
    if (dai < 1) return;
    const Vector2 huong{ dx / dai, dy / dai };
    const Color mau = mauPhe(phe);
    const float vienDich = duongKinhQuan * 0.50f;
    const float dauMui = std::max(dai * 0.42f, dai - vienDich);
    const float canh = std::min(9.0f, dauMui * 0.45f);
    const Vector2 ngon{ tu.x + huong.x * dauMui, tu.y + huong.y * dauMui };
    const Vector2 goc{ ngon.x - huong.x * canh, ngon.y - huong.y * canh };
    const Vector2 trai{ goc.x - huong.y * canh * 0.65f, goc.y + huong.x * canh * 0.65f };
    const Vector2 phai{ goc.x + huong.y * canh * 0.65f, goc.y - huong.x * canh * 0.65f };

    DrawLineEx(tu, goc, 6, Ui::MucDen);
    DrawLineEx(tu, goc, 3, mau);
    DrawTriangle(ngon, phai, trai, mau);
    DrawTriangleLines(ngon, phai, trai, Ui::MucDen);
    DrawCircleV(tu, 7, Ui::MucDen);
    DrawRing(tu, 3, 6, 0, 360, 24, mau);
    DrawRing(den, vienDich - 1, vienDich + 4, 0, 360, 48, Ui::MucDen);
    DrawRing(den, vienDich, vienDich + 3, 0, 360, 48, mau);
}

void BanCoRenderer::ve(const BoDieuKhienVan& van, Font font, const BanDich& banDich, bool hienNuocDi) const
{
    veNen();
    const Rectangle ban = vungBanCo();
    const Rectangle bong{ ban.x - 17.0f, ban.y - 15.0f, ban.width + 34.0f, ban.height + 34.0f };
    DrawRectangleRec({ bong.x + 5.0f, bong.y + 7.0f, bong.width, bong.height }, Color{ 0, 0, 0, 105 });
    if (!Ui::veKhung9(taiNguyen_.tamBeTongConcept(), bong, Color{ 214, 209, 197, 255 }, 0.10f))
        DrawRectangleRec(bong, Color{ 45, 45, 44, 255 });
    const Texture2D& anhBan = taiNguyen_.banCoSkin(skin_);
    if (anhBan.id != 0)
    {
        const Rectangle nguonBan{ anhBan.width * 0.055f, anhBan.height * 0.09f,
            anhBan.width * 0.89f, anhBan.height * 0.82f };
        DrawTexturePro(anhBan, nguonBan,
            ban, {}, 0, WHITE);
    }
    else
    {
        DrawRectangleRec(ban, Color{ 232, 218, 190, 255 });
    }
    const BangMauSkin& mau = bangMau(skin_);
    for (int hang = 0; hang < 10; ++hang)
        DrawLineEx(tamO({ hang, 0 }), tamO({ hang, 8 }), skin_ == SkinBanCo::Graffiti ? 3.0f : 2.2f,
            Fade(mau.duongKe, skin_ == SkinBanCo::Graffiti ? 0.90f : 0.78f));
    for (int cot = 0; cot < 9; ++cot)
    {
        DrawLineEx(tamO({ 0, cot }), tamO({ 4, cot }), skin_ == SkinBanCo::Graffiti ? 3.0f : 2.2f,
            Fade(mau.duongKe, skin_ == SkinBanCo::Graffiti ? 0.90f : 0.78f));
        DrawLineEx(tamO({ 5, cot }), tamO({ 9, cot }), skin_ == SkinBanCo::Graffiti ? 3.0f : 2.2f,
            Fade(mau.duongKe, skin_ == SkinBanCo::Graffiti ? 0.90f : 0.78f));
    }

    // Files and ranks use the same fixed coordinates as the move history when flipped.
    const Font nhan = taiNguyen_.fontNoiDungDam();
    const float coNhan = std::clamp(ban.width * 0.04f, 10.0f, 15.0f);
    auto veToaDo = [&](const char* text, float x, float y)
    {
        const float rong = Ui::rongChu(nhan, text, coNhan);
        DrawRectangleRec({ x - rong / 2 - 2, y - 1, rong + 4, coNhan + 2 }, Ui::MucDen);
        Ui::veChu(nhan, text, std::round(x - rong / 2), std::round(y), coNhan, Ui::TrangKem);
    };
    for (int cot = 0; cot < 9; ++cot)
    {
        const char ten[]{ static_cast<char>('A' + cot), 0 };
        veToaDo(ten, tamO({ 0, cot }).x, ban.y + ban.height - coNhan * 0.2f);
    }
    for (int hang = 0; hang < 10; ++hang)
    {
        char so[4];
        std::snprintf(so, sizeof(so), "%d", 10 - hang);
        veToaDo(so, ban.x - 5, tamO({ hang, 0 }).y - coNhan / 2);
    }

    const auto& lichSu = van.lichSu();
    const size_t batDau = tapTrung_ ? lichSu.size() : (lichSu.size() > 1 ? lichSu.size() - 2 : 0);
    for (size_t i = batDau; i < lichSu.size(); ++i)
    {
        const NuocDi& nuoc = lichSu[i];
        veDauNuocDi(tamO(nuoc.tu), tamO(nuoc.den), duongKinhQuan(), nuoc.phe);
    }
    for (const auto& quan : van.banCo().cacQuan()) veQuan(*quan, font);
    const float banKinh = duongKinhQuan() * 0.47f;
    if (hienNuocDi && van.dangChon())
    {
        for (const ViTri den : van.nuocDiHopLeDaChon())
        {
            const Vector2 tam = tamO(den);
            const bool batQuan = van.banCo().quanTai(den.hang, den.cot) != nullptr;
            if (batQuan)
            {
                DrawRing(tam, banKinh - 2, banKinh + 2, 0, 360, 48, BLACK);
                DrawRing(tam, banKinh - 1, banKinh + 1, 0, 360, 48, mau.vongAn);
            }
            else
            {
                DrawCircleV(tam, 10, mau.diemDi);
                DrawCircleLinesV(tam, 14, Fade(mau.diemDi, 0.92f));
            }
        }
    }

    if (van.dangChon())
    {
        const Vector2 tam = tamO(*van.dangChon());
        DrawCircleLinesV(tam, banKinh + 1, WHITE);
        DrawCircleLinesV(tam, banKinh + 2, mau.vienChon);
    }
    const Vector2 conTro = tamO(van.conTro());
    DrawCircleLinesV(conTro, banKinh + 3, Color{ 252, 224, 77, 255 });
    DrawCircleLinesV(conTro, banKinh + 4, Color{ 22, 21, 17, 210 });

    if (!van.daKetThuc() && van.banCo().dangBiChieu(van.luot()))
    {
        for (const auto& quan : van.banCo().cacQuan())
            if (quan->phe() == van.luot() && quan->loai() == LoaiQuan::Tuong)
                DrawCircleLinesV(tamO(quan->viTri()), tapTrung_ ? banKinh + 3 : 38, YELLOW);
    }

    ViTri oHover{};
    if (!tapTrung_ && oDuoiChuot(GetMousePosition(), oHover))
    {
        const QuanCo* quanHover = van.banCo().quanTai(oHover.hang, oHover.cot);
        if (quanHover)
        {
            const char* ten = tenQuan(quanHover->loai(), banDich.ngonNgu());
            const Font fontText = taiNguyen_.fontTieuDe();
            const float rongToiDa = std::max(1.0f, GetScreenWidth() - 16.0f);
            const float rongMongMuon = MeasureTextEx(fontText, ten, 19.0f, 19.0f * 0.035f).x + 28.0f;
            const float co = 19.0f * std::min(1.0f, rongToiDa / std::max(1.0f, rongMongMuon));
            const float rong = std::min(rongToiDa,
                MeasureTextEx(fontText, ten, co, co * 0.035f).x + 28.0f);
            const Vector2 chuot = GetMousePosition();
            Vector2 p{ chuot.x + 16.0f, chuot.y - 42.0f };
            if (p.x + rong > GetScreenWidth() - 8.0f) p.x = chuot.x - rong - 16.0f;
            if (p.y < 8.0f) p.y = chuot.y + 24.0f;
            p.x = std::clamp(p.x, 8.0f, std::max(8.0f, GetScreenWidth() - rong - 8.0f));
            p.y = std::clamp(p.y, 8.0f, std::max(8.0f, GetScreenHeight() - 40.0f));
            if (GetScreenWidth() < 900 && p.y + 34.0f > GetScreenHeight() - 54.0f && p.x + rong > GetScreenWidth() - 150.0f)
                p.y = std::max(8.0f, static_cast<float>(GetScreenHeight()) - 54.0f - 38.0f);
            const Rectangle tooltip{ p.x, p.y, rong, 34.0f };
            DrawRectangleRounded(tooltip, 0.25f, 8, Color{ 12, 12, 15, 242 });
            DrawRectangleRoundedLinesEx(tooltip, 0.25f, 8, 2.0f, mauPhe(quanHover->phe()));
            const Vector2 doChu = MeasureTextEx(fontText, ten, co, co * 0.035f);
            Ui::veChuVien(fontText, ten, p.x + (rong - doChu.x) * 0.5f,
                p.y + (tooltip.height - doChu.y) * 0.5f, co, RAYWHITE, BLACK, 1.2f);
        }
    }
}

bool BanCoRenderer::oDuoiChuot(Vector2 chuot, ViTri& ketQua) const
{
    if (!BoCucVanDau::oDuoiChuot(vungBanCo(), chuot, ketQua)) return false;
    if (latBanCo_) ketQua = { 9 - ketQua.hang, 8 - ketQua.cot };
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
