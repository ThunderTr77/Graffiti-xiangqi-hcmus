#include "ManHinhCaiDat.h"

#include "NutQuayLai.h"
#include "SkinBanCo.h"
#include "UiDungChung.h"

#include <algorithm>
#include <array>
#include <cstdio>
#include <string>

namespace
{
constexpr int SoMuc = 10;
constexpr std::array<int, 4> CacMocThoiGian{ 300, 600, 900, 0 };

Color xanhNgoc() { return Color{ 18, 202, 193, 255 }; }

int chiSoThoiGian(int giay)
{
    for (int i = 0; i < static_cast<int>(CacMocThoiGian.size()); ++i)
        if (CacMocThoiGian[static_cast<std::size_t>(i)] == giay) return i;
    return 1;
}

template <typename T>
T xoayGiaTri(T hienTai, int soLuong, int huong)
{
    int i = (static_cast<int>(hienTai) + huong) % soLuong;
    if (i < 0) i += soLuong;
    return static_cast<T>(i);
}

const char* tenThoiGian(const BanDich& dich, int giay, char* dem, std::size_t soByte)
{
    if (giay == 0) return dich.lay(KhoaChu::KhongGioiHan);
    std::snprintf(dem, soByte, "%d min", giay / 60);
    return dem;
}

KhoaChu khoaMucDo(MucDoMay mucDo)
{
    switch (mucDo)
    {
    case MucDoMay::De: return KhoaChu::De;
    case MucDoMay::Kho: return KhoaChu::Kho;
    case MucDoMay::TrungBinh: return KhoaChu::TrungBinh;
    }
    return KhoaChu::TrungBinh;
}

void veLopAnh(const Texture2D& texture, Rectangle khung, Color mau = WHITE)
{
    if (texture.id == 0)
    {
        DrawRectangleRec(khung, Color{ 20, 21, 24, 238 });
        return;
    }
    // Crop only the dark brush stroke (left ~68% of texture), excluding the yellow speaker and notes on the right
    const float rongNguon = static_cast<float>(texture.width) * 0.68f;
    DrawTexturePro(texture, { 0.0f, 0.0f, rongNguon, static_cast<float>(texture.height) },
        khung, {}, 0.0f, mau);
}

int veNutGiaTri(const TaiNguyenGame& tn, Font font, Rectangle khung,
    const char* nhan, const char* giaTri, bool chon, bool hep = false)
{
    const bool hover = CheckCollisionPointRec(GetMousePosition(), khung);
    const Texture2D& netSon = tn.nhanAmThanhConcept();
    if (netSon.id != 0)
    {
        const float rongNguon = static_cast<float>(netSon.width) * 0.69f;
        DrawTexturePro(netSon, { 0.0f, 0.0f, rongNguon, static_cast<float>(netSon.height) },
            khung, {}, 0.0f,
            chon || hover ? Color{ 255, 255, 255, 255 } : Color{ 230, 230, 230, 248 });
    }
    else
        DrawRectangleRec(khung, Color{ 28, 29, 32, 245 });
    if (chon || hover)
        DrawLineEx({ khung.x + 10.0f, khung.y + khung.height - 3.0f },
            { khung.x + khung.width - 12.0f, khung.y + khung.height - 1.0f },
            chon ? 4.0f : 2.5f, chon ? Ui::VangHoPhach : Ui::XanhNgoc);

    // Left label: >= 22px
    const float coNhan = Ui::coChuVuaKhung(font, nhan, hep ? 17.0f : 23.0f, khung.width * 0.44f, 14.0f);
    Ui::veChuVien(font, nhan, khung.x + 18.0f, khung.y + (khung.height - coNhan) * 0.45f,
        coNhan, Ui::TrangKem, Ui::DenBong, 1.5f);

    // Right column: left arrow (<), value text (>= 22px), right arrow (>)
    const float coGiaTri = Ui::coChuVuaKhung(font, giaTri, hep ? 17.0f : 23.0f, khung.width * 0.34f, 14.0f);
    const float rongGiaTri = Ui::rongChu(font, giaTri, coGiaTri);
    const float nutMuiTenRong = hep ? 22.0f : 28.0f;
    const float nutMuiTenCao = khung.height * 0.72f;
    const float khoangDem = 5.0f;

    const float xPhai = khung.x + khung.width - 16.0f;
    const Rectangle vungMuiTenPhai{ xPhai - nutMuiTenRong, khung.y + (khung.height - nutMuiTenCao) * 0.5f, nutMuiTenRong, nutMuiTenCao };
    const float xGiaTri = vungMuiTenPhai.x - khoangDem - rongGiaTri;
    const Rectangle vungMuiTenTrai{ xGiaTri - khoangDem - nutMuiTenRong, khung.y + (khung.height - nutMuiTenCao) * 0.5f, nutMuiTenRong, nutMuiTenCao };

    const bool hoverTrai = CheckCollisionPointRec(GetMousePosition(), vungMuiTenTrai);
    const bool hoverPhai = CheckCollisionPointRec(GetMousePosition(), vungMuiTenPhai);

    // Draw arrow <
    const float coMuiTen = hep ? 16.0f : 20.0f;
    Ui::veChuVien(font, "<", vungMuiTenTrai.x + (vungMuiTenTrai.width - Ui::rongChu(font, "<", coMuiTen)) * 0.5f,
        vungMuiTenTrai.y + (vungMuiTenTrai.height - coMuiTen) * 0.44f, coMuiTen,
        hoverTrai ? Ui::VangHoPhach : Color{ 180, 185, 190, 255 }, Ui::DenBong, 1.5f);

    // Draw value
    Ui::veChuVien(font, giaTri, xGiaTri, khung.y + (khung.height - coGiaTri) * 0.44f, coGiaTri,
        chon ? Ui::VangHoPhach : Ui::TrangKem, Ui::DenBong, 1.5f);

    // Draw arrow >
    Ui::veChuVien(font, ">", vungMuiTenPhai.x + (vungMuiTenPhai.width - Ui::rongChu(font, ">", coMuiTen)) * 0.5f,
        vungMuiTenPhai.y + (vungMuiTenPhai.height - coMuiTen) * 0.44f, coMuiTen,
        hoverPhai ? Ui::VangHoPhach : Color{ 180, 185, 190, 255 }, Ui::DenBong, 1.5f);

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        if (hoverTrai) return -1;
        if (hoverPhai) return 1;
        if (hover) return 1;
    }
    return 0;
}

void veXemTruoc(const TaiNguyenGame& tn, const CaiDatGame& caiDat, Rectangle khung)
{
    DrawRectangleRec({ khung.x + 3.0f, khung.y + 4.0f, khung.width, khung.height }, Color{ 0, 0, 0, 72 });
    if (!Ui::veKhung9(tn.theGiayConcept(), khung, WHITE, 0.15f))
        DrawRectangleRec(khung, Color{ 238, 234, 218, 248 });
    const float rongTape = 58.0f;
    const float caoTape = 24.0f;
    Ui::veBangKeo(tn.bangKeoConcept(), { khung.x - 6.0f, khung.y - 4.0f, rongTape, caoTape }, WHITE, -32.0f);
    Ui::veBangKeo(tn.bangKeoConcept(), { khung.x + khung.width - rongTape + 6.0f, khung.y - 4.0f, rongTape, caoTape }, WHITE, 32.0f);
    Ui::veBangKeo(tn.bangKeoConcept(), { khung.x - 6.0f, khung.y + khung.height - caoTape + 4.0f, rongTape, caoTape }, WHITE, 32.0f);
    Ui::veBangKeo(tn.bangKeoConcept(), { khung.x + khung.width - rongTape + 6.0f, khung.y + khung.height - caoTape + 4.0f, rongTape, caoTape }, WHITE, -32.0f);

    const Texture2D& ban = tn.banCoSkin(caiDat.skin);
    const float padX = 13.0f;
    const float padY = 13.0f;
    const Rectangle vungToiDa{ khung.x + padX, khung.y + padY,
        khung.width - padX * 2.0f, khung.height - padY * 2.0f };
    Rectangle vungBan = vungToiDa;

    if (ban.id != 0)
    {
        const Rectangle nguonBan{ ban.width * 0.045f, ban.height * 0.092f,
            ban.width * 0.91f, ban.height * 0.816f };
        const float tyLeNguon = nguonBan.width / std::max(1.0f, nguonBan.height);
        const float tyLeDich = vungToiDa.width / std::max(1.0f, vungToiDa.height);
        if (tyLeDich > tyLeNguon)
        {
            vungBan.width = vungToiDa.height * tyLeNguon;
            vungBan.x = vungToiDa.x + (vungToiDa.width - vungBan.width) * 0.5f;
        }
        else
        {
            vungBan.height = vungToiDa.width / std::max(0.001f, tyLeNguon);
            vungBan.y = vungToiDa.y + (vungToiDa.height - vungBan.height) * 0.5f;
        }
        DrawTexturePro(ban, nguonBan, vungBan, {}, 0.0f, WHITE);
    }
    else
    {
        DrawRectangleRec(vungBan, Color{ 220, 190, 140, 255 });
    }

    // Grid coordinates
    constexpr std::array<float, 9> Cot{
        0.0636f, 0.1765f, 0.2869f, 0.3947f, 0.5000f,
        0.6054f, 0.7107f, 0.8210f, 0.9389f
    };
    constexpr std::array<float, 10> Hang{
        0.0387f, 0.1341f, 0.2235f, 0.3354f, 0.4430f,
        0.5570f, 0.6524f, 0.7540f, 0.8455f, 0.9370f
    };
    const BangMauSkin& mau = bangMau(caiDat.skin);
    for (int h = 0; h < 10; ++h)
    {
        const float y = vungBan.y + vungBan.height * Hang[h];
        DrawLineEx({ vungBan.x + vungBan.width * Cot[0], y },
            { vungBan.x + vungBan.width * Cot[8], y }, 1.5f, Fade(mau.duongKe, 0.75f));
    }
    for (int c = 0; c < 9; ++c)
    {
        const float x = vungBan.x + vungBan.width * Cot[c];
        DrawLineEx({ x, vungBan.y + vungBan.height * Hang[0] },
            { x, vungBan.y + vungBan.height * Hang[4] }, 1.5f, Fade(mau.duongKe, 0.75f));
        DrawLineEx({ x, vungBan.y + vungBan.height * Hang[5] },
            { x, vungBan.y + vungBan.height * Hang[9] }, 1.5f, Fade(mau.duongKe, 0.75f));
    }

    // Draw several pieces on the correct grid
    const float kichQuan = std::clamp(vungBan.width * 0.10f, 18.0f, 36.0f);
    auto veQuanO = [&](int hang, int cot, Phe phe, const char* kyHieu)
    {
        if (caiDat.latBanCo) { hang = 9 - hang; cot = 8 - cot; }
        const Vector2 tam{ vungBan.x + vungBan.width * Cot[cot],
                           vungBan.y + vungBan.height * Hang[hang] };
        const Texture2D& texture = tn.quanSkin(caiDat.skin, phe);
        const Rectangle dich{ tam.x - kichQuan * 0.5f, tam.y - kichQuan * 0.5f, kichQuan, kichQuan };
        if (texture.id != 0)
            DrawTexturePro(texture, { 0, 0, static_cast<float>(texture.width), static_cast<float>(texture.height) },
                dich, {}, 0.0f, WHITE);
        else
        {
            DrawCircleV(tam, kichQuan * 0.46f, phe == Phe::Do ? Color{ 235, 215, 185, 255 } : Color{ 190, 225, 220, 255 });
            DrawCircleLinesV(tam, kichQuan * 0.46f, phe == Phe::Do ? Color{ 160, 31, 37, 255 } : Color{ 20, 100, 110, 255 });
        }
        const float coChu = kichQuan * 0.52f;
        const Vector2 doChu = MeasureTextEx(tn.fontQuanCo(), kyHieu, coChu, 0.0f);
        const Color mauChu = phe == Phe::Do ? mau.chuQuanDo : mau.chuQuanXanh;
        DrawTextEx(tn.fontQuanCo(), kyHieu,
            { tam.x - doChu.x * 0.5f + 1.0f, tam.y - coChu * 0.48f + 1.0f },
            coChu, 0.0f, Color{ 250, 245, 222, 230 });
        DrawTextEx(tn.fontQuanCo(), kyHieu,
            { tam.x - doChu.x * 0.5f, tam.y - coChu * 0.48f },
            coChu, 0.0f, mauChu);
    };

    // Red pieces on correct intersections:
    veQuanO(9, 4, Phe::Do, u8"帥"); // General
    veQuanO(9, 3, Phe::Do, u8"仕"); // Advisor
    veQuanO(9, 0, Phe::Do, u8"俥"); // Rook
    veQuanO(7, 1, Phe::Do, u8"炮"); // Cannon
    veQuanO(6, 4, Phe::Do, u8"兵"); // Pawn
    // Teal pieces on correct intersections:
    veQuanO(0, 4, Phe::Xanh, u8"將"); // General
    veQuanO(0, 1, Phe::Xanh, u8"馬"); // Horse
    veQuanO(2, 7, Phe::Xanh, u8"砲"); // Cannon
    veQuanO(3, 4, Phe::Xanh, u8"卒"); // Pawn
}

bool veNutAnh(Font fontTieuDe, const Texture2D& texture,
    Rectangle khung, const char* text, bool chon, Color mauDuPhong)
{
    const bool hover = CheckCollisionPointRec(GetMousePosition(), khung);
    if (texture.id != 0)
        DrawTexturePro(texture, { 0, 0, static_cast<float>(texture.width), static_cast<float>(texture.height) },
            khung, {}, 0.0f, WHITE);
    else
        DrawRectangleRec(khung, mauDuPhong);
    if (chon || hover)
        DrawLineEx({ khung.x + 8.0f, khung.y + 1.0f },
            { khung.x + khung.width - 8.0f, khung.y - 1.0f }, chon ? 4.0f : 2.5f,
            Ui::VangHoPhach);

    // Exact label_rect from antigravity-art-m3b:
    // btn-save (1407x406): [264, 88, 770, 254] -> x=0.188, y=0.217, w=0.547, h=0.626
    // btn-default (1183x412): [321, 106, 670, 200] -> x=0.271, y=0.257, w=0.566, h=0.485
    const bool laNutLuu = texture.id != 0 && texture.width == 1407;
    const Rectangle vungChu = laNutLuu
        ? Rectangle{ khung.x + khung.width * 0.188f, khung.y + khung.height * 0.18f,
                     khung.width * 0.547f, khung.height * 0.64f }
        : Rectangle{ khung.x + khung.width * 0.271f, khung.y + khung.height * 0.20f,
                     khung.width * 0.566f, khung.height * 0.60f };

    const float coMongMuon = std::clamp(vungChu.height * 0.94f, 24.0f, std::max(24.0f, 31.0f));
    const float co = Ui::coChuVuaKhung(fontTieuDe, text, coMongMuon,
        std::max(1.0f, vungChu.width - 4.0f), 18.0f);
    Ui::veChuVien(fontTieuDe, text,
        vungChu.x + (vungChu.width - Ui::rongChu(fontTieuDe, text, co)) * 0.5f,
        vungChu.y + (vungChu.height - co) * 0.44f, co, Color{ 20, 19, 18, 255 },
        Color{ 250, 248, 235, 235 }, 1.5f);
    return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}
}

ManHinhCaiDat::ManHinhCaiDat(const TaiNguyenGame& taiNguyen) : taiNguyen_(taiNguyen) {}

void ManHinhCaiDat::dongBo(const CaiDatGame& caiDat)
{
    nhac_.giaTri = caiDat.amLuongNhac;
    hieuUng_.giaTri = caiDat.amLuongHieuUng;
    nhac_.dangFocus = true;
    hieuUng_.dangFocus = false;
    mucChon_ = 0;
}

TuongTacCaiDat ManHinhCaiDat::capNhatVaVe(Font font, const BanDich& dich, CaiDatGame& caiDat)
{
    TuongTacCaiDat kq;
    Ui::veNenPhuKin(taiNguyen_.nenGiaoDien(), Color{ 5, 5, 8, 118 });

    const bool hep = GetScreenWidth() < 900;
    const Rectangle khungQuayLai = NutQuayLai::boCuc(GetScreenWidth(), GetScreenHeight());
    const float rong = std::min(1120.0f, GetScreenWidth() - (hep ? 16.0f : 36.0f));
    const float panelY = hep ? 10.0f : 34.0f;
    const Rectangle panel{ (GetScreenWidth() - rong) * 0.5f, panelY, rong,
        khungQuayLai.y - panelY - 10.0f };
    DrawRectangleRec({ panel.x + 8.0f, panel.y + 10.0f, panel.width, panel.height }, Color{ 0, 0, 0, 115 });
    if (!Ui::veKhung9(taiNguyen_.tamBeTongConcept(), panel, WHITE, 0.105f))
        DrawRectangleRec(panel, Color{ 45, 46, 48, 248 });
    const Font fontTieuDe = taiNguyen_.fontTieuDe();
    const char* tieuDe = dich.lay(KhoaChu::TieuDeCaiDat);
    const float coTieuDe = Ui::coChuVuaKhung(fontTieuDe, tieuDe, hep ? 31.0f : 43.0f,
        panel.width - 40.0f, 24.0f);
    Ui::veChuVien(fontTieuDe, tieuDe,
        panel.x + (panel.width - Ui::rongChu(fontTieuDe, tieuDe, coTieuDe)) * 0.5f,
        panel.y + (hep ? 14.0f : 18.0f), coTieuDe, Color{ 248, 244, 225, 255 }, BLACK, 2.0f);

    if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) mucChon_ = (mucChon_ + SoMuc - 1) % SoMuc;
    if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S) || IsKeyPressed(KEY_TAB)) mucChon_ = (mucChon_ + 1) % SoMuc;
    const bool trai = IsKeyPressed(KEY_LEFT) || IsKeyPressedRepeat(KEY_LEFT);
    const bool phai = IsKeyPressed(KEY_RIGHT) || IsKeyPressedRepeat(KEY_RIGHT);
    const bool kichHoat = IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER);

    const float x = panel.x + (hep ? 18.0f : 30.0f);
    const float rongDieuKhien = hep ? panel.width - 36.0f : panel.width * 0.60f;
    const float y0 = panel.y + (hep ? 60.0f : 78.0f);
    const float nutY = panel.y + panel.height - (hep ? 56.0f : 66.0f);
    const float buocY = std::clamp((nutY - y0 - 6.0f) / 8, 26.0f, hep ? 51.0f : 57.0f);
    const Rectangle hangNhac{ x, y0, rongDieuKhien, buocY - 5.0f };
    const Rectangle hangHieuUng{ x, y0 + buocY, rongDieuKhien, buocY - 5.0f };
    veLopAnh(taiNguyen_.nhanAmThanhConcept(), hangNhac);
    veLopAnh(taiNguyen_.nhanAmThanhConcept(), hangHieuUng, Color{ 235, 235, 235, 250 });

    // Layout: label | slider | value | toggle (zero overlaps, labels >= 20px at 1280)
    const float nhanRong = hep ? 86.0f : 124.0f;
    const float toggleRong = hep ? 62.0f : 80.0f;
    const float toggleCao = std::min(hangNhac.height, hep ? 36.0f : 42.0f);
    const float sliderX = x + nhanRong + (hep ? 8.0f : 16.0f);
    const float phanTramRong = hep ? 48.0f : 66.0f;
    const float sliderRong = std::max(60.0f, (x + rongDieuKhien - toggleRong - (hep ? 10.0f : 18.0f)) - sliderX - phanTramRong);

    const Rectangle rayNhac{ sliderX, y0 + (hangNhac.height - 12.0f) * 0.5f, sliderRong, 12.0f };
    const Rectangle rayHieuUng{ sliderX, y0 + buocY + (hangHieuUng.height - 12.0f) * 0.5f, sliderRong, 12.0f };

    const float coChuNhan = hep ? 16.0f : 21.0f;
    Ui::veChuVien(font, dich.lay(KhoaChu::AmNhac), x + 16.0f, y0 + (hangNhac.height - coChuNhan) * 0.46f,
        coChuNhan, Ui::TrangKem, Ui::DenBong, 1.5f);
    Ui::veChuVien(font, dich.lay(KhoaChu::HieuUng), x + 16.0f, y0 + buocY + (hangHieuUng.height - coChuNhan) * 0.46f,
        coChuNhan, Ui::TrangKem, Ui::DenBong, 1.5f);
    nhac_.dangFocus = mucChon_ == 0;
    hieuUng_.dangFocus = mucChon_ == 1;
    const auto kqNhac = ThanhTruotAmLuong::capNhat(rayNhac, nhac_, mucChon_ == 0);
    const auto kqHieuUng = ThanhTruotAmLuong::capNhat(rayHieuUng, hieuUng_, mucChon_ == 1);
    if (nhac_.dangKeo) mucChon_ = 0;
    if (hieuUng_.dangKeo) mucChon_ = 1;
    if (kqNhac.daThayDoi || kqHieuUng.daThayDoi)
    {
        caiDat.amLuongNhac = nhac_.giaTri;
        caiDat.amLuongHieuUng = hieuUng_.giaTri;
        kq.daThayDoi = true;
    }
    if (kqHieuUng.vuaKeoXong || (kqHieuUng.daThayDoi && !hieuUng_.dangKeo)) kq.xemTruocHieuUng = true;

    const Rectangle batNhac{ x + rongDieuKhien - toggleRong, y0 + (hangNhac.height - toggleCao) * 0.5f, toggleRong, toggleCao };
    const Rectangle batHieuUng{ x + rongDieuKhien - toggleRong, y0 + buocY + (hangHieuUng.height - toggleCao) * 0.5f, toggleRong, toggleCao };
    auto veCongTac = [&](Rectangle r, bool& bat, int muc)
    {
        const bool hover = CheckCollisionPointRec(GetMousePosition(), r);
        if (taiNguyen_.congTacConcept().id != 0)
            DrawTexturePro(taiNguyen_.congTacConcept(),
                { 0, 0, static_cast<float>(taiNguyen_.congTacConcept().width),
                    static_cast<float>(taiNguyen_.congTacConcept().height) }, r, {}, 0.0f,
                bat ? WHITE : Color{ 170, 170, 170, 245 });
        else DrawRectangleRec(r, Color{ 30, 31, 34, 245 });
        if (hover || mucChon_ == muc)
            DrawLineEx({ r.x + 8.0f, r.y + r.height - 2.0f },
                { r.x + r.width - 8.0f, r.y + r.height }, 3.0f,
                mucChon_ == muc ? Ui::VangHoPhach : Ui::XanhNgoc);
        const char* nhan = dich.lay(bat ? KhoaChu::Bat : KhoaChu::Tat);
        const float co = Ui::coChuVuaKhung(fontTieuDe, nhan, hep ? 15.0f : 18.0f, r.width - 16.0f, 11.0f);
        Ui::veChuVien(fontTieuDe, nhan, r.x + (r.width - Ui::rongChu(fontTieuDe, nhan, co)) * 0.5f,
            r.y + (r.height - co) * 0.46f, co, Ui::TrangKem, Ui::DenBong, 2.0f);
        const bool bam = hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
        if (bam || (kichHoat && mucChon_ == muc))
        {
            bat = !bat;
            kq.daThayDoi = true;
            if (muc == 1 && bat) kq.xemTruocHieuUng = true;
        }
    };
    veCongTac(batNhac, caiDat.batNhac, 0);
    veCongTac(batHieuUng, caiDat.batHieuUng, 1);

    const Rectangle hang{ x, 0, rongDieuKhien, std::min(48.0f, buocY - 3.0f) };
    Rectangle rNgonNgu = hang; rNgonNgu.y = y0 + buocY * 2;
    Rectangle rSkin = hang; rSkin.y = y0 + buocY * 3;
    Rectangle rLat = hang; rLat.y = y0 + buocY * 4;
    Rectangle rThoiGian = hang; rThoiGian.y = y0 + buocY * 5;
    Rectangle rMucDo = hang; rMucDo.y = y0 + buocY * 6;
    Rectangle rTapTrung = hang; rTapTrung.y = y0 + buocY * 7;

    std::string ngonNgu = dich.lay(caiDat.ngonNgu == NgonNgu::TiengViet ? KhoaChu::TiengViet : KhoaChu::English);
    int doiNgonNgu = veNutGiaTri(taiNguyen_, font, rNgonNgu, dich.lay(KhoaChu::NgonNgu), ngonNgu.c_str(), mucChon_ == 2, hep);
    int doiSkin = veNutGiaTri(taiNguyen_, font, rSkin, dich.lay(KhoaChu::SkinBanCo), dich.lay(tenSkin(caiDat.skin)), mucChon_ == 3, hep);
    int doiLat = veNutGiaTri(taiNguyen_, font, rLat, dich.lay(KhoaChu::LatBanCo),
        dich.lay(caiDat.latBanCo ? KhoaChu::Bat : KhoaChu::Tat), mucChon_ == 4, hep);
    char thoiGian[24]{};
    int doiThoiGian = veNutGiaTri(taiNguyen_, font, rThoiGian, dich.lay(KhoaChu::ThoiGianMoiBen),
        tenThoiGian(dich, caiDat.giayMoiBen, thoiGian, sizeof(thoiGian)), mucChon_ == 5, hep);
    int doiMucDo = veNutGiaTri(taiNguyen_, font, rMucDo, dich.lay(KhoaChu::MucDoMay),
        dich.lay(khoaMucDo(caiDat.mucDoMay)), mucChon_ == 6, hep);
    const int doiTapTrung = veNutGiaTri(taiNguyen_, font, rTapTrung, dich.lay(KhoaChu::TapTrung),
        dich.lay(caiDat.tapTrung ? KhoaChu::Bat : KhoaChu::Tat), mucChon_ == 7, hep);
    if (doiTapTrung || (mucChon_ == 7 && (kichHoat || trai || phai)) || IsKeyPressed(KEY_F3))
    {
        caiDat.tapTrung = !caiDat.tapTrung;
        kq.daThayDoi = true;
    }

    if (doiNgonNgu != 0 || (mucChon_ == 2 && (kichHoat || trai || phai)))
    { caiDat.ngonNgu = caiDat.ngonNgu == NgonNgu::TiengViet ? NgonNgu::English : NgonNgu::TiengViet; kq.daThayDoi = true; }
    if (doiSkin != 0 || (mucChon_ == 3 && (kichHoat || trai || phai)))
    {
        const int huong = doiSkin != 0 ? doiSkin : (trai ? -1 : 1);
        caiDat.skin = xoayGiaTri(caiDat.skin, static_cast<int>(SkinBanCo::SoLuong), huong);
        kq.daThayDoi = true;
    }
    if (doiLat != 0 || (mucChon_ == 4 && (kichHoat || trai || phai)))
    { caiDat.latBanCo = !caiDat.latBanCo; kq.daThayDoi = true; }
    if (doiThoiGian != 0 || (mucChon_ == 5 && (kichHoat || trai || phai)))
    {
        const int huong = doiThoiGian != 0 ? doiThoiGian : (trai ? -1 : 1);
        int i = chiSoThoiGian(caiDat.giayMoiBen) + huong;
        i = (i + static_cast<int>(CacMocThoiGian.size())) % static_cast<int>(CacMocThoiGian.size());
        caiDat.giayMoiBen = CacMocThoiGian[static_cast<std::size_t>(i)];
        kq.daThayDoi = true;
    }
    if (doiMucDo != 0 || (mucChon_ == 6 && (kichHoat || trai || phai)))
    {
        const int huong = doiMucDo != 0 ? doiMucDo : (trai ? -1 : 1);
        caiDat.mucDoMay = xoayGiaTri(caiDat.mucDoMay, 3, huong);
        kq.daThayDoi = true;
    }

    const Rectangle nutMacDinh{ x, nutY, (rongDieuKhien - 12) * 0.5f, hep ? 44.0f : 52.0f };
    const Rectangle nutApDung{ nutMacDinh.x + nutMacDinh.width + 12, nutY, nutMacDinh.width, nutMacDinh.height };
    bool macDinh = veNutAnh(fontTieuDe, taiNguyen_.nutMacDinhConcept(), nutMacDinh,
        dich.lay(KhoaChu::MacDinh), mucChon_ == 8, Color{ 232, 156, 35, 255 });
    bool apDung = veNutAnh(fontTieuDe, taiNguyen_.nutLuuConcept(), nutApDung,
        dich.lay(KhoaChu::ApDung), mucChon_ == 9, Color{ 154, 202, 27, 255 });
    if (kichHoat) { macDinh = macDinh || mucChon_ == 8; apDung = apDung || mucChon_ == 9; }
    if (macDinh)
    {
        const NgonNgu hienTai = caiDat.ngonNgu;
        caiDat.macDinh();
        caiDat.ngonNgu = hienTai;
        dongBo(caiDat);
        kq.daThayDoi = true;
        kq.xemTruocHieuUng = true;
    }
    if (apDung) kq.apDung = true;

    ThanhTruotAmLuong::ve(rayNhac, nhac_, font, Color{ 154, 202, 27, 255 });
    ThanhTruotAmLuong::ve(rayHieuUng, hieuUng_, font, xanhNgoc());
    constexpr float tyLeBan = (1792.0f * 0.89f) / (2400.0f * 0.82f); // ~0.8105f
    if (!hep)
    {
        const float caoXemTruoc = panel.height - 150.0f;
        const float rongXemTruoc = std::min(caoXemTruoc * tyLeBan, panel.width * 0.33f);
        const float caoThat = rongXemTruoc / tyLeBan;
        const Rectangle xemTruoc{ panel.x + panel.width - rongXemTruoc - 26.0f,
            panel.y + 88.0f + (caoXemTruoc - caoThat) * 0.5f,
            rongXemTruoc, caoThat };
        veXemTruoc(taiNguyen_, caiDat, xemTruoc);
    }
    else
    {
        const float xemTruocY = rTapTrung.y + rTapTrung.height + 12.0f;
        const float caoXemTruoc = std::min(220.0f, nutY - xemTruocY - 10.0f);
        if (caoXemTruoc >= 130.0f)
        {
            const float rongXemTruoc = caoXemTruoc * tyLeBan;
            const Rectangle xemTruoc{ panel.x + (panel.width - rongXemTruoc) * 0.5f,
                xemTruocY, rongXemTruoc, caoXemTruoc };
            veXemTruoc(taiNguyen_, caiDat, xemTruoc);
        }
    }

    const bool quayLai = NutQuayLai::ve(taiNguyen_.muiTenQuayLai(), font, dich);
    if (quayLai || IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_BACKSPACE)) kq.quayLai = true;
    return kq;
}
