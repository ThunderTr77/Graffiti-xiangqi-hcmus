#include "ManHinhMenu.h"
#include "UiDungChung.h"

namespace
{
Color mauDo() { return Color{ 238, 49, 49, 255 }; }
Color mauXanh() { return Color{ 18, 202, 193, 255 }; }
}

ManHinhMenuUi::ManHinhMenuUi(const TaiNguyenGame& taiNguyen) : taiNguyen_(taiNguyen) {}

void ManHinhMenuUi::veKhungChung(Font font, const BanDich& banDich) const
{
    Ui::veNenTexture(taiNguyen_.nenGiaoDien(), Color{ 3, 3, 5, 64 });
    const char* tieuDe = banDich.lay(KhoaChu::TieuDe);
    const Rectangle bang{ GetScreenWidth() * 0.5f - 300.0f, 68, 600, 88 };
    DrawRectangleRounded(bang, 0.12f, 8, Color{ 14, 13, 15, 224 });
    DrawRectangleRoundedLinesEx(bang, 0.12f, 8, 3, Color{ 245, 226, 190, 210 });
    Ui::veChu(font, tieuDe, (GetScreenWidth() - Ui::rongChu(font, tieuDe, 42)) * 0.5f, 88, 42, RAYWHITE);
}

std::optional<int> ManHinhMenuUi::veMenuChinh(Font font, const BanDich& banDich, int mucChon) const
{
    veKhungChung(font, banDich);
    const float x = GetScreenWidth() * 0.5f - 235.0f;
    const KhoaChu nhan[] = { KhoaChu::VanMoi, KhoaChu::TaiVan, KhoaChu::CaiDat, KhoaChu::Thoat };
    for (int i = 0; i < 4; ++i)
        if (Ui::veNut(font, { x, 238.0f + i * 78.0f, 470, 60 }, banDich.lay(nhan[i]), mucChon == i,
            i % 2 == 0 ? mauDo() : mauXanh())) return i;
    return std::nullopt;
}

std::optional<int> ManHinhMenuUi::veChonVan(Font font, const BanDich& banDich, int mucChon,
    CheDoChoi cheDo, CauHinhCo cauHinh) const
{
    veKhungChung(font, banDich);
    const float x = GetScreenWidth() * 0.5f - 235.0f;
    const char* mode = cheDo == CheDoChoi::HaiNguoi ? banDich.lay(KhoaChu::HaiNguoi) : banDich.lay(KhoaChu::DauMay);
    const char* setup = cauHinh == CauHinhCo::TieuChuan ? banDich.lay(KhoaChu::CoTieuChuan) : banDich.lay(KhoaChu::CoChap);
    const char* nhan[] = { mode, setup, banDich.lay(KhoaChu::BatDau), banDich.lay(KhoaChu::QuayLai) };
    for (int i = 0; i < 4; ++i)
        if (Ui::veNut(font, { x, 220.0f + i * 78.0f, 470, 60 }, nhan[i], mucChon == i,
            i < 2 ? mauXanh() : mauDo())) return i;
    if (cauHinh == CauHinhCo::ChapXeDo)
    {
        const char* ghiChu = banDich.lay(KhoaChu::PheChap);
        Ui::veChu(font, ghiChu, (GetScreenWidth() - Ui::rongChu(font, ghiChu, 19)) * 0.5f,
            550, 19, Color{ 255, 207, 100, 255 });
    }
    return std::nullopt;
}

std::optional<int> ManHinhMenuUi::veCaiDat(Font font, const BanDich& banDich, int mucChon) const
{
    veKhungChung(font, banDich);
    const float x = GetScreenWidth() * 0.5f - 235.0f;
    const std::string ngonNgu = std::string(banDich.lay(KhoaChu::NgonNgu)) + ": " +
        banDich.lay(banDich.ngonNgu() == NgonNgu::TiengViet ? KhoaChu::TiengViet : KhoaChu::English);
    if (Ui::veNut(font, { x, 275, 470, 64 }, ngonNgu.c_str(), mucChon == 0, mauXanh())) return 0;
    if (Ui::veNut(font, { x, 357, 470, 64 }, banDich.lay(KhoaChu::QuayLai), mucChon == 1, mauDo())) return 1;
    return std::nullopt;
}
