#include "ManHinhVanDau.h"
#include "GiaoDienGraffiti.h"

#include "BoCucVanDau.h"
#include "QuanCo.h"
#include "UiDungChung.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <string>

namespace
{
Color mauPhe(Phe phe) { return phe == Phe::Do ? Color{ 238, 49, 49, 255 } : Color{ 18, 202, 193, 255 }; }

const char* tenQuanUi(LoaiQuan loai, NgonNgu ngonNgu)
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
    return "Quân";
}

void veTexture(Texture2D texture, Rectangle nguon, Rectangle dich)
{
    DrawTexturePro(texture, nguon, dich, {}, 0, WHITE);
}

float coChuVuaKhungChinhXac(Font font, const char* text, Rectangle khung, float coMongMuon, float vien)
{
    const float dem = vien + 0.5f;
    const float rongTrong = std::max(1.0f, khung.width - dem * 2.0f);
    const float caoTrong = std::max(1.0f, khung.height - dem * 2.0f);
    const Vector2 doChu = MeasureTextEx(font, text, coMongMuon, coMongMuon * 0.035f);
    const float tyLeRong = rongTrong / std::max(1.0f, doChu.x);
    const float tyLeCao = caoTrong / std::max(1.0f, doChu.y);
    return std::max(1.0f, coMongMuon * std::min({ 1.0f, tyLeRong, tyLeCao }));
}

void veNhanTrongKhung(Font font, const char* text, Rectangle khung, float coMongMuon,
    Color mau, Color vien = BLACK, float doDayVien = 1.5f)
{
    const float co = coChuVuaKhungChinhXac(font, text, khung, coMongMuon, doDayVien);
    const Vector2 doChu = MeasureTextEx(font, text, co, co * 0.035f);
    const float x = khung.x + (khung.width - doChu.x) * 0.5f;
    const float y = khung.y + (khung.height - doChu.y) * 0.5f;
    BeginScissorMode(static_cast<int>(std::floor(khung.x)), static_cast<int>(std::floor(khung.y)),
        std::max(1, static_cast<int>(std::ceil(khung.width))),
        std::max(1, static_cast<int>(std::ceil(khung.height))));
    Ui::veChuVien(font, text, x, y, co, mau, vien, doDayVien);
    EndScissorMode();
}

const char* tenNguoi(const BoDieuKhienVan& van, Phe phe)
{
    return phe == Phe::Do ? van.tenDo().c_str() : van.tenXanh().c_str();
}

std::string noiDungThongBao(const BoDieuKhienVan& van, const BanDich& d)
{
    const ThongBaoVan& tb = van.thongBaoVan();
    char text[256]{};
    switch (tb.loai)
    {
    case LoaiThongBao::Khong: return {};
    case LoaiThongBao::ChonQuan:
        std::snprintf(text, sizeof(text), d.lay(KhoaChu::ThongBaoChonQuan),
            tenNguoi(van, tb.phe), tenQuanUi(tb.quan, d.ngonNgu())); break;
    case LoaiThongBao::NuocKhongHopLe:
        std::snprintf(text, sizeof(text), d.lay(KhoaChu::ThongBaoNuocKhongHopLe), tenNguoi(van, tb.phe)); break;
    case LoaiThongBao::AnQuan:
        std::snprintf(text, sizeof(text), d.lay(KhoaChu::ThongBaoAnQuan), tenNguoi(van, tb.phe),
            tenQuanUi(tb.quan, d.ngonNgu()), tenQuanUi(tb.quanBiAn, d.ngonNgu())); break;
    case LoaiThongBao::Chieu:
        std::snprintf(text, sizeof(text), d.lay(KhoaChu::ThongBaoChieu), tenNguoi(van, tb.phe)); break;
    case LoaiThongBao::DeNghiHoa:
        std::snprintf(text, sizeof(text), d.lay(KhoaChu::ThongBaoDeNghiHoa), tenNguoi(van, tb.phe)); break;
    case LoaiThongBao::TuChoiHoa:
        std::snprintf(text, sizeof(text), d.lay(KhoaChu::ThongBaoTuChoiHoa), tenNguoi(van, tb.phe)); break;
    case LoaiThongBao::ChapNhanHoa:
        std::snprintf(text, sizeof(text), d.lay(KhoaChu::ThongBaoChapNhanHoa), tenNguoi(van, tb.phe)); break;
    case LoaiThongBao::XinThua:
        std::snprintf(text, sizeof(text), d.lay(KhoaChu::ThongBaoXinThua), tenNguoi(van, tb.phe)); break;
    case LoaiThongBao::HoanTac:
        std::snprintf(text, sizeof(text), d.lay(KhoaChu::ThongBaoHoanTac), tenNguoi(van, tb.phe)); break;
    case LoaiThongBao::LamLai:
        std::snprintf(text, sizeof(text), d.lay(KhoaChu::ThongBaoLamLai), tenNguoi(van, tb.phe)); break;
    case LoaiThongBao::DaLuu: return d.lay(KhoaChu::ThongBaoDaLuu);
    case LoaiThongBao::LoiLuu: return d.lay(KhoaChu::ThongBaoLoiLuu);
    case LoaiThongBao::HetGio:
        std::snprintf(text, sizeof(text), d.lay(KhoaChu::ThongBaoHetGio), tenNguoi(van, tb.phe)); break;
    }
    return text;
}

}

ManHinhVanDau::ManHinhVanDau(const TaiNguyenGame& taiNguyen) : taiNguyen_(taiNguyen), renderer_(taiNguyen) {}

void ManHinhVanDau::datSkinBanCo(SkinBanCo skin, bool latBanCo)
{
    renderer_.datSkinBanCo(skin, latBanCo);
}

void ManHinhVanDau::veBangNguoiChoi(const BoDieuKhienVan& van, Font font, const BanDich& d) const
{
    (void)d;
    const int w = GetScreenWidth(), h = GetScreenHeight();
    const Rectangle doPanel = BoCucVanDau::bangNguoiChoiDo(w, h);
    const Rectangle xanhPanel = BoCucVanDau::bangNguoiChoiXanh(w, h);
    auto vePanel = [&](Rectangle panel, Phe phe, const Texture2D& avatar, const char* ten, float giay)
    {
        const Color mau = mauPhe(phe);
        const bool dangLuot = !van.daKetThuc() && van.luot() == phe;
        const Texture2D& plate = taiNguyen_.khungNguoiChoiConcept();
        if (dangLuot)
        {
            const float nhip = 0.5f + 0.5f * std::sin(static_cast<float>(GetTime()) * 4.5f);
            DrawRectangle(static_cast<int>(panel.x - 7), static_cast<int>(panel.y - 6),
                static_cast<int>(panel.width + 14), static_cast<int>(panel.height + 12), Fade(mau, 0.18f + nhip * 0.12f));
            DrawRectangleLinesEx({ panel.x - 8, panel.y - 7, panel.width + 16, panel.height + 14 },
                3.0f + nhip * 3.0f, Fade(mau, 0.72f + nhip * 0.28f));
            DrawLineEx({ panel.x - 5, panel.y - 4 }, { panel.x + panel.width + 4, panel.y - 1 }, 5.0f + nhip * 2.0f, mau);
            DrawLineEx({ panel.x - 3, panel.y + panel.height + 3 },
                { panel.x + panel.width + 5, panel.y + panel.height }, 5.0f + nhip * 2.0f, mau);
        }
        if (plate.id != 0)
            DrawTexturePro(plate, { 0, 0, static_cast<float>(plate.width), static_cast<float>(plate.height) },
                panel, {}, 0.0f, phe == Phe::Do ? WHITE : Color{ 180, 255, 247, 255 });
        else
            DrawRectangle(static_cast<int>(panel.x), static_cast<int>(panel.y),
                static_cast<int>(panel.width), static_cast<int>(panel.height), Color{ 15, 17, 20, 248 });
        const Rectangle khungAvatar{ panel.x + panel.width * (76.0f / 752.0f),
            panel.y + panel.height * (79.0f / 420.0f), panel.width * (278.0f / 752.0f),
            panel.height * (259.0f / 420.0f) };
        if (avatar.id != 0)
            DrawTexturePro(avatar, { 0, 0, static_cast<float>(avatar.width), static_cast<float>(avatar.height) },
                khungAvatar, {}, 0.0f, WHITE);
        DrawRectangleLinesEx(khungAvatar, dangLuot ? 3.0f : 2.0f, mau);

        const Rectangle thongTin{ panel.x + panel.width * (370.0f / 752.0f),
            panel.y + panel.height * (101.0f / 420.0f), panel.width * (304.0f / 752.0f),
            panel.height * (94.0f / 420.0f) };
        const Rectangle vungTen{ thongTin.x + 5.0f, thongTin.y,
            std::max(1.0f, thongTin.width - 5.0f), thongTin.height };
        const Rectangle vungDongHo{ panel.x + panel.width * (408.0f / 752.0f),
            panel.y + panel.height * (221.0f / 420.0f), panel.width * (202.0f / 752.0f),
            panel.height * (104.0f / 420.0f) };
        const Font fontTieuDe = taiNguyen_.fontTieuDe();
        DrawRectangleRec({ thongTin.x, thongTin.y + 2.0f, 3.0f,
            std::max(1.0f, thongTin.height - 4.0f) }, mau);
        veNhanTrongKhung(fontTieuDe, ten, vungTen, std::min(21.0f, panel.height * 0.17f),
            RAYWHITE, BLACK, 1.0f);
        char dongHo[16]{};
        std::snprintf(dongHo, sizeof(dongHo), "%02d:%02d", std::max(0, static_cast<int>(giay)) / 60,
            std::max(0, static_cast<int>(giay)) % 60);
        veNhanTrongKhung(font, dongHo, vungDongHo, std::min(36.0f, panel.height * 0.28f),
            dangLuot ? Color{ 251, 247, 219, 255 } : Color{ 199, 202, 201, 255 }, BLACK, 2.0f);
    };
    vePanel(doPanel, Phe::Do, taiNguyen_.avatarDo(), van.tenDo().c_str(), van.thoiGianDo());
    vePanel(xanhPanel, Phe::Xanh, taiNguyen_.avatarXanh(), van.tenXanh().c_str(), van.thoiGianXanh());
}

bool ManHinhVanDau::veNutAnh(Font font, const char* nhan, Rectangle nguon, Rectangle dich, Color mauChu) const
{
    const bool hover = CheckCollisionPointRec(GetMousePosition(), dich);
    veTexture(taiNguyen_.thanhPhanVanDau(), nguon, dich);
    if (hover) DrawRectangleRounded(dich, 0.12f, 7, Color{ 255, 255, 255, 26 });
    const Rectangle nenChu{ dich.x + dich.width * 0.30f, dich.y + dich.height * 0.13f,
        dich.width * 0.64f, dich.height * 0.74f };
    float co = std::clamp(dich.height * 0.24f, 13.0f, 25.0f);
    const float rongNhan = Ui::rongChu(font, nhan, co);
    if (rongNhan > nenChu.width - 8.0f) co *= (nenChu.width - 8.0f) / rongNhan;
    co = std::max(co, 10.0f);
    Ui::veChu(font, nhan, nenChu.x + (nenChu.width - Ui::rongChu(font, nhan, co)) * 0.5f,
        nenChu.y + (nenChu.height - co) * 0.44f, co, mauChu);
    return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

bool ManHinhVanDau::veNutTexture(Font font, const Texture2D& texture, const char* nhan,
    Rectangle dich, Color mauChu, bool latNgang, Color mauAnh) const
{
    const bool hover = CheckCollisionPointRec(GetMousePosition(), dich);
    if (texture.id == 0) return Ui::veNut(font, dich, nhan, false, Color{ 232, 156, 35, 255 });
    DrawTexturePro(texture, { latNgang ? static_cast<float>(texture.width) : 0.0f, 0,
        latNgang ? -static_cast<float>(texture.width) : static_cast<float>(texture.width),
        static_cast<float>(texture.height) }, dich, {}, 0.0f, mauAnh);
    if (hover)
    {
        DrawLineEx({ dich.x + 5, dich.y + 1 }, { dich.x + dich.width - 8, dich.y - 1 },
            4.0f, Color{ 255, 238, 135, 245 });
        DrawLineEx({ dich.x + 10, dich.y + dich.height + 1 },
            { dich.x + dich.width - 5, dich.y + dich.height - 2 }, 4.0f, Color{ 255, 238, 135, 245 });
    }
    Rectangle vungChu{ dich.x + dich.width * 0.30f, dich.y + dich.height * 0.1f,
        dich.width * 0.64f, dich.height * 0.8f };
    if (texture.id == taiNguyen_.nutXinThuaConcept().id)
        vungChu = { dich.x + dich.width * (330.0f / 1057.0f), dich.y + dich.height * (112.0f / 424.0f),
            dich.width * (635.0f / 1057.0f), dich.height * (230.0f / 424.0f) };
    else if (texture.id == taiNguyen_.nutCauHoaConcept().id)
        vungChu = { dich.x + dich.width * (398.0f / 1118.0f), dich.y + dich.height * (114.0f / 492.0f),
            dich.width * (620.0f / 1118.0f), dich.height * (270.0f / 492.0f) };
    else if (texture.id != 0 && texture.id == taiNguyen_.nutLamLaiConcept().id)
        vungChu = { dich.x + dich.width * (124.0f / 1125.0f), dich.y + dich.height * (76.0f / 440.0f),
            dich.width * (620.0f / 1125.0f), dich.height * (235.0f / 440.0f) };
    else if (texture.id != 0 && texture.id == taiNguyen_.nutGoiYConcept().id)
        vungChu = { dich.x + dich.width * (381.0f / 1125.0f), dich.y + dich.height * (76.0f / 440.0f),
            dich.width * (620.0f / 1125.0f), dich.height * (235.0f / 440.0f) };
    else if (texture.id == taiNguyen_.nutHoanNuocConcept().id && latNgang)
        vungChu = { dich.x + dich.width * (124.0f / 1125.0f), dich.y + dich.height * (76.0f / 440.0f),
            dich.width * (620.0f / 1125.0f), dich.height * (235.0f / 440.0f) };
    else if (texture.id == taiNguyen_.nutHoanNuocConcept().id)
        vungChu = { dich.x + dich.width * (381.0f / 1125.0f), dich.y + dich.height * (76.0f / 440.0f),
            dich.width * (620.0f / 1125.0f), dich.height * (235.0f / 440.0f) };
    else if (texture.id == taiNguyen_.nutLuuConcept().id)
        vungChu = { dich.x + dich.width * (264.0f / 1407.0f), dich.y + dich.height * (88.0f / 406.0f),
            dich.width * (770.0f / 1407.0f), dich.height * (254.0f / 406.0f) };
    else if (texture.id == taiNguyen_.nutLichSuConcept().id)
        vungChu = { dich.x + dich.width * (858.0f / 2472.0f), dich.y + dich.height * (116.0f / 848.0f),
            dich.width * (1315.0f / 2472.0f), dich.height * (556.0f / 848.0f) };
    else if (texture.id == taiNguyen_.nutMenuGuide().id || texture.id == taiNguyen_.nutMenuSetting().id)
        vungChu = { dich.x + dich.width * 0.33f, dich.y + dich.height * 0.14f,
            dich.width * 0.63f, dich.height * 0.72f };
    else if (texture.id == taiNguyen_.nutMenuExit().id)
        vungChu = { dich.x + dich.width * (770.0f / 1921.0f), dich.y + dich.height * (90.0f / 613.0f),
            dich.width * (1080.0f / 1921.0f), dich.height * (430.0f / 613.0f) };
    else if (texture.id == taiNguyen_.congTacConcept().id)
    {
        vungChu = { dich.x + dich.width * (145.0f / 766.0f), dich.y + dich.height * (112.0f / 403.0f),
            dich.width * (475.0f / 766.0f), dich.height * (178.0f / 403.0f) };
        const Vector2 bongDen{ dich.x + dich.width * 0.18f, dich.y + dich.height * 0.43f };
        const float banKinh = std::max(4.0f, dich.height * 0.115f);
        DrawCircleV(bongDen, banKinh, Color{ 249, 209, 63, 255 });
        DrawRectangleRec({ bongDen.x - banKinh * 0.42f, bongDen.y + banKinh * 0.72f,
            banKinh * 0.84f, banKinh * 0.65f }, Color{ 25, 25, 26, 255 });
        for (int i = -1; i <= 1; ++i)
            DrawLineEx({ bongDen.x + i * banKinh * 0.82f, bongDen.y - banKinh * 1.55f },
                { bongDen.x + i * banKinh * 0.55f, bongDen.y - banKinh * 1.13f }, 2.0f,
                Color{ 249, 209, 63, 255 });
    }
    const Rectangle vungChuAnToan{ vungChu.x + 3.0f, vungChu.y + 2.0f,
        std::max(1.0f, vungChu.width - 6.0f), std::max(1.0f, vungChu.height - 4.0f) };
    veNhanTrongKhung(font, nhan, vungChuAnToan, std::min(24.0f, vungChu.height * 0.68f),
        mauChu, BLACK, 1.8f);
    return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

TuongTacVanDau ManHinhVanDau::veModal(const BoDieuKhienVan& van, Font font, const BanDich& d)
{
    TuongTacVanDau tt;
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Color{ 0, 0, 0, 178 });
    const float rongHop = std::min(510.0f, GetScreenWidth() - 24.0f);
    const Rectangle hop{ (GetScreenWidth() - rongHop) * 0.5f, GetScreenHeight() * 0.5f - 120, rongHop, 240 };
    if (!Ui::veKhung9(taiNguyen_.tamBeTongConcept(), hop, WHITE, 0.11f))
        DrawRectangle(static_cast<int>(hop.x), static_cast<int>(hop.y),
            static_cast<int>(hop.width), static_cast<int>(hop.height), Color{ 25, 26, 28, 250 });
    Ui::veBangKeo(taiNguyen_.bangKeoConcept(),
        { hop.x + hop.width * 0.30f, hop.y - 8.0f, hop.width * 0.40f, 36.0f }, WHITE, -1.5f);
    std::string noiDung = d.lay(KhoaChu::XacNhanXinThua);
    if (modal_ == Modal::CauHoa)
    {
        char text[192]{};
        const Phe phe = van.pheDangDeNghiHoa().value_or(van.luot());
        std::snprintf(text, sizeof(text), d.lay(KhoaChu::DeNghiHoaTu), tenNguoi(van, phe));
        noiDung = text;
    }
    const float coNoiDung = Ui::coChuVuaKhung(font, noiDung.c_str(), 25.0f, hop.width - 40.0f, 17.0f);
    const Phe pheNoiDung = modal_ == Modal::XinThua ? van.luot() : van.pheDangDeNghiHoa().value_or(van.luot());
    Ui::veChuVien(font, noiDung.c_str(), hop.x + (hop.width - Ui::rongChu(font, noiDung.c_str(), coNoiDung)) * 0.5f,
        hop.y + 58, coNoiDung, mauPhe(pheNoiDung), BLACK, 2.0f);
    const float rongNut = (hop.width - 70.0f) * 0.5f;
    if (veNutTexture(taiNguyen_.fontTieuDe(), taiNguyen_.nutLuuConcept(), d.lay(KhoaChu::ChapNhan),
        { hop.x + 25, hop.y + 145, rongNut, 58 }, Color{ 18, 19, 20, 255 }))
    {
        tt.xinThua = modal_ == Modal::XinThua;
        tt.chapNhanHoa = modal_ == Modal::CauHoa;
        modal_ = Modal::Khong;
    }
    if (veNutTexture(taiNguyen_.fontTieuDe(), taiNguyen_.nutMacDinhConcept(), d.lay(KhoaChu::TuChoi),
        { hop.x + 45 + rongNut, hop.y + 145, rongNut, 58 }, Color{ 18, 19, 20, 255 }))
        modal_ = Modal::Khong;
    if (IsKeyPressed(KEY_ESCAPE)) modal_ = Modal::Khong;
    return tt;
}

TuongTacVanDau ManHinhVanDau::ve(const BoDieuKhienVan& van, Font font, Font fontQuan,
    const BanDich& d, bool hienLichSu, bool khoaTuongTac)
{
    BoCucVanDau::datLichSu(hienLichSu);
    hieuUng_.capNhat(GetFrameTime());
    const ThongBaoVan& thongBao = van.thongBaoVan();
    if (thongBao.theHe != theHeThongBao_)
    {
        theHeThongBao_ = thongBao.theHe;
        if (thongBao.loai == LoaiThongBao::AnQuan)
            hieuUng_.batDauAnQuan(BoCucVanDau::tamO(renderer_.vungBanCo(), thongBao.viTri), thongBao.phe);
        else if (thongBao.loai == LoaiThongBao::Chieu)
            for (const auto& quan : van.banCo().cacQuan())
                if (quan->phe() == van.luot() && quan->loai() == LoaiQuan::Tuong)
                    hieuUng_.batDauChieu(BoCucVanDau::tamO(renderer_.vungBanCo(), quan->viTri()));
    }
    Camera2D mayAnh{};
    mayAnh.offset = hieuUng_.doRungManHinh();
    mayAnh.zoom = 1.0f;
    BeginMode2D(mayAnh);
    renderer_.ve(van, fontQuan, d, hienNuocDi_);
    hieuUng_.veTrenBanCo();
    EndMode2D();
    TuongTacVanDau tt;
    if (van.daKetThuc()) return tt;
    veBangNguoiChoi(van, font, d);
    const int w = GetScreenWidth(), h = GetScreenHeight();

    const bool khoaNen = modal_ != Modal::Khong || menuPhu_ || khoaTuongTac;
    const Font fontTieuDe = taiNguyen_.fontTieuDe();
    char nhanGoiY[96]{};
    std::snprintf(nhanGoiY, sizeof(nhanGoiY), "%s: %s", d.lay(KhoaChu::GoiY),
        d.lay(hienNuocDi_ ? KhoaChu::Bat : KhoaChu::Tat));
    const Texture2D& anhGoiY = taiNguyen_.nutGoiYConcept().id != 0 ?
        taiNguyen_.nutGoiYConcept() : taiNguyen_.congTacConcept();
    if (!khoaNen && veNutTexture(fontTieuDe, anhGoiY, nhanGoiY,
        BoCucVanDau::nutGoiYNuocDi(w, h), RAYWHITE,
        false, hienNuocDi_ ? WHITE : Color{ 140, 142, 145, 225 }))
        hienNuocDi_ = !hienNuocDi_;
    const bool bamLuu = veNutTexture(fontTieuDe, taiNguyen_.nutLuuConcept(), d.lay(KhoaChu::LuuVan),
        BoCucVanDau::nutLuuVan(w, h), RAYWHITE);
    const bool bamXinThua = veNutTexture(fontTieuDe, taiNguyen_.nutXinThuaConcept(), d.lay(KhoaChu::XinThua),
        BoCucVanDau::nutXinThua(w, h), RAYWHITE);
    const bool bamCauHoa = veNutTexture(fontTieuDe, taiNguyen_.nutCauHoaConcept(), d.lay(KhoaChu::CauHoa),
        BoCucVanDau::nutCauHoa(w, h), RAYWHITE);
    const bool bamHoan = veNutTexture(fontTieuDe, taiNguyen_.nutHoanNuocConcept(), d.lay(KhoaChu::HoanNuoc),
        BoCucVanDau::nutHoanNuoc(w, h), RAYWHITE);
    const bool coAnhLamLai = taiNguyen_.nutLamLaiConcept().id != 0;
    const Texture2D& anhLamLai = coAnhLamLai ? taiNguyen_.nutLamLaiConcept() : taiNguyen_.nutHoanNuocConcept();
    const bool bamLamLai = veNutTexture(fontTieuDe, anhLamLai, d.lay(KhoaChu::LamLai),
        BoCucVanDau::nutLamLai(w, h), RAYWHITE, !coAnhLamLai);
    if (!khoaNen && bamLuu) tt.luuVan = true;
    if (!khoaNen && bamXinThua) modal_ = Modal::XinThua;
    if (!khoaNen && bamCauHoa) modal_ = Modal::CauHoa;
    if (!khoaNen && bamHoan) tt.hoanNuoc = true;
    if (!khoaNen && bamLamLai) tt.lamLai = true;
    if (!khoaNen && veNutTexture(fontTieuDe, taiNguyen_.nutMenuExit(), d.lay(KhoaChu::VeMenuChinh),
        BoCucVanDau::nutVeMenu(w, h), RAYWHITE)) tt.veMenu = true;

    const Rectangle nutMenu = BoCucVanDau::nutMenuPhu(w, h);
    const bool hoverMenu = CheckCollisionPointRec(GetMousePosition(), nutMenu);
    const Texture2D& anhMenu = taiNguyen_.nutMenuPhuConcept().id != 0 ?
        taiNguyen_.nutMenuPhuConcept() : taiNguyen_.nutMenuSetting();
    if (anhMenu.id != 0)
    {
        const bool coAnhMenuMoi = taiNguyen_.nutMenuPhuConcept().id != 0;
        const Rectangle nguonMenu = coAnhMenuMoi ?
            Rectangle{ 0, 0, static_cast<float>(anhMenu.width), static_cast<float>(anhMenu.height) } :
            Rectangle{ anhMenu.width * 0.08f, anhMenu.height * 0.11f,
                anhMenu.width * 0.27f, anhMenu.height * 0.72f };
        DrawTexturePro(anhMenu, nguonMenu, nutMenu, {}, 0.0f,
            hoverMenu ? WHITE : Color{ 235, 235, 229, 255 });
    }
    else
    {
        DrawCircleV({ nutMenu.x + nutMenu.width * 0.5f, nutMenu.y + nutMenu.height * 0.5f },
            nutMenu.height * 0.34f, Color{ 27, 29, 32, 255 });
        DrawCircleLines(static_cast<int>(nutMenu.x + nutMenu.width * 0.5f),
            static_cast<int>(nutMenu.y + nutMenu.height * 0.5f), nutMenu.height * 0.23f, RAYWHITE);
    }
    if (hoverMenu)
        DrawRectangleLinesEx(nutMenu, 3.0f, Color{ 255, 238, 135, 245 });
    if (!khoaNen && hoverMenu && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        menuPhu_ = !menuPhu_;
    if (menuPhu_)
    {
        const float rongPopup = std::min(350.0f, w - 24.0f);
        const float caoNut = 56.0f;
        const float cachNut = 8.0f;
        const float leX = 14.0f;
        const float leY = 14.0f;
        const float caoPopup = leY * 2.0f + 4.0f * caoNut + 3.0f * cachNut;
        const float xPopup = std::clamp(w - rongPopup - 16.0f, 10.0f, std::max(10.0f, w - rongPopup - 10.0f));
        const Rectangle p{ xPopup, 58.0f, rongPopup, caoPopup };
        DrawRectangle(static_cast<int>(p.x + 6), static_cast<int>(p.y + 8),
            static_cast<int>(p.width), static_cast<int>(p.height), Color{ 0, 0, 0, 115 });
        if (!Ui::veKhung9(taiNguyen_.tamBeTongConcept(), p, WHITE, 0.12f))
            DrawRectangleRec(p, Color{ 32, 33, 36, 250 });
        const float rongNut = p.width - leX * 2.0f;
        float yNut = p.y + leY;
        if (veNutTexture(fontTieuDe, taiNguyen_.nutLuuConcept(), d.lay(KhoaChu::LuuVan), { p.x + leX, yNut, rongNut, caoNut }, Color{ 18, 18, 20, 255 })) { tt.luuVan = true; menuPhu_ = false; }
        yNut += caoNut + cachNut;
        if (veNutTexture(fontTieuDe, taiNguyen_.nutLichSuConcept(), d.lay(hienLichSu ? KhoaChu::AnLichSu : KhoaChu::LichSu), { p.x + leX, yNut, rongNut, caoNut }, Color{ 18, 18, 20, 255 })) { tt.doiLichSu = true; menuPhu_ = false; }
        yNut += caoNut + cachNut;
        if (veNutTexture(fontTieuDe, taiNguyen_.nutMenuGuide(), d.lay(KhoaChu::MoHuongDan), { p.x + leX, yNut, rongNut, caoNut }, Color{ 18, 18, 20, 255 })) { tt.moHuongDan = true; menuPhu_ = false; }
        yNut += caoNut + cachNut;
        if (veNutTexture(fontTieuDe, taiNguyen_.nutMenuSetting(), d.lay(KhoaChu::CaiDat), { p.x + leX, yNut, rongNut, caoNut }, Color{ 18, 18, 20, 255 })) { tt.moCaiDat = true; menuPhu_ = false; }
    }

    if (hienLichSu)
    {
        const Rectangle panel=BoCucVanDau::vungLichSu(w,h);
        const float pw=panel.width, ph=panel.height;
        const bool compact=ph<180;
        DrawRectangleRec({panel.x+6,panel.y+8,pw,ph},Color{0,0,0,110});
        // Opaque paper drawn independently: the guide atlas contains baked-in icons.
        DrawRectangleRec(panel, Color{241,232,208,255});
        GiaoDien::veToGiay(panel, Color{241,232,208,255}, false, 0.0f);
        DrawRectangleLinesEx({panel.x+8,panel.y+8,pw-16,ph-16},1,Color{87,75,54,95});
        const Color ink{30,30,31,255};
        DrawRectangleRec({panel.x+12,panel.y+16,pw-24,compact ? 28.0f : 44.0f},ink);
        Ui::veChu(taiNguyen_.fontTieuDe(), d.lay(KhoaChu::LichSu),
            panel.x+24,panel.y+20,compact ? 16.0f : 20.0f,Color{220,245,49,255});
        const auto& lichSu=van.lichSu();
        const int capacity=std::max(1,static_cast<int>((ph-(compact ? 72 : 105))/48));
        const int maxScroll=std::max(0,static_cast<int>(lichSu.size())-capacity);
        if(CheckCollisionPointRec(GetMousePosition(),panel))
            cuonLichSu_+=static_cast<int>(GetMouseWheelMove()*3);
        cuonLichSu_=std::clamp(cuonLichSu_,0,maxScroll);
        const int start=std::max(0,static_cast<int>(lichSu.size())-capacity-cuonLichSu_);
        if(lichSu.empty()) Ui::veChu(font,
            d.ngonNgu()==NgonNgu::TiengViet ? "Chưa có nước đi" : "No moves yet",
            panel.x+24,panel.y+(compact ? 49 : 92),17,ink);
        for(int row=0;row<capacity && start+row<static_cast<int>(lichSu.size());++row)
        {
            const int index=start+row;
            const NuocDi& n=lichSu[index];
            const float y=panel.y+(compact ? 46 : 72)+row*48.0f;
            const Color side=n.phe==Phe::Do ? Color{181,42,43,255} : Color{0,119,118,255};
            const bool latest=index==static_cast<int>(lichSu.size())-1;
            DrawRectangleRec({panel.x+14,y,pw-28,44},latest ?
                Color{227,235,178,255} : (row%2 ? Color{223,213,188,140} : Color{250,245,227,180}));
            DrawRectangleRec({panel.x+14,y,4,44},side);
            char number[16],move[80];
            std::snprintf(number,sizeof(number),"%02d",index+1);
            std::snprintf(move,sizeof(move),"%s  (%d,%d) > (%d,%d)",
                tenQuanUi(n.loaiQuan,d.ngonNgu()),n.tu.hang,n.tu.cot,n.den.hang,n.den.cot);
            Ui::veChu(taiNguyen_.fontNoiDungDam(),number,panel.x+25,y+12,16,side);
            const float size=Ui::coChuVuaKhung(font,move,17,pw-90,12);
            Ui::veChu(font,move,panel.x+68,y+12,size,ink);
        }
        char footer[100];
        std::snprintf(footer,sizeof(footer),d.ngonNgu()==NgonNgu::TiengViet ?
            "%d / %d  -  Cuộn để xem" : "%d / %d  -  Scroll to browse",
            std::min(start+capacity,static_cast<int>(lichSu.size())),static_cast<int>(lichSu.size()));
        Ui::veChu(font,footer,panel.x+22,panel.y+ph-26,14,ink);
    }

    if (modal_ != Modal::Khong)
    {
        const TuongTacVanDau modalTt = veModal(van, font, d);
        tt.xinThua = modalTt.xinThua;
        tt.chapNhanHoa = modalTt.chapNhanHoa;
    }
    const std::string thongBaoText = noiDungThongBao(van, d);
    if (!thongBaoText.empty() && modal_ == Modal::Khong)
    {
        const float rongToiDa = std::max(1.0f, w - 16.0f);
        const Rectangle gioiHanChu{ 0, 0, std::min(rongToiDa - 28.0f, w * 0.64f), 24.0f };
        const float co = coChuVuaKhungChinhXac(font, thongBaoText.c_str(), gioiHanChu,
            w < 700 ? 14.0f : 18.0f, 1.0f);
        const float rongToast = std::min(rongToiDa, Ui::rongChu(font, thongBaoText.c_str(), co) + 28.0f);
        const float caoToast = co + 20.0f;
        float yToast = h - 60.0f;
        if (w < 900)
            yToast = BoCucVanDau::bangNguoiChoiDo(w, h).y - caoToast - 8.0f;
        yToast = std::clamp(yToast, 8.0f, std::max(8.0f, h - caoToast - 8.0f));
        const Rectangle toast{ std::max(8.0f, (w - rongToast) * 0.5f), yToast, rongToast, caoToast };
        Ui::veBangKeo(taiNguyen_.bangKeoConcept(), toast,
            thongBao.phe == Phe::Do ? Color{ 255, 181, 169, 245 } : Color{ 165, 244, 237, 245 }, -1.5f);
        Ui::veChuVien(font, thongBaoText.c_str(), toast.x + 14.0f, toast.y + 9.0f, co,
            Color{ 22, 23, 24, 255 }, Color{ 249, 245, 224, 130 }, 1.0f);
    }
    return tt;
}

bool ManHinhVanDau::oDuoiChuot(Vector2 chuot, ViTri& ketQua) const { return renderer_.oDuoiChuot(chuot, ketQua); }
bool ManHinhVanDau::tuKiemTraPicking() const { return renderer_.tuKiemTraPicking(); }
bool ManHinhVanDau::dangMoModal() const { return modal_ != Modal::Khong || menuPhu_; }
void ManHinhVanDau::moXacNhanXinThua() { modal_ = Modal::XinThua; menuPhu_ = false; }
void ManHinhVanDau::moXacNhanCauHoa() { modal_ = Modal::CauHoa; menuPhu_ = false; }
