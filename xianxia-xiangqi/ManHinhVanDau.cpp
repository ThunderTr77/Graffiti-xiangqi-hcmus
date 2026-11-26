#include "ManHinhVanDau.h"

#include "BoCucVanDau.h"
#include "QuanCo.h"
#include "UiDungChung.h"

#include <algorithm>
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

void veChuVien(Font font, const char* text, float x, float y, float co, Color mau)
{
    Ui::veChu(font, text, x + 2.0f, y + 2.0f, co, Color{ 5, 5, 7, 225 });
    Ui::veChu(font, text, x, y, co, mau);
}

void veDongHo(Font font, Rectangle khung, float rongAvatar, float giay, const char* ten, Color mau)
{
    const Rectangle thongTin{ khung.x + rongAvatar + 5.0f, khung.y,
        std::max(40.0f, khung.width - rongAvatar - 7.0f), khung.height };
    float coTen = std::clamp(khung.height * 0.12f, 10.0f, 20.0f);
    const float rongTen = Ui::rongChu(font, ten, coTen);
    if (rongTen > thongTin.width - 8.0f) coTen *= (thongTin.width - 8.0f) / rongTen;
    coTen = std::max(coTen, 8.0f);
    veChuVien(font, ten,
        thongTin.x + (thongTin.width - Ui::rongChu(font, ten, coTen)) * 0.5f,
        khung.y + khung.height * 0.28f, coTen, RAYWHITE);
    char dongHo[16]{};
    std::snprintf(dongHo, sizeof(dongHo), "%02d:%02d", static_cast<int>(giay) / 60, static_cast<int>(giay) % 60);
    const float coDongHo = std::clamp(khung.height * 0.14f, 13.0f, 23.0f);
    veChuVien(font, dongHo, thongTin.x + (thongTin.width - Ui::rongChu(font, dongHo, coDongHo)) * 0.5f,
        khung.y + khung.height * 0.57f, coDongHo, mau);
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
    const int w = GetScreenWidth(), h = GetScreenHeight();
    const Rectangle doPanel = BoCucVanDau::bangNguoiChoiDo(w, h);
    const Rectangle xanhPanel = BoCucVanDau::bangNguoiChoiXanh(w, h);
    auto vePanel = [&](Rectangle panel, Phe phe, const Texture2D& avatar, const char* ten, float giay)
    {
        const Color mau = mauPhe(phe);
        const bool dangLuot = !van.daKetThuc() && van.luot() == phe;
        if (dangLuot)
        {
            DrawRectangleRounded({ panel.x - 7.0f, panel.y - 7.0f, panel.width + 14.0f, panel.height + 14.0f },
                0.10f, 9, Fade(mau, 0.23f));
            DrawRectangleRoundedLinesEx({ panel.x - 4.0f, panel.y - 4.0f, panel.width + 8.0f, panel.height + 8.0f },
                0.10f, 9, 3.0f, Fade(mau, 0.92f));
        }
        DrawRectangleRounded(panel, 0.10f, 9, Color{ 10, 13, 17, 248 });
        DrawRectangleRoundedLinesEx(panel, 0.10f, 9, dangLuot ? 4.0f : 2.0f, dangLuot ? mau : Fade(mau, 0.72f));
        const float le = std::clamp(panel.height * 0.075f, 5.0f, 10.0f);
        const float kichAvatar = panel.height - le * 2.0f;
        const Rectangle khungAvatar{ panel.x + le, panel.y + le, kichAvatar, kichAvatar };
        DrawRectangleRounded(khungAvatar, 0.15f, 7, Color{ 32, 34, 38, 255 });
        if (avatar.id != 0)
            DrawTexturePro(avatar, { 0, 0, static_cast<float>(avatar.width), static_cast<float>(avatar.height) },
                khungAvatar, {}, 0.0f, WHITE);
        DrawRectangleRoundedLinesEx(khungAvatar, 0.15f, 7, 2.0f, mau);

        const Rectangle thongTin{ khungAvatar.x + khungAvatar.width + le, panel.y + le,
            panel.width - khungAvatar.width - le * 3.0f, panel.height - le * 2.0f };
        const char* nhanPhe = d.lay(phe == Phe::Do ? KhoaChu::PheDo : KhoaChu::PheXanh);
        const float coPhe = Ui::coChuVuaKhung(font, nhanPhe, std::clamp(panel.height * 0.13f, 10.0f, 16.0f),
            thongTin.width, 8.0f);
        Ui::veChu(font, nhanPhe, thongTin.x, thongTin.y, coPhe, mau);
        const float coTen = Ui::coChuVuaKhung(font, ten, std::clamp(panel.height * 0.17f, 12.0f, 21.0f),
            thongTin.width, 9.0f);
        Ui::veChu(font, ten, thongTin.x, thongTin.y + thongTin.height * 0.26f, coTen, RAYWHITE);
        char dongHo[16]{};
        std::snprintf(dongHo, sizeof(dongHo), "%02d:%02d", std::max(0, static_cast<int>(giay)) / 60,
            std::max(0, static_cast<int>(giay)) % 60);
        const float coDongHo = Ui::coChuVuaKhung(font, dongHo, std::clamp(panel.height * 0.28f, 20.0f, 36.0f),
            thongTin.width, 17.0f);
        Ui::veChu(font, dongHo, thongTin.x, thongTin.y + thongTin.height * 0.56f, coDongHo,
            dangLuot ? Color{ 251, 247, 219, 255 } : Color{ 199, 202, 201, 255 });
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
    Rectangle dich, Color mauChu) const
{
    const bool hover = CheckCollisionPointRec(GetMousePosition(), dich);
    veTexture(texture, { 0, 0, static_cast<float>(texture.width), static_cast<float>(texture.height) }, dich);
    if (hover) DrawRectangleRoundedLinesEx(dich, 0.1f, 7, 3.0f, Color{ 255, 238, 135, 245 });
    const Rectangle vungChu{ dich.x + dich.width * 0.30f, dich.y + dich.height * 0.1f,
        dich.width * 0.64f, dich.height * 0.8f };
    float co = std::clamp(dich.height * 0.24f, 13.0f, 25.0f);
    const float rongNhan = Ui::rongChu(font, nhan, co);
    if (rongNhan > vungChu.width - 8.0f) co *= (vungChu.width - 8.0f) / rongNhan;
    co = std::max(co, 10.0f);
    veChuVien(font, nhan, vungChu.x + (vungChu.width - Ui::rongChu(font, nhan, co)) * 0.5f,
        vungChu.y + (vungChu.height - co) * 0.43f, co, mauChu);
    return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

TuongTacVanDau ManHinhVanDau::veModal(const BoDieuKhienVan& van, Font font, const BanDich& d)
{
    TuongTacVanDau tt;
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Color{ 0, 0, 0, 178 });
    const Rectangle hop{ GetScreenWidth() * 0.5f - 255, GetScreenHeight() * 0.5f - 120, 510, 240 };
    DrawRectangleRounded(hop, 0.08f, 8, Color{ 18, 18, 21, 250 });
    DrawRectangleRoundedLinesEx(hop, 0.08f, 8, 3, modal_ == Modal::XinThua ? mauPhe(Phe::Do) : mauPhe(Phe::Xanh));
    std::string noiDung = d.lay(KhoaChu::XacNhanXinThua);
    if (modal_ == Modal::CauHoa)
    {
        char text[192]{};
        const Phe phe = van.pheDangDeNghiHoa().value_or(van.luot());
        std::snprintf(text, sizeof(text), d.lay(KhoaChu::DeNghiHoaTu), tenNguoi(van, phe));
        noiDung = text;
    }
    const float coNoiDung = Ui::coChuVuaKhung(font, noiDung.c_str(), 25.0f, hop.width - 40.0f, 17.0f);
    Ui::veChu(font, noiDung.c_str(), hop.x + (hop.width - Ui::rongChu(font, noiDung.c_str(), coNoiDung)) * 0.5f,
        hop.y + 55, coNoiDung, RAYWHITE);
    if (Ui::veNut(font, { hop.x + 45, hop.y + 145, 190, 52 }, d.lay(KhoaChu::ChapNhan), false, mauPhe(Phe::Do)))
    {
        tt.xinThua = modal_ == Modal::XinThua;
        tt.chapNhanHoa = modal_ == Modal::CauHoa;
        modal_ = Modal::Khong;
    }
    if (Ui::veNut(font, { hop.x + 275, hop.y + 145, 190, 52 }, d.lay(KhoaChu::TuChoi), false, mauPhe(Phe::Xanh)))
        modal_ = Modal::Khong;
    if (IsKeyPressed(KEY_ESCAPE)) modal_ = Modal::Khong;
    return tt;
}

TuongTacVanDau ManHinhVanDau::ve(const BoDieuKhienVan& van, Font font, Font fontQuan,
    const BanDich& d, bool hienLichSu)
{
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
    veBangNguoiChoi(van, font, d);
    TuongTacVanDau tt;
    const int w = GetScreenWidth(), h = GetScreenHeight();

    const bool khoaNen = modal_ != Modal::Khong || menuPhu_;
    std::string nhanGoiY = std::string(d.lay(KhoaChu::GoiYNuocDi));
    if (w >= 900) nhanGoiY += std::string(": ") + d.lay(hienNuocDi_ ? KhoaChu::Bat : KhoaChu::Tat);
    if (!khoaNen && Ui::veNut(font, BoCucVanDau::nutGoiYNuocDi(w, h), nhanGoiY.c_str(), hienNuocDi_,
        Color{ 154, 202, 27, 255 })) hienNuocDi_ = !hienNuocDi_;
    const bool bamLuu = veNutTexture(font, taiNguyen_.nutLuuVan(), d.lay(KhoaChu::LuuVan),
        BoCucVanDau::nutLuuVan(w, h), RAYWHITE);
    const bool bamXinThua = veNutAnh(font, d.lay(KhoaChu::XinThua), BoCucVanDau::nguonNutXinThua(),
        BoCucVanDau::nutXinThua(w, h), RAYWHITE);
    const bool bamCauHoa = veNutAnh(font, d.lay(KhoaChu::CauHoa), BoCucVanDau::nguonNutCauHoa(),
        BoCucVanDau::nutCauHoa(w, h), RAYWHITE);
    const bool bamHoan = veNutAnh(font, d.lay(KhoaChu::HoanNuoc), BoCucVanDau::nguonNutHoanNuoc(),
        BoCucVanDau::nutHoanNuoc(w, h), Color{ 18, 18, 20, 255 });
    if (!khoaNen && bamLuu) tt.luuVan = true;
    if (!khoaNen && bamXinThua) modal_ = Modal::XinThua;
    if (!khoaNen && bamCauHoa) modal_ = Modal::CauHoa;
    if (!khoaNen && bamHoan) tt.hoanNuoc = true;
    if (!khoaNen && Ui::veNut(font, BoCucVanDau::nutVeMenu(w, h), d.lay(KhoaChu::VeMenu), false,
        Color{ 255, 198, 66, 255 })) tt.veMenu = true;

    const Rectangle nutMenu = BoCucVanDau::nutMenuPhu(w, h);
    if (modal_ == Modal::Khong && Ui::veNut(font, nutMenu, "MENU", menuPhu_, Color{ 232, 156, 35, 255 })) menuPhu_ = !menuPhu_;
    if (menuPhu_)
    {
        const Rectangle p{ w - 276.0f, 58, 260, 238 };
        DrawRectangleRounded(p, 0.06f, 8, Color{ 9, 9, 12, 245 });
        if (Ui::veNut(font, { p.x + 14, p.y + 14, 232, 44 }, d.lay(KhoaChu::LuuVan), false, mauPhe(Phe::Do))) { tt.luuVan = true; menuPhu_ = false; }
        if (Ui::veNut(font, { p.x + 14, p.y + 68, 232, 44 }, d.lay(hienLichSu ? KhoaChu::AnLichSu : KhoaChu::LichSu), false, mauPhe(Phe::Xanh))) { tt.doiLichSu = true; menuPhu_ = false; }
        if (Ui::veNut(font, { p.x + 14, p.y + 122, 232, 44 }, d.lay(KhoaChu::MoHuongDan), false, Color{ 232, 156, 35, 255 })) { tt.moHuongDan = true; menuPhu_ = false; }
        if (Ui::veNut(font, { p.x + 14, p.y + 176, 232, 44 }, d.lay(KhoaChu::CaiDat), false, Color{ 154, 202, 27, 255 })) { tt.moCaiDat = true; menuPhu_ = false; }
    }

    if (hienLichSu)
    {
        const Rectangle panel{ 18, h * 0.5f - 185.0f, 300, 370 };
        DrawRectangleRounded(panel, 0.05f, 8, Color{ 10, 10, 13, 242 });
        DrawRectangleRoundedLinesEx(panel, 0.05f, 8, 2, mauPhe(Phe::Xanh));
        Ui::veChu(font, d.lay(KhoaChu::LichSu), panel.x + 16, panel.y + 14, 23, RAYWHITE);
        const auto& lichSu = van.lichSu();
        const std::size_t batDau = lichSu.size() > 9 ? lichSu.size() - 9 : 0;
        float y = panel.y + 55;
        for (std::size_t i = batDau; i < lichSu.size(); ++i)
        {
            const NuocDi& n = lichSu[i];
            char dong[96]{};
            std::snprintf(dong, sizeof(dong), "%d. %s (%d,%d)-(%d,%d)", static_cast<int>(i + 1), tenQuanUi(n.loaiQuan, d.ngonNgu()), n.tu.hang, n.tu.cot, n.den.hang, n.den.cot);
            Ui::veChu(font, dong, panel.x + 16, y, 16, mauPhe(n.phe));
            y += 31;
        }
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
        const float co = Ui::coChuVuaKhung(font, thongBaoText.c_str(), w < 700 ? 14.0f : 18.0f,
            w * 0.48f, 11.0f);
        const float rongToast = Ui::rongChu(font, thongBaoText.c_str(), co) + 28.0f;
        const Rectangle toast{ (w - rongToast) * 0.5f, h - (w < 700 ? 104.0f : 60.0f), rongToast, co + 20.0f };
        DrawRectangleRounded(toast, 0.25f, 8, Color{ 8, 10, 13, 238 });
        DrawRectangleRoundedLinesEx(toast, 0.25f, 8, 2.0f, mauPhe(thongBao.phe));
        Ui::veChu(font, thongBaoText.c_str(), toast.x + 14.0f, toast.y + 9.0f, co, RAYWHITE);
    }
    return tt;
}

bool ManHinhVanDau::oDuoiChuot(Vector2 chuot, ViTri& ketQua) const { return renderer_.oDuoiChuot(chuot, ketQua); }
bool ManHinhVanDau::tuKiemTraPicking() const { return renderer_.tuKiemTraPicking(); }
bool ManHinhVanDau::dangMoModal() const { return modal_ != Modal::Khong || menuPhu_; }
void ManHinhVanDau::moXacNhanXinThua() { modal_ = Modal::XinThua; menuPhu_ = false; }
void ManHinhVanDau::moXacNhanCauHoa() { modal_ = Modal::CauHoa; menuPhu_ = false; }
