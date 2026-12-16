#include "ManHinhVanDau.h"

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

void dinhDangDongHo(char (&gio)[16], const BoDieuKhienVan& van, Phe phe)
{
    const float conLai = phe == Phe::Do ? van.thoiGianDo() : van.thoiGianXanh();
    if (conLai < 0 || (van.thoiGianDo() == 0 && van.thoiGianXanh() == 0))
    {
        std::snprintf(gio, sizeof(gio), "--:--");
        return;
    }
    const int giay = static_cast<int>(std::ceil(conLai));
    std::snprintf(gio, sizeof(gio), "%02d:%02d", giay / 60, giay % 60);
}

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
    if (doDayVien > 0) Ui::veChuVien(font, text, x, y, co, mau, vien, doDayVien);
    else Ui::veChu(font, text, std::round(x), std::round(y), co, mau);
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

void ManHinhVanDau::datTapTrung(bool bat)
{
    renderer_.datTapTrung(bat);
    if (bat)
    {
        menuPhu_ = false;
        hieuUng_ = {};
    }
}

void ManHinhVanDau::veBangNguoiChoi(const BoDieuKhienVan& van) const
{
    const int w = GetScreenWidth(), h = GetScreenHeight();
    const bool tapTrung = renderer_.tapTrung();
    const Rectangle doPanel = tapTrung ? BoCucVanDau::bangTapTrung(w, h, renderer_.latBanCo()) :
        BoCucVanDau::bangNguoiChoiDo(w, h);
    const Rectangle xanhPanel = tapTrung ? BoCucVanDau::bangTapTrung(w, h, !renderer_.latBanCo()) :
        BoCucVanDau::bangNguoiChoiXanh(w, h);
    auto vePanel = [&](Rectangle panel, Phe phe, const Texture2D& avatar, const char* ten)
    {
        const Color mau = mauPhe(phe);
        const bool dangLuot = !van.daKetThuc() && van.luot() == phe;
        const Texture2D& plate = taiNguyen_.khungNguoiChoiConcept();
        if (dangLuot)
        {
            const float nhip = tapTrung ? 0.5f : 0.5f + 0.5f * std::sin(static_cast<float>(GetTime()) * 4.5f);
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
        const float le = 7.0f;
        const Rectangle khung{ panel.x + le, panel.y + panel.height * 0.17f,
            panel.width - le * 2, panel.height * 0.66f };
        const float canh = std::min(khung.height - 6.0f, panel.width * 0.26f);
        DrawRectangleRounded(khung, 0.12f, 6, Ui::MucDen);
        const Rectangle anh{ khung.x + 4, panel.y + (panel.height - canh) / 2, canh, canh };
        if (avatar.id) DrawTexturePro(avatar, Ui::nguonPhuKin(avatar, canh, canh), anh, {}, 0, WHITE);
        DrawRectangleLinesEx(anh, dangLuot ? 3.0f : 1.0f, mau);
        const float x = anh.x + canh + 8;
        const float rong = khung.x + khung.width - x - 4;
        const Font dam = taiNguyen_.fontNoiDungDam();
        const float coTen = tapTrung ?
            Ui::coChuVuaKhung(dam, ten, std::min(20.0f, khung.height * 0.34f), rong, 13.0f) :
            (panel.width < 230 ? 16.0f : 20.0f);
        const std::string tenGon = Ui::catChuVuaKhung(dam, ten, coTen, rong);
        Ui::veChu(dam, tenGon.c_str(), x, khung.y + khung.height * 0.12f, coTen, Ui::TrangKem);
        char dongHo[16]{};
        dinhDangDongHo(dongHo, van, phe);
        const float coGio = Ui::coChuVuaKhung(dam, dongHo, std::min(32.0f, khung.height * 0.43f), rong);
        Ui::veChu(dam, dongHo, x, khung.y + khung.height * 0.48f, coGio, dangLuot ? Ui::VangChanh : Ui::TrangKem);
    };
    vePanel(doPanel, Phe::Do, taiNguyen_.avatarDo(), van.tenDo().c_str());
    vePanel(xanhPanel, Phe::Xanh, taiNguyen_.avatarXanh(), van.tenXanh().c_str());
}

void ManHinhVanDau::veLichSu(const BoDieuKhienVan& van, Font font, const BanDich& d, bool khoaNen)
{
    const Rectangle p = BoCucVanDau::vungLichSu(GetScreenWidth(), GetScreenHeight());
    const bool viet = d.ngonNgu() == NgonNgu::TiengViet;
    const Font dam = taiNguyen_.fontNoiDungDam();
    const auto& lichSu = van.lichSu();
    const int tong = static_cast<int>(lichSu.size());
    const bool gon = p.height < 180;
    const float dau = gon ? 32.0f : 44.0f;
    const float caoDong = gon ? 40.0f : 52.0f;
    const int soDong = std::max(1, static_cast<int>((p.height - dau - 14) / caoDong));
    const int gioiHan = std::max(0, tong - soDong);
    if (!khoaNen && CheckCollisionPointRec(GetMousePosition(), p))
        cuonLichSu_ -= static_cast<int>(GetMouseWheelMove() * 2);
    cuonLichSu_ = std::clamp(cuonLichSu_, 0, gioiHan);

    DrawRectangleRec({ p.x + 3, p.y + 4, p.width, p.height }, Color{ 0, 0, 0, 105 });
    Ui::veKhungLichSu(taiNguyen_.nutLichSuConcept(), p, dau);
    const std::string dem = std::to_string(tong);
    const float demX = p.x + p.width - Ui::rongChu(dam, dem.c_str(), 16) - 12;
    const float coTieuDe = Ui::coChuVuaKhung(dam, d.lay(KhoaChu::LichSu), gon ? 18.0f : 22.0f, demX - p.x - dau * 1.17f - 6);
    Ui::veChuVien(dam, d.lay(KhoaChu::LichSu), p.x + dau * 1.17f, p.y + (dau - coTieuDe) / 2 + 3, coTieuDe, Ui::TrangKem, Ui::DenBong, 2.0f);
    Ui::veChuVien(dam, dem.c_str(), demX, p.y + (dau - 16) / 2 + 3, 16, Ui::VangChanh, Ui::DenBong, 1.5f);
    if (lichSu.empty())
        Ui::veChu(font, viet ? "Chưa có nước đi" : "No moves yet", p.x + 12, p.y + dau + 12, 16, Ui::MucDen);

    for (int i = 0; i < soDong && i + cuonLichSu_ < tong; ++i)
    {
        const int so = tong - cuonLichSu_ - i;
        const NuocDi& n = lichSu[so - 1];
        const Rectangle dong{ p.x + 2, p.y + dau + i * caoDong, p.width - 4, caoDong };
        const Color mau = n.phe == Phe::Do ? Color{ 143, 44, 39, 255 } : Color{ 8, 91, 85, 255 };
        const Rectangle the{ dong.x + 5, dong.y + 2, dong.width - 12, caoDong - 4 };
        DrawRectangleRec({ the.x + 3, the.y + 5, so == tong ? 4.0f : 2.0f, the.height - 10 }, mauPhe(n.phe));
        DrawLineEx({ the.x + 9, the.y + the.height }, { the.x + the.width, the.y + the.height },
            1.0f, Color{ 39, 66, 63, 52 });
        const char* phe = van.cheDo() == CheDoChoi::DauMay
            ? (n.phe == Phe::Do ? (viet ? "Bạn" : "You") : (viet ? "Máy" : "CPU"))
            : (n.phe == Phe::Do ? (viet ? "Đỏ" : "Red") : (viet ? "Xanh" : "Teal"));
        char nguoi[64], tu[8], den[8];
        std::snprintf(nguoi, sizeof(nguoi), "%d. %s", so, phe);
        std::snprintf(tu, sizeof(tu), "%c%d", 'A' + n.tu.cot, 10 - n.tu.hang);
        std::snprintf(den, sizeof(den), "%c%d", 'A' + n.den.cot, 10 - n.den.hang);
        const char* quan = tenQuanUi(n.loaiQuan, d.ngonNgu());
        const float x = the.x + 11;
        const float rong = the.width - 16;
        const bool hep = rong < 150;
        std::string nhan = nguoi;
        if (hep) nhan += std::string(" · ") + quan;
        const float coNhan = Ui::coChuVuaKhung(dam, nhan.c_str(), gon ? 13.0f : 15.0f, rong);
        Ui::veChu(dam, nhan.c_str(), x, the.y + 2, coNhan, mau);

        const float coO = gon ? 15.0f : 17.0f;
        const float rongDuong = Ui::rongChu(dam, tu, coO) + 17 + Ui::rongChu(dam, den, coO);
        const float xTu = hep ? x : x + rong - rongDuong - 3;
        const float y = the.y + (gon ? 16 : 23);
        if (!hep)
            Ui::veChu(dam, quan, x, y, Ui::coChuVuaKhung(dam, quan, coO, xTu - x - 5), Ui::MucDen);
        Ui::veChu(font, tu, xTu, y, coO, Ui::MucDen);
        const float mui = xTu + Ui::rongChu(dam, tu, coO) + 12;
        const float tam = y + coO / 2;
        DrawLineEx({ mui - 9, tam }, { mui, tam }, 2, mau);
        DrawLineEx({ mui - 4, tam - 3 }, { mui, tam }, 2, mau);
        DrawLineEx({ mui - 4, tam + 3 }, { mui, tam }, 2, mau);
        Ui::veChu(dam, den, mui + 5, y, coO, mau);
    }
    if (gioiHan > 0)
    {
        const float track = soDong * caoDong;
        const float thumb = std::max(10.0f, track * soDong / tong);
        DrawRectangleRec({ p.x + p.width - 4, p.y + dau + (track - thumb) * cuonLichSu_ / gioiHan,
            3, thumb }, Color{ 98, 106, 98, 255 });
    }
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
    const bool mucToi = ColorIsEqual(mauChu, Ui::MucDen);
    veNhanTrongKhung(mucToi ? taiNguyen_.fontNoiDungDam() : font, nhan, vungChuAnToan,
        std::min(24.0f, vungChu.height * (mucToi ? 0.8f : 0.68f)), mauChu, BLACK, mucToi ? 0.0f : 1.8f);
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
        { hop.x + 25, hop.y + 145, rongNut, 58 }, Ui::MucDen))
    {
        tt.xinThua = modal_ == Modal::XinThua;
        tt.chapNhanHoa = modal_ == Modal::CauHoa;
        modal_ = Modal::Khong;
    }
    if (veNutTexture(taiNguyen_.fontTieuDe(), taiNguyen_.nutMacDinhConcept(), d.lay(KhoaChu::TuChoi),
        { hop.x + 45 + rongNut, hop.y + 145, rongNut, 58 }, Ui::MucDen))
        modal_ = Modal::Khong;
    if (IsKeyPressed(KEY_ESCAPE)) modal_ = Modal::Khong;
    return tt;
}

TuongTacVanDau ManHinhVanDau::ve(const BoDieuKhienVan& van, Font font, Font fontQuan,
    const BanDich& d, bool hienLichSu, bool khoaTuongTac)
{
    if (renderer_.tapTrung())
    {
        theHeThongBao_ = van.thongBaoVan().theHe;
        renderer_.ve(van, fontQuan, d, hienNuocDi_);
        if (van.daKetThuc()) return {};
        veBangNguoiChoi(van);
        TuongTacVanDau tt;
        const Rectangle nut = BoCucVanDau::nutCaiDatTapTrung(GetScreenWidth(), GetScreenHeight());
        const bool bamCaiDat = veNutTexture(taiNguyen_.fontTieuDe(), taiNguyen_.nutMenuSetting(),
            d.lay(KhoaChu::CaiDat), nut, Ui::MucDen);
        if (modal_ != Modal::Khong) return veModal(van, font, d);
        tt.moCaiDat = bamCaiDat && !khoaTuongTac;
        return tt;
    }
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
    veBangNguoiChoi(van);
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
    const bool bamChuot = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    if (modal_ == Modal::Khong && !khoaTuongTac && hoverMenu && bamChuot)
        menuPhu_ = !menuPhu_;

    if (hienLichSu) veLichSu(van, font, d, khoaNen);
    else cuonLichSu_ = 0;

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
    if (menuPhu_)
    {
        const float rong = std::min(290.0f, w - 16.0f);
        const float y = nutMenu.y + nutMenu.height + 6.0f;
        const float caoDong = std::clamp((h - y - 18.0f) / 4.0f, 1.0f, 48.0f);
        const Rectangle bang{ nutMenu.x + nutMenu.width - rong, y, rong, 4 * caoDong + 8 };
        Rectangle dong{ bang.x + 3, bang.y + 4, bang.width - 6, caoDong - 2 };
        auto veDong = [&](KhoaChu khoa, const Texture2D& anh, bool& kichHoat)
        {
            if (veNutTexture(fontTieuDe, anh, d.lay(khoa), dong, Ui::TrangKem) && !khoaTuongTac)
            {
                kichHoat = true;
                menuPhu_ = false;
            }
            dong.y += caoDong;
        };
        veDong(KhoaChu::LuuVan, taiNguyen_.nutLuuConcept(), tt.luuVan);
        veDong(hienLichSu ? KhoaChu::AnLichSu : KhoaChu::LichSu, taiNguyen_.nutLichSuConcept(), tt.doiLichSu);
        veDong(KhoaChu::MoHuongDan, taiNguyen_.nutMenuGuide(), tt.moHuongDan);
        veDong(KhoaChu::CaiDat, taiNguyen_.nutMenuSetting(), tt.moCaiDat);
        if (bamChuot && !hoverMenu && !CheckCollisionPointRec(GetMousePosition(), bang))
            menuPhu_ = false;
    }
    return tt;
}

bool ManHinhVanDau::oDuoiChuot(Vector2 chuot, ViTri& ketQua) const { return renderer_.oDuoiChuot(chuot, ketQua); }
bool ManHinhVanDau::tuKiemTraPicking() const { return renderer_.tuKiemTraPicking(); }
bool ManHinhVanDau::dangMoModal() const { return modal_ != Modal::Khong || menuPhu_; }
void ManHinhVanDau::moXacNhanXinThua() { modal_ = Modal::XinThua; menuPhu_ = false; }
void ManHinhVanDau::moXacNhanCauHoa() { modal_ = Modal::CauHoa; menuPhu_ = false; }
