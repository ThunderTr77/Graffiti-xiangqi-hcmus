#include "ManHinhVanDau.h"

#include "BoCucVanDau.h"
#include "UiDungChung.h"

#include <algorithm>
#include <cstdio>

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

void veDongHo(Font font, Rectangle khung, float giay, const char* ten, Color mau)
{
    DrawRectangleRounded({ khung.x + khung.width * 0.28f, khung.y + khung.height * 0.12f,
        khung.width * 0.68f, khung.height * 0.75f }, 0.12f, 6, Color{ 12, 12, 14, 247 });
    Ui::veChu(font, ten, khung.x + khung.width * 0.31f, khung.y + khung.height * 0.25f,
        khung.height * 0.13f, RAYWHITE);
    char dongHo[16]{};
    std::snprintf(dongHo, sizeof(dongHo), "%02d:%02d", static_cast<int>(giay) / 60, static_cast<int>(giay) % 60);
    Ui::veChu(font, dongHo, khung.x + khung.width * 0.66f, khung.y + khung.height * 0.54f,
        khung.height * 0.14f, mau);
}
}

ManHinhVanDau::ManHinhVanDau(const TaiNguyenGame& taiNguyen) : taiNguyen_(taiNguyen), renderer_(taiNguyen) {}

void ManHinhVanDau::veBangNguoiChoi(const BoDieuKhienVan& van, Font font, const BanDich& d) const
{
    const int w = GetScreenWidth(), h = GetScreenHeight();
    const Rectangle doPanel = BoCucVanDau::bangNguoiChoiDo(w, h);
    const Rectangle xanhPanel = BoCucVanDau::bangNguoiChoiXanh(w, h);
    veTexture(taiNguyen_.thanhPhanVanDau(), BoCucVanDau::nguonNguoiChoiDo(), doPanel);
    veTexture(taiNguyen_.thanhPhanVanDau(), BoCucVanDau::nguonNguoiChoiXanh(), xanhPanel);
    veDongHo(font, doPanel, van.thoiGianDo(), d.ngonNgu() == NgonNgu::TiengViet ? "NGƯỜI CHƠI ĐỎ" : "RED PLAYER", mauPhe(Phe::Do));
    veDongHo(font, xanhPanel, van.thoiGianXanh(), d.ngonNgu() == NgonNgu::TiengViet ? "NGƯỜI CHƠI XANH" : "TEAL PLAYER", mauPhe(Phe::Xanh));
}

bool ManHinhVanDau::veNutAnh(Font font, const char* nhan, Rectangle nguon, Rectangle dich) const
{
    const bool hover = CheckCollisionPointRec(GetMousePosition(), dich);
    veTexture(taiNguyen_.thanhPhanVanDau(), nguon, dich);
    if (hover) DrawRectangleRounded(dich, 0.12f, 7, Color{ 255, 255, 255, 26 });
    const Rectangle nenChu{ dich.x + dich.width * 0.27f, dich.y + dich.height * 0.13f,
        dich.width * 0.69f, dich.height * 0.74f };
    DrawRectangleRounded(nenChu, 0.18f, 6, Color{ 13, 13, 15, 247 });
    const float co = std::clamp(dich.height * 0.24f, 17.0f, 25.0f);
    Ui::veChu(font, nhan, nenChu.x + (nenChu.width - Ui::rongChu(font, nhan, co)) * 0.5f,
        nenChu.y + (nenChu.height - co) * 0.44f, co, RAYWHITE);
    return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

TuongTacVanDau ManHinhVanDau::veModal(Font font, const BanDich& d)
{
    TuongTacVanDau tt;
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Color{ 0, 0, 0, 178 });
    const Rectangle hop{ GetScreenWidth() * 0.5f - 255, GetScreenHeight() * 0.5f - 120, 510, 240 };
    DrawRectangleRounded(hop, 0.08f, 8, Color{ 18, 18, 21, 250 });
    DrawRectangleRoundedLinesEx(hop, 0.08f, 8, 3, modal_ == Modal::XinThua ? mauPhe(Phe::Do) : mauPhe(Phe::Xanh));
    const char* noiDung = d.lay(modal_ == Modal::XinThua ? KhoaChu::XacNhanXinThua : KhoaChu::DeNghiHoa);
    Ui::veChu(font, noiDung, hop.x + (hop.width - Ui::rongChu(font, noiDung, 25)) * 0.5f, hop.y + 55, 25, RAYWHITE);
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

TuongTacVanDau ManHinhVanDau::ve(const BoDieuKhienVan& van, Font font, const BanDich& d, bool hienLichSu)
{
    renderer_.ve(van, font, d);
    veBangNguoiChoi(van, font, d);
    TuongTacVanDau tt;
    const int w = GetScreenWidth(), h = GetScreenHeight();

    const bool khoaNen = modal_ != Modal::Khong || menuPhu_;
    const bool bamXinThua = veNutAnh(font, d.lay(KhoaChu::XinThua), BoCucVanDau::nguonNutXinThua(), BoCucVanDau::nutXinThua(w, h));
    const bool bamCauHoa = veNutAnh(font, d.lay(KhoaChu::CauHoa), BoCucVanDau::nguonNutCauHoa(), BoCucVanDau::nutCauHoa(w, h));
    const bool bamHoan = veNutAnh(font, d.lay(KhoaChu::HoanNuoc), BoCucVanDau::nguonNutHoanNuoc(), BoCucVanDau::nutHoanNuoc(w, h));
    if (!khoaNen && bamXinThua) modal_ = Modal::XinThua;
    if (!khoaNen && bamCauHoa) modal_ = Modal::CauHoa;
    if (!khoaNen && bamHoan) tt.hoanNuoc = true;

    const Rectangle nutMenu = BoCucVanDau::nutMenuPhu(w, h);
    if (modal_ == Modal::Khong && Ui::veNut(font, nutMenu, "•••", menuPhu_, Color{ 232, 156, 35, 255 })) menuPhu_ = !menuPhu_;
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
        const TuongTacVanDau modalTt = veModal(font, d);
        tt.xinThua = modalTt.xinThua;
        tt.chapNhanHoa = modalTt.chapNhanHoa;
    }
    return tt;
}

bool ManHinhVanDau::oDuoiChuot(Vector2 chuot, ViTri& ketQua) const { return renderer_.oDuoiChuot(chuot, ketQua); }
bool ManHinhVanDau::tuKiemTraPicking() const { return renderer_.tuKiemTraPicking(); }
bool ManHinhVanDau::dangMoModal() const { return modal_ != Modal::Khong || menuPhu_; }
void ManHinhVanDau::moXacNhanXinThua() { modal_ = Modal::XinThua; menuPhu_ = false; }
void ManHinhVanDau::moXacNhanCauHoa() { modal_ = Modal::CauHoa; menuPhu_ = false; }
