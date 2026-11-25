#include "ManHinhKetQua.h"
#include "UiDungChung.h"

std::optional<int> ManHinhKetQua::ve(const BoDieuKhienVan& van, Font font, const BanDich& banDich, int mucChon) const
{
    const Color mauDo{ 238, 49, 49, 255 };
    const Color mauXanh{ 18, 202, 193, 255 };
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Color{ 0, 0, 0, 175 });
    const Rectangle hop{ GetScreenWidth() * 0.5f - 280.0f, 185, 560, 390 };
    DrawRectangleRounded(hop, 0.08f, 10, Color{ 18, 18, 22, 248 });
    const bool hoa = van.ketQua() == KetQuaVan::Hoa;
    const Color mauKetQua = hoa ? Color{ 232, 156, 35, 255 } : (van.ketQua() == KetQuaVan::DoThang ? mauDo : mauXanh);
    DrawRectangleRoundedLinesEx(hop, 0.08f, 10, 3, mauKetQua);
    const char* ketQua = hoa ? banDich.lay(KhoaChu::Hoa) :
        (van.ketQua() == KetQuaVan::DoThang ? banDich.lay(KhoaChu::DoThang) : banDich.lay(KhoaChu::XanhThang));
    Ui::veChu(font, ketQua, (GetScreenWidth() - Ui::rongChu(font, ketQua, 40)) * 0.5f, 235, 40,
        mauKetQua);
    const char* lyDo = van.thongBao() == "Checkmate" ? banDich.lay(KhoaChu::ChieuHet) :
        (van.thongBao() == "No legal moves" ? banDich.lay(KhoaChu::HetNuoc) :
            (van.thongBao() == "Time expired" ? banDich.lay(KhoaChu::HetGio) :
                (van.thongBao() == "Resigned" ? banDich.lay(KhoaChu::DaXinThua) : "")));
    Ui::veChu(font, lyDo, (GetScreenWidth() - Ui::rongChu(font, lyDo, 23)) * 0.5f, 294, 23, LIGHTGRAY);
    const float x = GetScreenWidth() * 0.5f - 205.0f;
    if (Ui::veNut(font, { x, 365, 410, 60 }, banDich.lay(KhoaChu::ChoiLai), mucChon == 0, mauDo)) return 0;
    if (Ui::veNut(font, { x, 443, 410, 60 }, banDich.lay(KhoaChu::VeMenu), mucChon == 1, mauXanh)) return 1;
    return std::nullopt;
}
