#include "ManHinhVanDau.h"
#include "UiDungChung.h"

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
    case LoaiQuan::Voi: return "Voi";
    case LoaiQuan::Ma: return "Mã";
    case LoaiQuan::Phao: return "Pháo";
    case LoaiQuan::Tuong: return "Tướng";
    case LoaiQuan::Si: return "Sĩ";
    case LoaiQuan::Tot: return "Tốt";
    }
    return "Quân";
}

const char* tenQuanBiAnUi(const std::string& ten, NgonNgu ngonNgu)
{
    for (int i = 0; i <= static_cast<int>(LoaiQuan::Tot); ++i)
    {
        const LoaiQuan loai = static_cast<LoaiQuan>(i);
        if (ten == tenLoaiQuan(loai)) return tenQuanUi(loai, ngonNgu);
    }
    return "";
}
}

ManHinhVanDau::ManHinhVanDau(const TaiNguyenGame& taiNguyen) : renderer_(taiNguyen) {}

TuongTacVanDau ManHinhVanDau::ve(const BoDieuKhienVan& van, Font font, const BanDich& banDich, bool hienLichSu) const
{
    renderer_.ve(van, font, banDich);
    TuongTacVanDau tuongTac;
    DrawRectangleRounded({ static_cast<float>(GetScreenWidth() - 330), 18, 310, 86 }, 0.12f, 8, Color{ 8, 8, 10, 220 });
    Ui::veChu(font, banDich.lay(KhoaChu::TieuDe), static_cast<float>(GetScreenWidth() - 314), 28, 22, RAYWHITE);
    const char* trangThai = van.denLuotMay() ? banDich.lay(KhoaChu::DangTinh) :
        (van.luot() == Phe::Do ? banDich.lay(KhoaChu::LuotDo) : banDich.lay(KhoaChu::LuotXanh));
    if (van.thongBao() == "Invalid move") trangThai = banDich.lay(KhoaChu::NuocSai);
    else if (van.thongBao().find("selected") != std::string::npos) trangThai = banDich.lay(KhoaChu::DaChon);
    else if (van.thongBao().find("Check -") != std::string::npos) trangThai = banDich.lay(KhoaChu::Chieu);
    Ui::veChu(font, trangThai, static_cast<float>(GetScreenWidth() - 314), 62, 21, mauPhe(van.luot()));

    Ui::veChu(font, banDich.lay(KhoaChu::HuongDan), 20, static_cast<float>(GetScreenHeight() - 55), 18, Color{ 252, 244, 225, 255 });
    Ui::veChu(font, banDich.lay(KhoaChu::MoCaiDat), 20, static_cast<float>(GetScreenHeight() - 31), 17, Color{ 207, 207, 211, 255 });

    if (hienLichSu)
    {
        const Rectangle panel{ static_cast<float>(GetScreenWidth() - 365), 118, 345, 520 };
        DrawRectangleRounded(panel, 0.05f, 8, Color{ 10, 10, 13, 242 });
        DrawRectangleRoundedLinesEx(panel, 0.05f, 8, 2, Color{ 18, 202, 193, 210 });
        Ui::veChu(font, banDich.lay(KhoaChu::LichSu), panel.x + 18, panel.y + 16, 25, RAYWHITE);
        const auto& lichSu = van.lichSu();
        if (lichSu.empty()) Ui::veChu(font, banDich.lay(KhoaChu::ChuaCoNuoc), panel.x + 18, panel.y + 58, 19, GRAY);
        const std::size_t batDau = lichSu.size() > 12 ? lichSu.size() - 12 : 0;
        float y = panel.y + 58;
        for (std::size_t i = batDau; i < lichSu.size(); ++i)
        {
            const NuocDi& nuoc = lichSu[i];
            char dong[160]{};
            std::snprintf(dong, sizeof(dong), "%d. %s (%d,%d)-(%d,%d)%s%s", static_cast<int>(i + 1),
                tenQuanUi(nuoc.loaiQuan, banDich.ngonNgu()), nuoc.tu.hang, nuoc.tu.cot, nuoc.den.hang, nuoc.den.cot,
                nuoc.quanBiAn.empty() ? "" : " x ", tenQuanBiAnUi(nuoc.quanBiAn, banDich.ngonNgu()));
            Ui::veChu(font, dong, panel.x + 18, y, 18, mauPhe(nuoc.phe));
            y += 34;
        }
    }

    if (Ui::veNut(font, { 20, 244, 176, 42 }, banDich.lay(KhoaChu::LuuVan), false, mauPhe(Phe::Do))) tuongTac.luuVan = true;
    if (Ui::veNut(font, { 20, 294, 176, 42 }, banDich.lay(hienLichSu ? KhoaChu::AnLichSu : KhoaChu::LichSu),
        false, mauPhe(Phe::Xanh))) tuongTac.doiLichSu = true;
    if (Ui::veNut(font, { 20, 344, 176, 42 }, banDich.lay(KhoaChu::MoHuongDan),
        false, Color{ 232, 156, 35, 255 })) tuongTac.moHuongDan = true;
    if (Ui::veNut(font, { 20, 394, 176, 42 }, banDich.lay(KhoaChu::CaiDat),
        false, Color{ 154, 202, 27, 255 })) tuongTac.moCaiDat = true;
    return tuongTac;
}

bool ManHinhVanDau::oDuoiChuot(Vector2 chuot, ViTri& ketQua) const
{
    return renderer_.oDuoiChuot(chuot, ketQua);
}

bool ManHinhVanDau::tuKiemTraPicking() const
{
    return renderer_.tuKiemTraPicking();
}
