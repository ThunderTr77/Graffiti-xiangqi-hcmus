#include "HopThoai.h"

#include "UiDungChung.h"

#include <algorithm>

namespace
{
Rectangle khungHopThoai()
{
    const float rong = std::clamp(GetScreenWidth() * 0.70f, 330.0f, 760.0f);
    const float cao = std::clamp(GetScreenHeight() * 0.46f, 280.0f, 390.0f);
    return { (GetScreenWidth() - rong) * 0.5f, (GetScreenHeight() - cao) * 0.5f, rong, cao };
}

void veNenHopThoai(Rectangle khung)
{
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Color{ 3, 4, 7, 185 });
    DrawRectangleRounded({ khung.x + 8.0f, khung.y + 10.0f, khung.width, khung.height },
        0.08f, 10, Color{ 0, 0, 0, 145 });
    DrawRectangleRounded(khung, 0.08f, 10, Color{ 244, 240, 225, 255 });
    DrawRectangleRoundedLinesEx(khung, 0.08f, 10, 4.0f, Color{ 18, 20, 22, 255 });
    DrawLineEx({ khung.x + 24.0f, khung.y + 78.0f },
        { khung.x + khung.width - 24.0f, khung.y + 78.0f }, 4.0f, Color{ 200, 243, 29, 255 });
}

float coChuVua(Font font, const char* text, float co, float rong)
{
    const float doRong = Ui::rongChu(font, text, co);
    if (doRong <= rong || doRong <= 0.0f) return co;
    return std::max(15.0f, co * rong / doRong);
}

Rectangle khungNut(Rectangle khung, int chiSo, int soNut)
{
    const float khoang = 12.0f;
    const float le = 24.0f;
    const float rong = (khung.width - le * 2.0f - khoang * (soNut - 1)) / std::max(1, soNut);
    return { khung.x + le + chiSo * (rong + khoang), khung.y + khung.height - 76.0f, rong, 50.0f };
}

void xoaKyTuCuoi(std::string& text)
{
    if (text.empty()) return;
    do
    {
        text.pop_back();
    } while (!text.empty() && (static_cast<unsigned char>(text.back()) & 0xC0) == 0x80);
}
}

std::optional<int> HopThoai::veXacNhan(Font tieuDe, Font noiDung, const BanDich& d,
    KhoaChu tieuDeKhoa, const std::string& noiDungText, const std::vector<KhoaChu>& nut, int& mucChon)
{
    if (nut.empty()) return 0;
    mucChon = std::clamp(mucChon, 0, static_cast<int>(nut.size()) - 1);
    const Rectangle khung = khungHopThoai();
    veNenHopThoai(khung);

    const char* nhanTieuDe = d.lay(tieuDeKhoa);
    const float coTieuDe = coChuVua(tieuDe, nhanTieuDe,
        std::clamp(khung.height * 0.12f, 30.0f, 46.0f), khung.width - 48.0f);
    Ui::veChu(tieuDe, nhanTieuDe,
        khung.x + (khung.width - Ui::rongChu(tieuDe, nhanTieuDe, coTieuDe)) * 0.5f,
        khung.y + 20.0f, coTieuDe, Color{ 20, 20, 22, 255 });

    const float coNoiDung = coChuVua(noiDung, noiDungText.c_str(),
        std::clamp(khung.height * 0.075f, 20.0f, 27.0f), khung.width - 64.0f);
    Ui::veChu(noiDung, noiDungText.c_str(),
        khung.x + (khung.width - Ui::rongChu(noiDung, noiDungText.c_str(), coNoiDung)) * 0.5f,
        khung.y + 116.0f, coNoiDung, Color{ 38, 37, 37, 255 });

    if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A))
        mucChon = (mucChon + static_cast<int>(nut.size()) - 1) % static_cast<int>(nut.size());
    if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D))
        mucChon = (mucChon + 1) % static_cast<int>(nut.size());
    if (IsKeyPressed(KEY_ESCAPE)) return static_cast<int>(nut.size()) - 1;
    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) return mucChon;

    for (int i = 0; i < static_cast<int>(nut.size()); ++i)
    {
        const Rectangle vungNut = khungNut(khung, i, static_cast<int>(nut.size()));
        const bool hover = CheckCollisionPointRec(GetMousePosition(), vungNut);
        if (hover) mucChon = i;
        if (Ui::veNut(noiDung, vungNut, d.lay(nut[i]), mucChon == i,
            i == static_cast<int>(nut.size()) - 1 ? Color{ 225, 72, 65, 255 } : Color{ 83, 193, 182, 255 }))
            return i;
    }
    return std::nullopt;
}

std::optional<bool> HopThoai::veNhapTen(Font tieuDe, Font noiDung, const BanDich& d,
    KhoaChu tieuDeKhoa, std::string& ten, std::size_t toiDaKyTu)
{
    const Rectangle khung = khungHopThoai();
    veNenHopThoai(khung);
    const char* nhanTieuDe = d.lay(tieuDeKhoa);
    const float coTieuDe = coChuVua(tieuDe, nhanTieuDe,
        std::clamp(khung.height * 0.12f, 30.0f, 46.0f), khung.width - 48.0f);
    Ui::veChu(tieuDe, nhanTieuDe,
        khung.x + (khung.width - Ui::rongChu(tieuDe, nhanTieuDe, coTieuDe)) * 0.5f,
        khung.y + 20.0f, coTieuDe, Color{ 20, 20, 22, 255 });

    const Rectangle oNhap{ khung.x + 34.0f, khung.y + 112.0f, khung.width - 68.0f, 62.0f };
    DrawRectangleRounded(oNhap, 0.12f, 8, Color{ 255, 255, 252, 255 });
    DrawRectangleRoundedLinesEx(oNhap, 0.12f, 8, 3.0f, Color{ 32, 35, 38, 255 });
    const char* hienThi = ten.empty() ? d.lay(KhoaChu::TenVanMacDinh) : ten.c_str();
    const Color mau = ten.empty() ? Color{ 116, 112, 106, 255 } : Color{ 27, 27, 29, 255 };
    const float coTen = coChuVua(noiDung, hienThi, 23.0f, oNhap.width - 24.0f);
    Ui::veChu(noiDung, hienThi, oNhap.x + 12.0f, oNhap.y + (oNhap.height - coTen) * 0.47f, coTen, mau);

    for (int codepoint = GetCharPressed(); codepoint > 0; codepoint = GetCharPressed())
    {
        if (codepoint < 32 || static_cast<std::size_t>(GetCodepointCount(ten.c_str())) >= toiDaKyTu) continue;
        int soByte = 0;
        const char* utf8 = CodepointToUTF8(codepoint, &soByte);
        if (utf8 && soByte > 0) ten.append(utf8, soByte);
    }
    if (IsKeyPressed(KEY_BACKSPACE)) xoaKyTuCuoi(ten);
    if (IsKeyPressed(KEY_ESCAPE)) return false;
    if ((IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) && !ten.empty()) return true;

    const Rectangle nutHuy = khungNut(khung, 0, 2);
    const Rectangle nutXacNhan = khungNut(khung, 1, 2);
    if (Ui::veNut(noiDung, nutHuy, d.lay(KhoaChu::Huy), false, Color{ 225, 72, 65, 255 })) return false;
    if (Ui::veNut(noiDung, nutXacNhan, d.lay(KhoaChu::ApDung), !ten.empty(),
        Color{ 83, 193, 182, 255 }) && !ten.empty()) return true;
    return std::nullopt;
}
