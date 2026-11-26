#include "ManHinhGioiThieu.h"

#include "NutQuayLai.h"
#include "UiDungChung.h"

#include <algorithm>
#include <array>
#include <string>

namespace
{
constexpr std::array<const char*, 3> ThanhVienNhom = {
    "Trần Gia Sang - 25310031",
    "Trương Hoài Đức - 25310050",
    "Cao Thanh Danh - 25310004"
};

float coChuVuaKhung(Font font, const std::string& chu, float coMongMuon, float rongToiDa, float coNhoNhat)
{
    const float rong = Ui::rongChu(font, chu.c_str(), coMongMuon);
    if (rong <= rongToiDa || rong <= 0.0f) return coMongMuon;
    return std::max(coNhoNhat, coMongMuon * rongToiDa / rong);
}

void veNenGiuMatNhanVat(const Texture2D& nen)
{
    const float rongManHinh = static_cast<float>(GetScreenWidth());
    const float caoManHinh = static_cast<float>(GetScreenHeight());
    if (nen.id == 0 || nen.width <= 0 || nen.height <= 0)
    {
        DrawRectangleGradientV(0, 0, GetScreenWidth(), GetScreenHeight(),
            Color{ 47, 50, 54, 255 }, Color{ 12, 13, 16, 255 });
        return;
    }

    if (rongManHinh / caoManHinh < 0.90f)
    {
        DrawTexturePro(nen, { 0, 0, static_cast<float>(nen.width), static_cast<float>(nen.height) },
            { 0, 0, rongManHinh, caoManHinh }, {}, 0.0f, WHITE);
    }
    else
    {
        const float tyLe = std::max(rongManHinh / nen.width, caoManHinh / nen.height);
        const float rongNguon = rongManHinh / tyLe;
        const float caoNguon = caoManHinh / tyLe;
        DrawTexturePro(nen, { 0, 0, rongNguon, caoNguon },
            { 0, 0, rongManHinh, caoManHinh }, {}, 0.0f, WHITE);
    }
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Color{ 8, 9, 12, 54 });
}

Rectangle boCucBang(int rong, int cao)
{
    if (rong < 700)
    {
        const float x = 14.0f;
        // The portrait layout keeps the full character strip above the taped panel.
        const float y = std::clamp(cao * 0.35f, 220.0f, 280.0f);
        const float chieuCao = std::clamp(cao - y - 126.0f, 390.0f, 505.0f);
        return { x, y, rong - x * 2.0f, chieuCao };
    }

    const float chieuRong = std::clamp(rong * 0.62f, 610.0f, 1020.0f);
    const float chieuCao = std::min(chieuRong * (897.0f / 1752.0f), cao * 0.64f);
    const float x = rong - chieuRong - std::clamp(rong * 0.028f, 20.0f, 44.0f);
    const float y = std::clamp((cao - chieuCao) * 0.46f, 68.0f, 150.0f);
    return { x, y, chieuRong, chieuCao };
}
}

ManHinhGioiThieu::ManHinhGioiThieu(const TaiNguyenGame& tn)
    : taiNguyen_(tn)
{
}

bool ManHinhGioiThieu::ve(Font fontTieuDe, Font fontNoiDung, const BanDich& d)
{
    const int rong = GetScreenWidth();
    const int cao = GetScreenHeight();
    veNenGiuMatNhanVat(taiNguyen_.nenGiaoDien());

    const Rectangle bang = boCucBang(rong, cao);
    const Texture2D& anhBang = taiNguyen_.bangGiay();
    DrawTexturePro(anhBang, { 0, 0, static_cast<float>(anhBang.width), static_cast<float>(anhBang.height) },
        bang, {}, 0.0f, Color{ 238, 238, 238, 255 });

    const char* tieuDe = d.lay(KhoaChu::GioiThieu);
    const float coTieuDe = coChuVuaKhung(fontTieuDe, tieuDe,
        std::clamp(rong * 0.047f, 34.0f, 66.0f), bang.width * 0.86f, 28.0f);
    const float xTieuDe = bang.x + (bang.width - Ui::rongChu(fontTieuDe, tieuDe, coTieuDe)) * 0.5f;
    const float yTieuDe = std::max(18.0f, bang.y - coTieuDe - 13.0f);
    Ui::veChu(fontTieuDe, tieuDe, xTieuDe + 3.0f, yTieuDe + 4.0f, coTieuDe, Color{ 0, 0, 0, 185 });
    Ui::veChu(fontTieuDe, tieuDe, xTieuDe, yTieuDe, coTieuDe, Color{ 246, 243, 229, 255 });

    const float leX = bang.width * (rong < 700 ? 0.085f : 0.105f);
    const float noiDungRong = bang.width - leX * 2.0f;
    const float tren = bang.y + bang.height * 0.15f;
    const float caoKhoi = bang.height * 0.72f;
    const float coTieuMuc = std::clamp(bang.height * 0.082f, 25.0f, 39.0f);
    const float coNoiDungMongMuon = std::clamp(bang.height * 0.058f, 19.0f, 29.0f);
    const Color mauTieuMuc{ 22, 20, 20, 255 };
    const Color mauNoiDung{ 35, 32, 31, 255 };

    const char* nhom = d.lay(KhoaChu::NhomThucHien);
    const float coNhom = coChuVuaKhung(fontTieuDe, nhom, coTieuMuc, noiDungRong, 21.0f);
    Ui::veChu(fontTieuDe, nhom,
        bang.x + leX + (noiDungRong - Ui::rongChu(fontTieuDe, nhom, coNhom)) * 0.5f,
        tren, coNhom, mauTieuMuc);

    const std::string giangVien = std::string(d.lay(KhoaChu::GiangVienHuongDan)) + ": Trương Toàn Thịnh";
    const float coGiangVien = coChuVuaKhung(fontNoiDung, giangVien, coNoiDungMongMuon,
        noiDungRong, 15.0f);
    Ui::veChu(fontNoiDung, giangVien.c_str(),
        bang.x + leX + (noiDungRong - Ui::rongChu(fontNoiDung, giangVien.c_str(), coGiangVien)) * 0.5f,
        tren + caoKhoi * 0.20f, coGiangVien, mauNoiDung);

    const char* thanhVien = d.lay(KhoaChu::ThanhVien);
    const float coThanhVien = coChuVuaKhung(fontTieuDe, thanhVien, coTieuMuc * 0.92f,
        noiDungRong, 21.0f);
    Ui::veChu(fontTieuDe, thanhVien,
        bang.x + leX + (noiDungRong - Ui::rongChu(fontTieuDe, thanhVien, coThanhVien)) * 0.5f,
        tren + caoKhoi * 0.39f, coThanhVien, mauTieuMuc);

    for (std::size_t i = 0; i < ThanhVienNhom.size(); ++i)
    {
        const char* ten = ThanhVienNhom[i];
        const float coTen = coChuVuaKhung(fontNoiDung, ten, coNoiDungMongMuon,
            noiDungRong, 15.0f);
        const float y = tren + caoKhoi * (0.58f + static_cast<float>(i) * 0.15f);
        Ui::veChu(fontNoiDung, ten,
            bang.x + leX + (noiDungRong - Ui::rongChu(fontNoiDung, ten, coTen)) * 0.5f,
            y, coTen, mauNoiDung);
    }

    const bool bamQuayLai = NutQuayLai::ve(taiNguyen_.muiTenQuayLai(), fontNoiDung, d);
    return bamQuayLai || IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_BACKSPACE);
}
