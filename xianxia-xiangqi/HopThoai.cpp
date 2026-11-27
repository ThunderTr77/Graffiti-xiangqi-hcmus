#include "HopThoai.h"

#include "TaiNguyenGame.h"
#include "UiDungChung.h"

#include <algorithm>

namespace
{
const TaiNguyenGame* TaiNguyen = nullptr;

Rectangle khungHopThoai(int soNut = 2)
{
    const float rong = std::min(GetScreenWidth() - 24.0f,
        std::clamp(GetScreenWidth() * 0.70f, 330.0f, 760.0f));
    const float caoMongMuon = GetScreenWidth() < 700 && soNut >= 3 ? 300.0f :
        std::clamp(GetScreenHeight() * 0.46f, 280.0f, 390.0f);
    const float cao = std::min(GetScreenHeight() - 24.0f, caoMongMuon);
    return { (GetScreenWidth() - rong) * 0.5f, (GetScreenHeight() - cao) * 0.5f, rong, cao };
}

void veNenHopThoai(Rectangle khung)
{
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Color{ 3, 4, 7, 185 });
    DrawRectangle(static_cast<int>(khung.x + 8), static_cast<int>(khung.y + 10),
        static_cast<int>(khung.width), static_cast<int>(khung.height), Color{ 0, 0, 0, 130 });
    if (!TaiNguyen || !Ui::veKhung9(TaiNguyen->tamBeTongConcept(), khung, WHITE, 0.11f))
        DrawRectangle(static_cast<int>(khung.x), static_cast<int>(khung.y),
            static_cast<int>(khung.width), static_cast<int>(khung.height), Color{ 52, 53, 54, 250 });
    if (TaiNguyen)
    {
        const float rongTape = std::clamp(khung.width * 0.16f, 65.0f, 90.0f);
        Ui::veBangKeo(TaiNguyen->bangKeoConcept(),
            { khung.x + (khung.width - rongTape) * 0.5f, khung.y - 10.0f, rongTape, 32.0f }, WHITE, -1.5f);
    }
}

float coChuVua(Font font, const char* text, float co, float rong)
{
    const float doRong = Ui::rongChu(font, text, co);
    if (doRong <= rong || doRong <= 0.0f) return co;
    return std::max(12.0f, co * rong / doRong);
}

Rectangle khungNut(Rectangle khung, int chiSo, int soNut)
{
    if (GetScreenWidth() < 700 && soNut >= 3)
    {
        const float cao = 46.0f;
        const float khoang = 6.0f;
        const float rong = khung.width - 70.0f;
        const float yDau = khung.y + khung.height - 24.0f - soNut * cao - (soNut - 1) * khoang;
        return { khung.x + (khung.width - rong) * 0.5f,
            yDau + chiSo * (cao + khoang), rong, cao };
    }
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

bool veNutHopThoai(Font font, Rectangle r, const char* text, bool chon, int kieu)
{
    if (!TaiNguyen) return Ui::veNut(font, r, text, chon,
        kieu == 2 ? Color{ 225, 72, 65, 255 } : Color{ 83, 193, 182, 255 });
    const Texture2D& texture = kieu == 0 ? TaiNguyen->nutLuuConcept() :
        (kieu == 1 ? TaiNguyen->nutMacDinhConcept() : TaiNguyen->nutXinThuaConcept());
    if (texture.id == 0) return Ui::veNut(font, r, text, chon,
        kieu == 2 ? Color{ 225, 72, 65, 255 } : Color{ 83, 193, 182, 255 });
    const bool hover = CheckCollisionPointRec(GetMousePosition(), r);
    DrawTexturePro(texture, { 0, 0, static_cast<float>(texture.width), static_cast<float>(texture.height) },
        r, {}, 0.0f, WHITE);
    if (hover || chon)
        DrawLineEx({ r.x + 7, r.y + 2 }, { r.x + r.width - 7, r.y - 1 },
            chon ? 5.0f : 3.0f, Color{ 255, 237, 129, 245 });
    const Rectangle vungChu = kieu == 0
        ? Rectangle{ r.x + r.width * 0.08f, r.y + r.height * 0.16f, r.width * 0.70f, r.height * 0.68f }
        : (kieu == 1
            ? Rectangle{ r.x + r.width * 0.31f, r.y + r.height * 0.16f, r.width * 0.61f, r.height * 0.68f }
            : Rectangle{ r.x + r.width * 0.24f, r.y + r.height * 0.16f, r.width * 0.66f, r.height * 0.68f });
    const float co = Ui::coChuVuaKhung(font, text, std::clamp(r.height * 0.42f, 16.0f, 22.0f), vungChu.width - 6.0f, 12.0f);
    Ui::veChuVien(font, text, vungChu.x + (vungChu.width - Ui::rongChu(font, text, co)) * 0.5f,
        vungChu.y + (vungChu.height - co) * 0.44f, co, Ui::TrangKem,
        Ui::DenBong, 1.5f);
    return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}
}

void HopThoai::datTaiNguyen(const TaiNguyenGame* taiNguyen) { TaiNguyen = taiNguyen; }

std::optional<int> HopThoai::veXacNhan(Font tieuDe, Font noiDung, const BanDich& d,
    KhoaChu tieuDeKhoa, const std::string& noiDungText, const std::vector<KhoaChu>& nut, int& mucChon)
{
    if (nut.empty()) return 0;
    mucChon = std::clamp(mucChon, 0, static_cast<int>(nut.size()) - 1);
    const Rectangle khung = khungHopThoai(static_cast<int>(nut.size()));
    veNenHopThoai(khung);

    const char* nhanTieuDe = d.lay(tieuDeKhoa);
    const float coTieuDe = coChuVua(tieuDe, nhanTieuDe,
        std::clamp(khung.height * 0.12f, 30.0f, 46.0f), khung.width - 48.0f);
    Ui::veChuVien(tieuDe, nhanTieuDe,
        khung.x + (khung.width - Ui::rongChu(tieuDe, nhanTieuDe, coTieuDe)) * 0.5f,
        khung.y + 22.0f, coTieuDe, Color{ 248, 244, 225, 255 }, BLACK, 2.0f);

    if (noiDungText != nhanTieuDe)
    {
        const float coNoiDung = coChuVua(noiDung, noiDungText.c_str(),
            std::clamp(khung.height * 0.075f, 20.0f, 27.0f), khung.width - 64.0f);
        Ui::veChuVien(noiDung, noiDungText.c_str(),
            khung.x + (khung.width - Ui::rongChu(noiDung, noiDungText.c_str(), coNoiDung)) * 0.5f,
            khung.y + 116.0f, coNoiDung, Color{ 247, 244, 229, 255 }, BLACK, 1.5f);
    }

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
        if (veNutHopThoai(noiDung, vungNut, d.lay(nut[i]), mucChon == i,
            i == static_cast<int>(nut.size()) - 1 ? 2 : (i == 0 ? 0 : 1)))
            return i;
    }
    return std::nullopt;
}

std::optional<bool> HopThoai::veNhapTen(Font tieuDe, Font noiDung, const BanDich& d,
    KhoaChu tieuDeKhoa, std::string& ten, bool& dangChonMacDinh, std::size_t toiDaKyTu)
{
    const Rectangle khung = khungHopThoai();
    veNenHopThoai(khung);
    const char* nhanTieuDe = d.lay(tieuDeKhoa);
    const float coTieuDe = coChuVua(tieuDe, nhanTieuDe,
        std::clamp(khung.height * 0.12f, 30.0f, 46.0f), khung.width - 48.0f);
    Ui::veChuVien(tieuDe, nhanTieuDe,
        khung.x + (khung.width - Ui::rongChu(tieuDe, nhanTieuDe, coTieuDe)) * 0.5f,
        khung.y + 22.0f, coTieuDe, Color{ 248, 244, 225, 255 }, BLACK, 2.0f);

    const Rectangle oNhap{ khung.x + 34.0f, khung.y + 112.0f, khung.width - 68.0f, 62.0f };
    if (!TaiNguyen || !Ui::veKhung9(TaiNguyen->theGiayConcept(), oNhap, WHITE, 0.16f))
        DrawRectangle(static_cast<int>(oNhap.x), static_cast<int>(oNhap.y),
            static_cast<int>(oNhap.width), static_cast<int>(oNhap.height), Color{ 255, 255, 252, 255 });
    DrawRectangleRec({ oNhap.x + 9.0f, oNhap.y + 10.0f, oNhap.width - 18.0f, oNhap.height - 20.0f },
        Color{ 247, 243, 226, 250 });
    if (TaiNguyen)
        Ui::veBangKeo(TaiNguyen->bangKeoConcept(),
            { oNhap.x + 14.0f, oNhap.y - 8.0f, 62.0f, 26.0f }, WHITE, -2.0f);
    const char* hienThi = ten.empty() ? d.lay(KhoaChu::TenVanMacDinh) : ten.c_str();
    const Color mau = ten.empty() ? Color{ 116, 112, 106, 255 } : Color{ 27, 27, 29, 255 };
    const float coTen = coChuVua(noiDung, hienThi, 23.0f, oNhap.width - 24.0f);
    Ui::veChu(noiDung, hienThi, oNhap.x + 12.0f, oNhap.y + (oNhap.height - coTen) * 0.47f, coTen, mau);
    if (dangChonMacDinh)
        DrawRectangleLinesEx({ oNhap.x + 5.0f, oNhap.y + 5.0f, oNhap.width - 10.0f, oNhap.height - 10.0f },
            2.0f, Color{ 32, 175, 196, 235 });

    if ((IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL)) && IsKeyPressed(KEY_A))
        dangChonMacDinh = true;
    if (IsKeyPressed(KEY_DELETE))
    {
        ten.clear();
        dangChonMacDinh = false;
    }
    for (int codepoint = GetCharPressed(); codepoint > 0; codepoint = GetCharPressed())
    {
        if (codepoint < 32) continue;
        if (dangChonMacDinh)
        {
            ten.clear();
            dangChonMacDinh = false;
        }
        if (static_cast<std::size_t>(GetCodepointCount(ten.c_str())) >= toiDaKyTu) continue;
        int soByte = 0;
        const char* utf8 = CodepointToUTF8(codepoint, &soByte);
        if (utf8 && soByte > 0) ten.append(utf8, soByte);
    }
    if (IsKeyPressed(KEY_BACKSPACE))
    {
        if (dangChonMacDinh)
        {
            ten.clear();
            dangChonMacDinh = false;
        }
        else xoaKyTuCuoi(ten);
    }
    if (IsKeyPressed(KEY_ESCAPE)) return false;
    if ((IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) && !ten.empty()) return true;

    const Rectangle nutHuy = khungNut(khung, 0, 2);
    const Rectangle nutXacNhan = khungNut(khung, 1, 2);
    if (veNutHopThoai(noiDung, nutHuy, d.lay(KhoaChu::Huy), false, 2)) return false;
    if (veNutHopThoai(noiDung, nutXacNhan, d.lay(KhoaChu::ApDung), !ten.empty(), 0) && !ten.empty()) return true;
    return std::nullopt;
}
