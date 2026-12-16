#include "ManHinhXemLai.h"

#include "BoCucVanDau.h"
#include "BanCoRenderer.h"
#include "KyHieuNuocDi.h"
#include "NutQuayLai.h"
#include "QuanCo.h"
#include "SkinBanCo.h"
#include "UiDungChung.h"

#include <algorithm>
#include <cstdio>

namespace
{
const char* kyHieuQuanTrung(LoaiQuan loai, Phe phe)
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

Vector2 tamO(Rectangle ban, ViTri viTri, bool lat)
{
    if (lat) viTri = { 9 - viTri.hang, 8 - viTri.cot };
    return BoCucVanDau::tamO(ban, viTri);
}

void veBanCo(const TaiNguyenGame& tn, const BanCo& banCo, std::optional<NuocDiCoBan> nuocCuoi,
    Font fontQuan, SkinBanCo skin, bool lat, Rectangle ban)
{
    const Rectangle khung{ ban.x - 13.0f, ban.y - 12.0f, ban.width + 26.0f, ban.height + 26.0f };
    DrawRectangleRec({ khung.x + 5.0f, khung.y + 7.0f, khung.width, khung.height }, Color{ 0, 0, 0, 105 });
    if (!Ui::veKhung9(tn.tamBeTongConcept(), khung, Color{ 214, 209, 197, 255 }, 0.10f))
        DrawRectangleRec(khung, Color{ 45, 45, 44, 255 });
    const Texture2D& nen = tn.banCoSkin(skin);
    if (nen.id != 0)
    {
        const float nguonY = lat ? nen.height * (0.09f + 0.82f) : nen.height * 0.09f;
        const float nguonCao = lat ? -nen.height * 0.82f : nen.height * 0.82f;
        const float nguonX = lat ? nen.width * (0.055f + 0.89f) : nen.width * 0.055f;
        const float nguonRong = lat ? -nen.width * 0.89f : nen.width * 0.89f;
        DrawTexturePro(nen, { nguonX, nguonY, nguonRong, nguonCao }, ban, {}, 0.0f, WHITE);
    }
    else
        DrawRectangleRec(ban, Color{ 232, 218, 190, 255 });

    const BangMauSkin& mau = bangMau(skin);
    for (int hang = 0; hang < 10; ++hang)
        DrawLineEx(tamO(ban, { hang, 0 }, lat), tamO(ban, { hang, 8 }, lat), 2.2f, Fade(mau.duongKe, 0.78f));
    for (int cot = 0; cot < 9; ++cot)
    {
        DrawLineEx(tamO(ban, { 0, cot }, lat), tamO(ban, { 4, cot }, lat), 2.2f, Fade(mau.duongKe, 0.78f));
        DrawLineEx(tamO(ban, { 5, cot }, lat), tamO(ban, { 9, cot }, lat), 2.2f, Fade(mau.duongKe, 0.78f));
    }
    const float kichThuoc = std::clamp(ban.width * 0.095f, 28.0f, 56.0f);
    if (nuocCuoi)
    {
        const auto* quan = banCo.quanTai(nuocCuoi->den.hang, nuocCuoi->den.cot);
        if (quan) BanCoRenderer::veDauNuocDi(tamO(ban, nuocCuoi->tu, lat),
            tamO(ban, nuocCuoi->den, lat), kichThuoc, quan->phe());
    }
    for (const auto& quan : banCo.cacQuan())
    {
        const Vector2 tam = tamO(ban, quan->viTri(), lat);
        const Texture2D& anh = tn.quanSkin(skin, quan->phe());
        const Rectangle dich{ tam.x - kichThuoc * 0.5f, tam.y - kichThuoc * 0.5f, kichThuoc, kichThuoc };
        if (anh.id != 0)
            DrawTexturePro(anh, { 0, 0, static_cast<float>(anh.width), static_cast<float>(anh.height) }, dich, {}, 0, WHITE);
        else
        {
            DrawCircleV(tam, kichThuoc * 0.46f, quan->phe() == Phe::Do ? Color{ 235, 215, 185, 255 } : Color{ 190, 225, 220, 255 });
            DrawCircleLinesV(tam, kichThuoc * 0.46f, quan->phe() == Phe::Do ? Color{ 160, 31, 37, 255 } : Color{ 20, 100, 110, 255 });
        }
        const char* chu = kyHieuQuanTrung(quan->loai(), quan->phe());
        const float co = kichThuoc * 0.51f;
        const Vector2 doChu = MeasureTextEx(fontQuan, chu, co, 0);
        DrawTextEx(fontQuan, chu, { tam.x - doChu.x * 0.5f + 1.5f, tam.y - co * 0.49f + 1.5f }, co, 0,
            Color{ 250, 245, 222, 230 });
        DrawTextEx(fontQuan, chu, { tam.x - doChu.x * 0.5f, tam.y - co * 0.49f }, co, 0,
            quan->phe() == Phe::Do ? mau.chuQuanDo : mau.chuQuanXanh);
    }
}

bool veNutBuoc(const TaiNguyenGame& tn, Font font, Rectangle khung, const char* nhan,
    const Texture2D& nen, bool latNgang = false)
{
    const bool hover = CheckCollisionPointRec(GetMousePosition(), khung);
    if (nen.id != 0)
    {
        const Rectangle nguon{ latNgang ? static_cast<float>(nen.width) : 0.0f, 0.0f,
            latNgang ? -static_cast<float>(nen.width) : static_cast<float>(nen.width),
            static_cast<float>(nen.height) };
        DrawTexturePro(nen, nguon, khung, {}, 0.0f,
            hover ? WHITE : Color{ 235, 235, 230, 250 });
    }
    else
        DrawRectangleRec(khung, Color{ 24, 25, 28, 245 });

    if (hover)
        DrawRectangleLinesEx(khung, 2.5f, Color{ 255, 238, 135, 245 });

    const Rectangle vungChu{ khung.x + khung.width * 0.10f, khung.y + khung.height * 0.12f,
        khung.width * 0.80f, khung.height * 0.76f };
    const Color nhanMau = hover ? Color{ 255, 238, 135, 255 } : RAYWHITE;
    const float co = Ui::coChuVuaKhung(font, nhan, 21.0f, vungChu.width - 4.0f, 15.0f);
    Ui::veChuVien(font, nhan, vungChu.x + (vungChu.width - Ui::rongChu(font, nhan, co)) * 0.5f,
        vungChu.y + (vungChu.height - co) * 0.44f, co, nhanMau, BLACK, 2.0f);
    return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}
}

ManHinhXemLai::ManHinhXemLai(const TaiNguyenGame& taiNguyen) : taiNguyen_(taiNguyen) {}

bool ManHinhXemLai::mo(const BoDieuKhienVan& van, bool tiengViet)
{
    trinh_ = std::make_unique<TrinhXemLai>(van);
    if (!trinh_->hopLe()) { trinh_.reset(); return false; }
    taoDanhSachKyHieu(tiengViet);
    return true;
}

bool ManHinhXemLai::mo(const std::filesystem::path& tep, bool tiengViet, std::string& loi)
{
    trinh_ = std::make_unique<TrinhXemLai>(tep, loi);
    if (!trinh_->hopLe()) { trinh_.reset(); return false; }
    taoDanhSachKyHieu(tiengViet);
    return true;
}

void ManHinhXemLai::taoDanhSachKyHieu(bool tiengViet)
{
    kyHieu_.clear();
    if (!trinh_) return;
    const int cuoi = trinh_->soBuoc();
    for (int i = 1; i <= cuoi; ++i)
    {
        trinh_->denBuoc(i - 1);
        const BanCo truoc = trinh_->banCo();
        trinh_->denBuoc(i);
        const auto nuoc = trinh_->nuocCuoi();
        kyHieu_.push_back(nuoc ? kyHieuNuoc(truoc, *nuoc, tiengViet) : std::string{});
    }
    trinh_->denBuoc(cuoi);
}

bool ManHinhXemLai::capNhatVaVe(Font fontTieuDe, Font fontNoiDung, Font fontQuan,
    const BanDich& dich, SkinBanCo skin, bool latBanCo)
{
    if (!trinh_) return true;
    if (IsKeyPressed(KEY_LEFT) || IsKeyPressedRepeat(KEY_LEFT)) trinh_->denBuoc(trinh_->buocHienTai() - 1);
    if (IsKeyPressed(KEY_RIGHT) || IsKeyPressedRepeat(KEY_RIGHT)) trinh_->denBuoc(trinh_->buocHienTai() + 1);
    if (IsKeyPressed(KEY_HOME)) trinh_->denBuoc(0);
    if (IsKeyPressed(KEY_END)) trinh_->denBuoc(trinh_->soBuoc());

    Ui::veNenPhuKin(taiNguyen_.nenGiaoDien(), Color{ 4, 5, 8, 135 });

    const int w = GetScreenWidth(), h = GetScreenHeight();
    const bool hep = w < 900;
    constexpr float TyLeBanDaCat = (1792.0f * 0.89f) / (2400.0f * 0.82f);
    const float caoBanToiDa = hep ? h * 0.54f : h - 102.0f;
    const float rongBanToiDa = hep ? w - 42.0f : w * 0.53f;
    const float rongBan = std::min(rongBanToiDa, caoBanToiDa * TyLeBanDaCat);
    const float caoBan = rongBan / TyLeBanDaCat;
    const Rectangle ban{ hep ? (w - rongBan) * 0.5f : 24.0f,
        hep ? 58.0f : (h - caoBan) * 0.5f, rongBan, caoBan };
    const char* tieuDe = dich.lay(KhoaChu::XemLai);
    const float coTieuDe = Ui::coChuVuaKhung(fontTieuDe, tieuDe, hep ? 31.0f : 42.0f,
        w - 72.0f, 22.0f);
    Ui::veChuVien(fontTieuDe, tieuDe, 36.0f, 18.0f, coTieuDe,
        Color{ 248, 244, 225, 255 }, BLACK, 2.0f);
    veBanCo(taiNguyen_, trinh_->banCo(), trinh_->nuocCuoi(), fontQuan, skin, latBanCo, ban);

    const Rectangle nutQuayLai = NutQuayLai::boCuc(w, h);
    const float panelY = hep ? ban.y + ban.height + 12.0f : 68.0f;
    const Rectangle panel = hep ? Rectangle{ 12.0f, panelY, w - 24.0f,
        std::max(178.0f, nutQuayLai.y - panelY - 8.0f) } :
        Rectangle{ ban.x + ban.width + 26.0f, panelY,
            w - ban.x - ban.width - 50.0f, nutQuayLai.y - panelY - 8.0f };
    DrawRectangleRec({ panel.x + 7.0f, panel.y + 9.0f, panel.width, panel.height }, Color{ 0, 0, 0, 110 });
    if (!Ui::veKhung9(taiNguyen_.tamBeTongConcept(), panel, WHITE, 0.11f))
        DrawRectangleRec(panel, Color{ 42, 43, 46, 248 });
    const float caoNut = hep ? 48.0f : 56.0f;
    const Rectangle giay{ panel.x + 10.0f, panel.y + 10.0f, panel.width - 20.0f,
        panel.height - caoNut - 24.0f };
    DrawRectangleRec({ giay.x + 4.0f, giay.y + 6.0f, giay.width, giay.height }, Color{ 0, 0, 0, 95 });
    if (taiNguyen_.theGiayConcept().id != 0)
    {
        const Texture2D& texPaper = taiNguyen_.theGiayConcept();
        DrawTexturePro(texPaper,
            { 0, 0, static_cast<float>(texPaper.width), static_cast<float>(texPaper.height) },
            giay, {}, 0.0f, WHITE);
    }
    else
        DrawRectangleRec(giay, Color{ 238, 233, 213, 248 });

    char buoc[48]{};
    std::snprintf(buoc, sizeof(buoc), "%d / %d", trinh_->buocHienTai(), trinh_->soBuoc());
    const Rectangle dauGiay{ giay.x + giay.width * (159.0f / 944.0f),
        giay.y + giay.height * (138.0f / 800.0f), giay.width * (580.0f / 944.0f),
        giay.height * (90.0f / 800.0f) };
    const float coBuoc = Ui::coChuVuaKhung(fontTieuDe, buoc, hep ? 21.0f : 25.0f,
        dauGiay.width - 8.0f, 17.0f);
    Ui::veChuVien(fontTieuDe, buoc, dauGiay.x + (dauGiay.width - Ui::rongChu(fontTieuDe, buoc, coBuoc)) * 0.5f,
        dauGiay.y + (dauGiay.height - coBuoc) * 0.42f, coBuoc,
        Color{ 246, 242, 222, 255 }, Color{ 10, 24, 25, 255 }, 1.5f);

    const Rectangle vungDanhSach{ giay.x + giay.width * (134.0f / 944.0f) + 12.0f,
        giay.y + giay.height * (234.0f / 800.0f) + 6.0f, giay.width * (630.0f / 944.0f) - 24.0f,
        giay.height * (506.0f / 800.0f) - 14.0f };
    const float caoDong = std::max(28.0f, hep ? 30.0f : 33.0f);
    const int soDong = std::max(1, static_cast<int>(vungDanhSach.height / caoDong));
    int dau = std::max(0, trinh_->buocHienTai() - soDong);
    dau = std::min(dau, std::max(0, static_cast<int>(kyHieu_.size()) - soDong));
    for (int i = dau; i < static_cast<int>(kyHieu_.size()) && i < dau + soDong; ++i)
    {
        const bool hienTai = i + 1 == trinh_->buocHienTai();
        const Rectangle dong{ vungDanhSach.x, vungDanhSach.y + (i - dau) * caoDong,
            vungDanhSach.width, caoDong - 3.0f };
        if (hienTai) DrawRectangleRounded(dong, 0.15f, 6, Color{ 18, 202, 193, 115 });
        std::string text = std::to_string(i + 1) + ". " + kyHieu_[static_cast<std::size_t>(i)];
        Ui::veChu(fontNoiDung, text.c_str(), dong.x + 8, dong.y + 3,
            Ui::coChuVuaKhung(fontNoiDung, text.c_str(), 21.0f, dong.width - 16.0f, 18.0f),
            Color{ 24, 24, 23, 255 });
    }

    const float gap = hep ? 4.0f : 8.0f;
    const float rongNut = (panel.width - 20.0f - gap * 3.0f) / 4.0f;
    const float yNut = panel.y + panel.height - caoNut - 8.0f;
    const Rectangle nutDau{ panel.x + 10.0f, yNut, rongNut, caoNut };
    const Rectangle nutTruoc{ nutDau.x + rongNut + gap, yNut, rongNut, caoNut };
    const Rectangle nutSau{ nutTruoc.x + rongNut + gap, yNut, rongNut, caoNut };
    const Rectangle nutCuoi{ nutSau.x + rongNut + gap, yNut, rongNut, caoNut };

    const Texture2D& anhUndo = taiNguyen_.nutHoanNuocConcept();
    const Texture2D& anhRedo = taiNguyen_.nutLamLaiConcept().id != 0 ?
        taiNguyen_.nutLamLaiConcept() : taiNguyen_.nutHoanNuocConcept();
    const bool latRedo = taiNguyen_.nutLamLaiConcept().id == 0;

    const std::string nhanTruoc = std::string("< ") + dich.lay(KhoaChu::BuocTruoc);
    const std::string nhanSau = std::string(dich.lay(KhoaChu::BuocSau)) + " >";

    if (veNutBuoc(taiNguyen_, fontTieuDe, nutDau, "|<<", anhUndo, false)) trinh_->denBuoc(0);
    if (veNutBuoc(taiNguyen_, fontNoiDung, nutTruoc, nhanTruoc.c_str(), anhUndo, false))
        trinh_->denBuoc(trinh_->buocHienTai() - 1);
    if (veNutBuoc(taiNguyen_, fontNoiDung, nutSau, nhanSau.c_str(), anhRedo, latRedo))
        trinh_->denBuoc(trinh_->buocHienTai() + 1);
    if (veNutBuoc(taiNguyen_, fontTieuDe, nutCuoi, ">>|", anhRedo, latRedo)) trinh_->denBuoc(trinh_->soBuoc());

    const bool quayLai = NutQuayLai::ve(taiNguyen_.muiTenQuayLai(), fontNoiDung, dich);
    return quayLai || IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_BACKSPACE);
}

bool ManHinhXemLai::dangMo() const { return trinh_ != nullptr; }
int ManHinhXemLai::buocHienTai() const { return trinh_ ? trinh_->buocHienTai() : 0; }
