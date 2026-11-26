#include "ManHinhKetQua.h"

#include "UiDungChung.h"

#include <algorithm>
#include <cstdio>
#include <string>

namespace
{
Color mauPhe(Phe phe)
{
    return phe == Phe::Do ? Color{ 238, 49, 49, 255 } : Color{ 18, 202, 193, 255 };
}

Rectangle nguonNutKetQua(const Texture2D& texture, bool play)
{
    if (play)
        return { texture.width * 0.023f, texture.height * 0.068f,
            texture.width * 0.897f, texture.height * 0.827f };
    return { texture.width * 0.031f, texture.height * 0.073f,
        texture.width * 0.950f, texture.height * 0.802f };
}

bool veNutKetQua(const TaiNguyenGame* taiNguyen, Font font, const char* text,
    Rectangle r, bool chon, bool play)
{
    const bool hover = CheckCollisionPointRec(GetMousePosition(), r);
    if (taiNguyen)
    {
        const Texture2D& texture = play ? taiNguyen->nutMenuPlay() : taiNguyen->nutMenuExit();
        DrawTexturePro(texture, nguonNutKetQua(texture, play), r, {}, 0.0f, WHITE);
        DrawRectangleRoundedLinesEx({ r.x + 1.0f, r.y + 1.0f, r.width - 2.0f, r.height - 2.0f },
            0.06f, 6, chon || hover ? 4.0f : 2.0f,
            chon || hover ? Color{ 255, 242, 128, 255 } : Color{ 19, 20, 21, 230 });
        const Rectangle vungChu{ r.x + r.width * 0.30f, r.y + 4.0f, r.width * 0.65f, r.height - 8.0f };
        const float co = Ui::coChuVuaKhung(font, text, std::clamp(r.height * 0.33f, 18.0f, 29.0f),
            vungChu.width - 10.0f, 13.0f);
        Ui::veChu(font, text, vungChu.x + (vungChu.width - Ui::rongChu(font, text, co)) * 0.5f,
            vungChu.y + (vungChu.height - co) * 0.47f, co, Color{ 18, 18, 19, 255 });
    }
    else
        Ui::veNut(font, r, text, chon, play ? Color{ 200, 243, 29, 255 } : Color{ 238, 49, 49, 255 });
    return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

KhoaChu khoaLyDo(const BoDieuKhienVan& van)
{
    if (van.ketQua() == KetQuaVan::Hoa) return KhoaChu::Hoa;
    switch (van.thongBaoVan().loai)
    {
    case LoaiThongBao::HetGio: return KhoaChu::HetGio;
    case LoaiThongBao::XinThua: return KhoaChu::DaXinThua;
    default: return KhoaChu::ChieuHet;
    }
}
}

ManHinhKetQua::ManHinhKetQua(const TaiNguyenGame& taiNguyen) : taiNguyen_(&taiNguyen) {}

void ManHinhKetQua::datTaiNguyen(const TaiNguyenGame& taiNguyen)
{
    taiNguyen_ = &taiNguyen;
}

std::optional<int> ManHinhKetQua::ve(const BoDieuKhienVan& van, Font font,
    const BanDich& d, int mucChon) const
{
    const int w = GetScreenWidth(), h = GetScreenHeight();
    const Font fontTieuDe = taiNguyen_ ? taiNguyen_->fontTieuDe() : font;
    const Font fontNoiDung = taiNguyen_ ? taiNguyen_->fontNoiDung() : font;
    hieuUng_.capNhat(GetFrameTime());

    const int theHe = van.thongBaoVan().theHe;
    if (theHeKetQua_ != theHe)
    {
        theHeKetQua_ = theHe;
        KieuHieuUngKetQua kieu = KieuHieuUngKetQua::Thang;
        std::string ten;
        Texture2D avatar{};
        KhoaChu nhan = KhoaChu::ChienThang;
        if (van.ketQua() == KetQuaVan::Hoa)
        {
            kieu = KieuHieuUngKetQua::Hoa;
            nhan = KhoaChu::Hoa;
            ten = van.tenDo() + "  &  " + van.tenXanh();
        }
        else
        {
            const Phe pheThang = van.ketQua() == KetQuaVan::DoThang ? Phe::Do : Phe::Xanh;
            const bool thuaMay = van.cheDo() == CheDoChoi::DauMay && pheThang == Phe::Xanh;
            kieu = thuaMay ? KieuHieuUngKetQua::Thua : KieuHieuUngKetQua::Thang;
            nhan = thuaMay ? KhoaChu::ThatBai : KhoaChu::ChienThang;
            ten = pheThang == Phe::Do ? van.tenDo() : van.tenXanh();
            if (taiNguyen_) avatar = pheThang == Phe::Do ? taiNguyen_->avatarDo() : taiNguyen_->avatarXanh();
        }
        hieuUng_.batDauKetQua(kieu, d.lay(nhan), ten, avatar);
    }

    DrawRectangle(0, 0, w, h, Color{ 3, 4, 7, 205 });
    hieuUng_.veKetQua(fontTieuDe, fontNoiDung);

    const float rongBang = std::clamp(w * 0.48f, 350.0f, 650.0f);
    const float caoBang = std::clamp(h * 0.19f, 126.0f, 170.0f);
    const Rectangle bang{ (w - rongBang) * 0.5f, h * 0.43f, rongBang, caoBang };
    DrawRectangleRounded(bang, 0.08f, 9, Color{ 14, 17, 21, 246 });
    DrawRectangleRoundedLinesEx(bang, 0.08f, 9, 3.0f,
        van.ketQua() == KetQuaVan::Hoa ? Color{ 242, 184, 55, 255 } :
            mauPhe(van.ketQua() == KetQuaVan::DoThang ? Phe::Do : Phe::Xanh));

    const char* lyDo = d.lay(khoaLyDo(van));
    const float coLyDo = Ui::coChuVuaKhung(fontTieuDe, lyDo, 27.0f, bang.width - 40.0f, 18.0f);
    Ui::veChu(fontTieuDe, lyDo, bang.x + (bang.width - Ui::rongChu(fontTieuDe, lyDo, coLyDo)) * 0.5f,
        bang.y + 18.0f, coLyDo, Color{ 247, 244, 229, 255 });

    char dongNuoc[96]{};
    std::snprintf(dongNuoc, sizeof(dongNuoc), "%s: %d", d.lay(KhoaChu::SoNuoc),
        static_cast<int>(van.lichSu().size()));
    char dongGio[128]{};
    std::snprintf(dongGio, sizeof(dongGio), "%s: %02d:%02d  /  %02d:%02d", d.lay(KhoaChu::ThoiGianVan),
        std::max(0, static_cast<int>(van.thoiGianDo())) / 60, std::max(0, static_cast<int>(van.thoiGianDo())) % 60,
        std::max(0, static_cast<int>(van.thoiGianXanh())) / 60, std::max(0, static_cast<int>(van.thoiGianXanh())) % 60);
    const float coThongTin = std::clamp(h * 0.025f, 15.0f, 20.0f);
    Ui::veChu(fontNoiDung, dongNuoc, bang.x + 24.0f, bang.y + bang.height * 0.56f, coThongTin,
        Color{ 220, 221, 216, 255 });
    Ui::veChu(fontNoiDung, dongGio, bang.x + 24.0f, bang.y + bang.height * 0.76f, coThongTin,
        Color{ 220, 221, 216, 255 });

    const float caoNut = std::clamp(h * 0.095f, 58.0f, 76.0f);
    const float rongNut = std::clamp(w * 0.31f, 270.0f, 390.0f);
    Rectangle nutChoiLai{};
    Rectangle nutMenu{};
    if (w < 700)
    {
        nutChoiLai = { (w - rongNut) * 0.5f, h - caoNut * 2.0f - 30.0f, rongNut, caoNut };
        nutMenu = { (w - rongNut) * 0.5f, h - caoNut - 18.0f, rongNut, caoNut };
    }
    else
    {
        nutChoiLai = { w * 0.5f - rongNut - 10.0f, h - caoNut - 28.0f, rongNut, caoNut };
        nutMenu = { w * 0.5f + 10.0f, h - caoNut - 28.0f, rongNut, caoNut };
    }
    if (veNutKetQua(taiNguyen_, fontTieuDe, d.lay(KhoaChu::ChoiLai), nutChoiLai, mucChon == 0, true)) return 0;
    if (veNutKetQua(taiNguyen_, fontTieuDe, d.lay(KhoaChu::VeMenuChinh), nutMenu, mucChon == 1, false)) return 1;
    return std::nullopt;
}
