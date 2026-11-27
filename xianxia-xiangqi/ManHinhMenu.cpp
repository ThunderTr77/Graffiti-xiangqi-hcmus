#include "ManHinhMenu.h"

#include "GiaoDienGraffiti.h"
#include "NutQuayLai.h"
#include "UiDungChung.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>

namespace Ui
{
static void veChuCat(Font font, const char* text, Rectangle khung, float coMongMuon,
    Color mau, Color vien, float doDay)
{
    const float co = std::min(khung.height,
        coChuVuaKhung(font, text, coMongMuon, std::max(1.0f, khung.width), 11.0f));
    const float rong = rongChu(font, text, co);
    veChuVien(font, text, khung.x + (khung.width - rong) * 0.5f,
        khung.y + (khung.height - co) * 0.47f, co, mau, vien, doDay);
}
}

namespace
{
Rectangle khungNguonNut(const Texture2D& texture);

struct BoCucMenuChinh
{
    float x;
    float yDau;
    float rong;
    float cao;
    float khoang;
    float yTieuDe;
};

BoCucMenuChinh boCucMenuChinh(int w, int h)
{
    const bool hep = w < 700;
    const float le = hep ? 12.0f : std::clamp(w * 0.045f, 28.0f, std::max(28.0f, 54.0f));
    const float yDau = hep
        ? std::clamp(h * 0.18f, 138.0f, std::max(138.0f, 158.0f))
        : std::clamp(h * 0.18f, 92.0f, std::max(92.0f, 145.0f));
    const float khoang = std::clamp(h * 0.009f, 5.0f, std::max(5.0f, 8.0f));
    const float leDuoi = std::clamp(h * 0.026f, 12.0f, std::max(12.0f, 26.0f));
    const float caoCoThe = (h - yDau - leDuoi - khoang * 5.0f) /
        static_cast<float>(static_cast<int>(MucMenuChinh::SoLuong));
    const float caoMongMuon = std::clamp(caoCoThe, hep ? 50.0f : 52.0f,
        std::max(52.0f, hep ? 72.0f : 78.0f));
    constexpr float TyLeNut = 3.1f;
    const float rong = std::min(w - le * 2.0f, caoMongMuon * TyLeNut);
    const float cao = rong / TyLeNut;
    const float x = hep ? (w - rong) * 0.5f : w - rong - le;
    return { x, yDau, rong, cao, khoang,
        hep ? 34.0f : std::clamp(h * 0.065f, 34.0f, std::max(34.0f, 60.0f)) };
}

Rectangle khungNutMenuChinh(int w, int h, int i)
{
    const BoCucMenuChinh boCuc = boCucMenuChinh(w, h);
    return { boCuc.x, boCuc.yDau + i * (boCuc.cao + boCuc.khoang),
        boCuc.rong, boCuc.cao };
}

Rectangle khungNutMenu(int w, int h, int i)
{
    const bool hep = w < 700;
    const float rong = hep ? std::max(180.0f, w - 32.0f) : std::clamp(w * 0.285f, 305.0f, std::max(305.0f, 420.0f));
    const float cao = std::clamp(h * 0.102f, 68.0f, std::max(68.0f, 92.0f));
    const float khoang = std::clamp(h * 0.016f, 9.0f, std::max(9.0f, 14.0f));
    const float x = hep ? (w - rong) * 0.5f : w - rong - std::clamp(w * 0.045f, 28.0f, std::max(28.0f, 54.0f));
    const float yDau = std::clamp(h * 0.205f, 145.0f, std::max(145.0f, 190.0f));
    return { x, yDau + i * (cao + khoang), rong, cao };
}

Rectangle khungNhapTen(int w, int h, int i)
{
    const Rectangle neo = khungNutMenu(w, h, 0);
    const float y = (w < 700 ? 84.0f : std::clamp(h * 0.128f, 86.0f, 112.0f)) + i * 48.0f;
    return { neo.x + 12.0f, y, neo.width - 24.0f, 39.0f };
}

void themKyTu(std::string& text, int codepoint)
{
    if (codepoint < 32 || text.size() >= 36) return;
    int doDai = 0;
    const char* utf8 = CodepointToUTF8(codepoint, &doDai);
    if (utf8 && doDai > 0 && text.size() + doDai <= 36) text.append(utf8, doDai);
}

Rectangle khungNguonNut(const Texture2D& texture)
{
    constexpr float TyLeNut = 3.1f;
    const float rongNguon = std::min(static_cast<float>(texture.width), texture.height * TyLeNut);
    const float caoNguon = std::min(static_cast<float>(texture.height), texture.width / TyLeNut);
    return { (texture.width - rongNguon) * 0.5f, (texture.height - caoNguon) * 0.5f,
        rongNguon, caoNguon };
}

float gioiHanMenu(float giaTri, float thap, float cao)
{
    return std::clamp(giaTri, thap, std::max(thap, cao));
}

}

ManHinhMenuUi::ManHinhMenuUi(const TaiNguyenGame& taiNguyen) : taiNguyen_(taiNguyen) {}
void ManHinhMenuUi::datSkinBanCo(SkinBanCo skin) { skinBanCo_ = skin; }

void ManHinhMenuUi::veCanhMenu() const
{
    const int w = GetScreenWidth(), h = GetScreenHeight();
    const bool dungHeroDoc = w < 700 && taiNguyen_.nenMenuHeroDoc().id != 0;
    const bool dungHeroNgang = !dungHeroDoc && taiNguyen_.nenMenuHero().id != 0;
    const Texture2D& hero = dungHeroDoc ? taiNguyen_.nenMenuHeroDoc() :
        (dungHeroNgang ? taiNguyen_.nenMenuHero() : taiNguyen_.canhMenu());
    if (hero.id != 0)
        Ui::veNenPhuKin(hero, BLANK);
    else
        ClearBackground(GiaoDien::Than);
}

bool ManHinhMenuUi::veNutAnh(Font font, const Texture2D& texture, Rectangle dich,
    const char* nhan, bool dangChon, bool huyHieuThongTin) const
{
    const bool hover = CheckCollisionPointRec(GetMousePosition(), dich);
    DrawTexturePro(texture, khungNguonNut(texture),
        dich, {}, 0, WHITE);
    const Rectangle vienKhung{ dich.x + 1.0f, dich.y + 1.0f,
        dich.width - 2.0f, dich.height - 2.0f };
    DrawRectangleLinesEx(vienKhung, 2.0f, Color{ 17, 17, 18, 225 });
    if (huyHieuThongTin)
    {
        const Vector2 tam{ dich.x + dich.width * 0.175f, dich.y + dich.height * 0.50f };
        const float banKinh = dich.height * 0.27f;
        DrawCircleV(tam, banKinh + 4.0f, Color{ 14, 15, 17, 245 });
        DrawCircleV(tam, banKinh, Color{ 18, 202, 193, 235 });
        DrawCircleLinesV(tam, banKinh, Color{ 255, 248, 220, 255 });
        const float coI = dich.height * 0.44f;
        Ui::veChuVien(font, "i", tam.x - Ui::rongChu(font, "i", coI) * 0.5f,
            tam.y - coI * 0.52f, coI, Color{ 248, 245, 230, 255 }, Color{ 8, 9, 11, 255 }, 1.5f);
    }
    const float rongOIcon = dich.height;
    const float xChu = dich.x + rongOIcon + 10.0f;
    const Rectangle vungChu{ xChu, dich.y + dich.height * 0.08f,
        std::max(1.0f, dich.x + dich.width - 10.0f - xChu), dich.height * 0.84f };
    if (hover || dangChon)
    {
        const Color net = dangChon ? Color{ 255, 238, 135, 255 } : Color{ 255, 248, 198, 225 };
        DrawRectangleLinesEx(dich, dangChon ? 3.0f : 2.0f, net);
    }
    float co = std::clamp(dich.height * 0.34f, 15.0f, std::max(15.0f, 31.0f));
    const float rongChoPhep = std::max(1.0f, vungChu.width - 12.0f);
    const float rongBanDau = Ui::rongChu(font, nhan, co);
    if (rongBanDau > rongChoPhep) co = std::max(11.0f, co * rongChoPhep / rongBanDau);
    Ui::veChuVien(font, nhan,
        vungChu.x + (vungChu.width - Ui::rongChu(font, nhan, co)) * 0.5f,
        vungChu.y + (vungChu.height - co) * 0.47f, co,
        Color{ 18, 18, 19, 255 }, Color{ 248, 245, 230, 180 }, 1.0f);
    return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

std::optional<int> ManHinhMenuUi::veMenuChinh(Font fontTieuDe, Font font, const BanDich& d,
    int mucChon, bool coVanLuu) const
{
    (void)font;
    (void)coVanLuu;
    veCanhMenu();
    const int w = GetScreenWidth(), h = GetScreenHeight();
    const BoCucMenuChinh boCuc = boCucMenuChinh(w, h);

    const Rectangle nutDau = khungNutMenuChinh(w, h, 0);
    if (w < 700)
    {
        const int xPhu = static_cast<int>(std::max(0.0f, nutDau.x - 12.0f));
        const int rongPhu = static_cast<int>(std::min(static_cast<float>(w),
            nutDau.x + nutDau.width + 12.0f)) - xPhu;
        DrawRectangleGradientV(xPhu, 0, rongPhu, h,
            Color{ 7, 8, 9, 0 }, Color{ 7, 8, 9, 200 });
    }
    else
    {
        const int xPhu = static_cast<int>(std::max(0.0f, boCuc.x - 30.0f));
        DrawRectangleGradientH(xPhu, 0, w - xPhu, h,
            Color{ 7, 8, 9, 0 }, Color{ 7, 8, 9, 204 });
    }

    const char* title = d.lay(KhoaChu::TieuDe);
    const float coTieuDeMongMuon = gioiHanMenu(h * (w < 700 ? 0.058f : 0.078f),
        w < 300 ? 32.0f : 34.0f, w < 700 ? 50.0f : 68.0f);
    const float xTheTieuDe = std::max(8.0f, boCuc.x - (w < 700 ? 4.0f : 12.0f));
    const float rongTheTieuDe = std::min(static_cast<float>(w) - 8.0f - xTheTieuDe,
        boCuc.rong + (w < 700 ? 8.0f : 24.0f));
    const float yTheTieuDe = std::max(8.0f, boCuc.yTieuDe - 10.0f);
    const float caoTheTieuDe = std::min(boCuc.yDau - yTheTieuDe - 18.0f,
        coTieuDeMongMuon + 22.0f);
    const Rectangle theTieuDe{ xTheTieuDe, yTheTieuDe, rongTheTieuDe, caoTheTieuDe };
    GiaoDien::veToGiay(theTieuDe, GiaoDien::Kem, true, -1.0f);

    const Rectangle noiDungTieuDe{ theTieuDe.x + 8.0f, theTieuDe.y + 8.0f,
        theTieuDe.width - 16.0f, theTieuDe.height - 16.0f };
    const Texture2D& logoXiangqi = taiNguyen_.logoXiangqi();
    const bool coLogoXiangqi = logoXiangqi.id != 0;
    const float canhLogo = coLogoXiangqi
        ? std::min(noiDungTieuDe.height, coTieuDeMongMuon * 0.82f) : 0.0f;
    const float khoangLogo = coLogoXiangqi ? (w < 300 ? 6.0f : 8.0f) : 0.0f;
    const Rectangle vungChuTieuDe{ noiDungTieuDe.x + canhLogo + khoangLogo,
        noiDungTieuDe.y, std::max(1.0f, noiDungTieuDe.width - canhLogo - khoangLogo),
        noiDungTieuDe.height };
    if (coLogoXiangqi)
        DrawTexturePro(logoXiangqi,
            { 0, 0, static_cast<float>(logoXiangqi.width), static_cast<float>(logoXiangqi.height) },
            { noiDungTieuDe.x, noiDungTieuDe.y + (noiDungTieuDe.height - canhLogo) * 0.5f,
                canhLogo, canhLogo },
            {}, 0.0f, WHITE);
    Ui::veChuCat(fontTieuDe, title, vungChuTieuDe, coTieuDeMongMuon,
        GiaoDien::Muc, GiaoDien::Kem, w < 700 ? 1.2f : 1.8f);
    GiaoDien::veGachTay(
        { vungChuTieuDe.x + 2.0f, theTieuDe.y + theTieuDe.height - 9.0f },
        { vungChuTieuDe.x + vungChuTieuDe.width - 2.0f,
            theTieuDe.y + theTieuDe.height - 10.5f },
        GiaoDien::Chanh, w < 700 ? 3.5f : 5.0f);

    const KhoaChu nhan[] = { KhoaChu::VanMoi, KhoaChu::LichSuVan, KhoaChu::MoHuongDan,
        KhoaChu::CaiDat, KhoaChu::GioiThieu, KhoaChu::Thoat };
    const Texture2D* texture[] = { &taiNguyen_.nutMenuPlay(), &taiNguyen_.nutMenuLoad(),
        &taiNguyen_.nutMenuGuide(), &taiNguyen_.nutMenuSetting(),
        &taiNguyen_.nutMenuSetting(), &taiNguyen_.nutMenuExit() };
    for (int i = 0; i < static_cast<int>(MucMenuChinh::SoLuong); ++i)
    {
        Rectangle nut = nutDau;
        nut.y += i * (boCuc.cao + boCuc.khoang);
        const bool dangChon = mucChon == i;
        const bool bam = veNutAnh(fontTieuDe, *texture[i], nut, d.lay(nhan[i]),
            dangChon, i == static_cast<int>(MucMenuChinh::GioiThieu));
        if (bam) return i;
    }
    return std::nullopt;
}

std::optional<int> ManHinhMenuUi::veChonVan(Font fontTieuDe, Font font, const BanDich& d, int mucChon,
    CheDoChoi cheDo, CauHinhCo cauHinh, std::string& tenDo, std::string& tenXanh,
    int& oNhapTen) const
{
    return veChonVan(fontTieuDe, font, d, mucChon, cheDo, cauHinh, tenDo, tenXanh,
        oNhapTen, mucDoMayTam_);
}

std::optional<int> ManHinhMenuUi::veChonVan(Font fontTieuDe, Font font, const BanDich& d, int mucChon,
    CheDoChoi cheDo, CauHinhCo cauHinh, std::string& tenDo, std::string& tenXanh,
    int& oNhapTen, MucDoMay& mucDoMay) const
{
    veCanhMenu();
    const int w = GetScreenWidth(), h = GetScreenHeight();
    const bool hep = w < 700;
    const Rectangle panel{ hep ? 8.0f : w * 0.05f, hep ? 8.0f : 22.0f,
        hep ? w - 16.0f : w * 0.90f, hep ? h - 72.0f : h - 72.0f };
    if (!Ui::veKhung9(taiNguyen_.tamBeTongConcept(), panel, Color{ 255, 255, 255, 247 }, 0.10f))
        DrawRectangleRec(panel, Color{ 24, 25, 27, 244 });
    const char* title = d.lay(KhoaChu::VanMoi);
    const float coTieuDe = hep ? 29.0f : 43.0f;
    Ui::veChuVien(fontTieuDe, title,
        (w - Ui::rongChu(fontTieuDe, title, coTieuDe)) * 0.5f,
        panel.y + (hep ? 18.0f : 20.0f), coTieuDe, Color{ 248, 242, 218, 255 }, BLACK, 2.0f);

    const float le = hep ? 18.0f : 42.0f;
    const float khoangThe = hep ? 8.0f : 18.0f;
    const float rongThe = hep ? panel.width - le * 2.0f : (panel.width - le * 2.0f - khoangThe) * 0.5f;
    const float caoThe = hep ? 112.0f : (cheDo == CheDoChoi::HaiNguoi ? 170.0f : 135.0f);
    const float yThe = panel.y + (hep ? 58.0f : (cheDo == CheDoChoi::HaiNguoi
        ? std::max(68.0f, (panel.height - 358.0f) * 0.45f)
        : std::max(64.0f, (panel.height - 431.0f) * 0.38f)));
    const Rectangle thePvp{ panel.x + le, yThe, rongThe, caoThe };
    const Rectangle theMay{ hep ? panel.x + le : thePvp.x + rongThe + khoangThe,
        hep ? yThe + caoThe + khoangThe : yThe, rongThe, caoThe };
    const std::array<Rectangle, 2> cacThe{ thePvp, theMay };
    const std::array<const Texture2D*, 2> anhThe{ &taiNguyen_.thePvpConcept(), &taiNguyen_.theMayConcept() };
    for (int i = 0; i < 2; ++i)
    {
        const bool chon = (i == 0) == (cheDo == CheDoChoi::HaiNguoi);
        const bool hover = CheckCollisionPointRec(GetMousePosition(), cacThe[i]);
        Rectangle dichThe = cacThe[i];
        if (chon)
        {
            const float them = hep ? 4.0f : 7.0f;
            dichThe = { dichThe.x - them, dichThe.y - them * 0.55f,
                dichThe.width + them * 2.0f, dichThe.height + them * 1.1f };
        }
        if (anhThe[i]->id != 0)
            DrawTexturePro(*anhThe[i], { 0, 0, static_cast<float>(anhThe[i]->width), static_cast<float>(anhThe[i]->height) },
                { dichThe.x + dichThe.width * 0.5f, dichThe.y + dichThe.height * 0.5f,
                    dichThe.width, dichThe.height }, { dichThe.width * 0.5f, dichThe.height * 0.5f },
                chon ? (i == 0 ? -0.8f : 0.8f) : 0.0f,
                chon ? WHITE : Color{ 125, 128, 130, 210 });
        else
            DrawRectangleRec(dichThe,
                i == 0 ? Color{ 160, 202, 27, 245 } : Color{ 235, 235, 225, 245 });
        const char* nhan = d.lay(i == 0 ? KhoaChu::HaiNguoi : KhoaChu::DauMay);
        const Rectangle vungNhan = i == 0
            ? Rectangle{ dichThe.x + dichThe.width * 0.344f, dichThe.y + dichThe.height * 0.225f,
                dichThe.width * 0.587f, dichThe.height * 0.368f }
            : Rectangle{ dichThe.x + dichThe.width * 0.422f, dichThe.y + dichThe.height * 0.196f,
                dichThe.width * 0.527f, dichThe.height * 0.305f };
        const float coNhan = Ui::coChuVuaKhung(fontTieuDe, nhan,
            hep ? 22.0f : 34.0f, vungNhan.width - 12.0f, 15.0f);
        Ui::veChuVien(fontTieuDe, nhan,
            vungNhan.x + (vungNhan.width - Ui::rongChu(fontTieuDe, nhan, coNhan)) * 0.5f,
            vungNhan.y + (vungNhan.height - coNhan) * 0.43f, coNhan,
            i == 0 ? Color{ 222, 255, 53, 255 } : Color{ 249, 244, 225, 255 }, BLACK, 2.0f);
        if (hover && !chon)
            DrawRectangleLinesEx(cacThe[i], 3.0f, Color{ 240, 235, 217, 220 });
        if (hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && !chon) return 0;
    }

    float yDuoiThe = hep ? theMay.y + theMay.height + 12.0f : yThe + caoThe + 20.0f;
    if (cheDo == CheDoChoi::HaiNguoi) yDuoiThe += hep ? 20.0f : 16.0f;
    if (cheDo == CheDoChoi::DauMay)
    {
        const float rongDoKho = hep ? panel.width - 36.0f : std::min(600.0f, panel.width * 0.58f);
        const float caoDoKho = hep ? 96.0f : 130.0f;
        const Rectangle bang{ (w - rongDoKho) * 0.5f, yDuoiThe, rongDoKho, caoDoKho };
        if (taiNguyen_.bangDoKhoConcept().id != 0)
            DrawTexturePro(taiNguyen_.bangDoKhoConcept(),
                { 0, 0, static_cast<float>(taiNguyen_.bangDoKhoConcept().width),
                    static_cast<float>(taiNguyen_.bangDoKhoConcept().height) }, bang, {}, 0.0f, WHITE);
        const Rectangle dauBang{ bang.x + bang.width * 0.360f, bang.y + bang.height * 0.050f,
            bang.width * 0.280f, bang.height * 0.140f };
        const char* nhanDoKho = d.lay(KhoaChu::MucDoMay);
        const float coDau = Ui::coChuVuaKhung(fontTieuDe, nhanDoKho, hep ? 15.0f : 21.0f,
            dauBang.width - 4.0f, 12.0f);
        Ui::veChuVien(fontTieuDe, nhanDoKho,
            dauBang.x + (dauBang.width - Ui::rongChu(fontTieuDe, nhanDoKho, coDau)) * 0.5f,
            dauBang.y + (dauBang.height - coDau) * 0.42f, coDau, Color{ 248, 242, 218, 255 }, BLACK, 1.5f);
        const std::array<KhoaChu, 3> khoa{ KhoaChu::De, KhoaChu::TrungBinh, KhoaChu::Kho };
        const std::array<Rectangle, 3> oNhan{
            Rectangle{ bang.x + bang.width * 0.218f, bang.y + bang.height * 0.280f,
                bang.width * 0.205f, bang.height * 0.180f },
            Rectangle{ bang.x + bang.width * 0.480f, bang.y + bang.height * 0.280f,
                bang.width * 0.188f, bang.height * 0.180f },
            Rectangle{ bang.x + bang.width * 0.743f, bang.y + bang.height * 0.280f,
                bang.width * 0.205f, bang.height * 0.180f }
        };
        const std::array<Rectangle, 3> cacO{
            Rectangle{ bang.x + bang.width * 0.214f, bang.y + bang.height * 0.265f,
                bang.width * 0.213f, bang.height * 0.650f },
            Rectangle{ bang.x + bang.width * 0.476f, bang.y + bang.height * 0.265f,
                bang.width * 0.196f, bang.height * 0.650f },
            Rectangle{ bang.x + bang.width * 0.739f, bang.y + bang.height * 0.265f,
                bang.width * 0.213f, bang.height * 0.650f }
        };
        for (int i = 0; i < 3; ++i)
        {
            const Rectangle o = cacO[i];
            const float co = Ui::coChuVuaKhung(fontTieuDe, d.lay(khoa[i]), hep ? 15.0f : 19.0f,
                oNhan[i].width - 4.0f, 12.0f);
            const bool chon = static_cast<int>(mucDoMay) == i;
            if (chon)
                DrawRectangleLinesEx(o, hep ? 3.0f : 5.0f, Color{ 255, 244, 128, 245 });
            Ui::veChuVien(fontTieuDe, d.lay(khoa[i]),
                oNhan[i].x + (oNhan[i].width - Ui::rongChu(fontTieuDe, d.lay(khoa[i]), co)) * 0.5f,
                oNhan[i].y + (oNhan[i].height - co) * 0.40f, co,
                chon ? RAYWHITE : Color{ 30, 31, 33, 245 }, BLACK, chon ? 2.0f : 1.5f);
            if (CheckCollisionPointRec(GetMousePosition(), o) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
                mucDoMay = static_cast<MucDoMay>(i);
        }
        yDuoiThe += caoDoKho + 14.0f;
    }

    std::string* ten[] = { &tenDo, &tenXanh };
    const KhoaChu nhanTen[] = { KhoaChu::TenNguoiChoiDo, KhoaChu::TenNguoiChoiXanh };
    for (int i = 0; i < 2; ++i)
    {
        const float rongNhap = hep ? panel.width - 42.0f : (panel.width - le * 2.0f - 14.0f) * 0.5f;
        const Rectangle r{ hep ? panel.x + 21.0f : panel.x + le + i * (rongNhap + 14.0f),
            yDuoiThe + (hep ? i * 68.0f : 0.0f), rongNhap, hep ? 56.0f : 66.0f };
        const bool khoa = i == 1 && cheDo == CheDoChoi::DauMay;
        const bool hover = !khoa && CheckCollisionPointRec(GetMousePosition(), r);
        if (hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) oNhapTen = i;
        const Color mau = i == 0 ? Color{ 255, 92, 82, 255 } : Color{ 71, 226, 216, 255 };
        Ui::veKhung9(taiNguyen_.theGiayConcept(), r,
            i == 0 ? Color{ 255, 220, 215, 255 } : Color{ 213, 255, 251, 255 }, 0.16f);
        Ui::veBangKeo(taiNguyen_.bangKeoConcept(),
            { r.x + r.width * 0.08f, r.y - 5.0f, r.width * 0.34f, 21.0f }, WHITE, i == 0 ? -2.0f : 2.0f);
        Ui::veChuVien(taiNguyen_.fontNoiDungDam(), d.lay(nhanTen[i]), r.x + 14.0f, r.y + 7.0f, hep ? 15.0f : 18.0f,
            Color{ 34, 31, 27, 255 }, Color{ 246, 241, 220, 120 }, 1.0f);
        const char* giaTri = khoa ? (d.ngonNgu() == NgonNgu::TiengViet ? "MÁY" : "COMPUTER") : ten[i]->c_str();
        Ui::veChu(font, giaTri, r.x + 14.0f, r.y + r.height - (hep ? 26.0f : 30.0f), hep ? 18.0f : 22.0f,
            Color{ 23, 23, 24, 255 });
        if (oNhapTen == i)
            DrawLineEx({ r.x + 10, r.y + r.height - 7 }, { r.x + r.width - 10, r.y + r.height - 7 }, 4.0f, mau);
    }
    if (oNhapTen >= 0)
    {
        std::string& dangNhap = *ten[oNhapTen];
        for (int codepoint = GetCharPressed(); codepoint > 0; codepoint = GetCharPressed())
            themKyTu(dangNhap, codepoint);
        if (IsKeyPressed(KEY_BACKSPACE) && !dangNhap.empty())
        {
            do { dangNhap.pop_back(); } while (!dangNhap.empty() &&
                (static_cast<unsigned char>(dangNhap.back()) & 0xC0) == 0x80);
        }
        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER) || IsKeyPressed(KEY_ESCAPE)) oNhapTen = -1;
    }
    const char* setup = cauHinh == CauHinhCo::TieuChuan ? d.lay(KhoaChu::CoTieuChuan) : d.lay(KhoaChu::CoChap);
    const float yNut = yDuoiThe + (hep ? 138.0f : 88.0f);
    const float caoNut = hep ? 50.0f : 62.0f;
    const float rongNut = hep ? (panel.width - 52.0f) * 0.5f : std::min(330.0f, panel.width * 0.31f);
    const Rectangle nutCauHinh{ hep ? panel.x + 18.0f : w * 0.5f - rongNut - 10.0f, yNut, rongNut, caoNut };
    const Rectangle nutBatDau{ hep ? panel.x + panel.width - 18.0f - rongNut : w * 0.5f + 10.0f,
        yNut, rongNut, caoNut };
    if (veNutAnh(fontTieuDe, taiNguyen_.nutMacDinhConcept().id != 0 ?
        taiNguyen_.nutMacDinhConcept() : taiNguyen_.nutMenuSetting(), nutCauHinh, setup, mucChon == 1)) return 1;
    if (veNutAnh(fontTieuDe, taiNguyen_.nutMenuPlay(), nutBatDau, d.lay(KhoaChu::BatDau),
        mucChon == 2)) return 2;
    if (laCauHinhChap(cauHinh))
    {
        const CauHinhChap chap = giaiMaCauHinhChap(cauHinh);
        int soQuan = 0;
        for (unsigned bit = 1; bit <= QuanChap::PhaoPhai; bit <<= 1)
            if ((chap.matNa & bit) != 0) ++soQuan;

        const float yChap = yNut + caoNut + (hep ? 5.0f : 8.0f);
        char nhanSoQuan[64]{};
        std::snprintf(nhanSoQuan, sizeof(nhanSoQuan), d.lay(KhoaChu::SoQuanChap), soQuan);
        const float coChap = hep ? 13.0f : 17.0f;
        Ui::veChuVien(font, nhanSoQuan, panel.x + le, yChap + 5.0f, coChap,
            Color{ 248, 245, 230, 255 }, Color{ 8, 9, 11, 255 }, 1.0f);

        const float rongPhe = hep ? 66.0f : 100.0f;
        const float caoPhe = hep ? 25.0f : 30.0f;
        const float xPhe = panel.x + panel.width - le - rongPhe * 2.0f - 5.0f;
        const std::array<KhoaChu, 2> khoaPhe{ KhoaChu::PheDo, KhoaChu::PheXanh };
        for (int i = 0; i < 2; ++i)
        {
            const Rectangle o{ xPhe + i * (rongPhe + 5.0f), yChap, rongPhe, caoPhe };
            const bool daChon = static_cast<int>(chap.phe) == i;
            const bool hover = CheckCollisionPointRec(GetMousePosition(), o);
            DrawRectangleRounded(o, 0.18f, 6, daChon ?
                (i == 0 ? Color{ 226, 70, 60, 245 } : Color{ 34, 201, 192, 245 }) :
                Color{ 53, 54, 57, 235 });
            if (mucChon == 4 || hover) DrawRectangleRoundedLinesEx(o, 0.18f, 6, 2.0f, RAYWHITE);
            const char* nhan = d.lay(khoaPhe[i]);
            const float co = Ui::coChuVuaKhung(font, nhan, hep ? 11.0f : 14.0f, o.width - 8.0f, 9.0f);
            Ui::veChu(font, nhan, o.x + (o.width - Ui::rongChu(font, nhan, co)) * 0.5f,
                o.y + (o.height - co) * 0.45f, co, RAYWHITE);
            if (!daChon && hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) return 4;
        }

        const std::array<unsigned, 6> bitQuan{ QuanChap::XeTrai, QuanChap::XePhai,
            QuanChap::MaTrai, QuanChap::MaPhai, QuanChap::PhaoTrai, QuanChap::PhaoPhai };
        const std::array<KhoaChu, 6> khoaQuan{ KhoaChu::XeTrai, KhoaChu::XePhai,
            KhoaChu::MaTrai, KhoaChu::MaPhai, KhoaChu::PhaoTrai, KhoaChu::PhaoPhai };
        const int soCot = hep ? 3 : 6;
        const float khoangO = hep ? 4.0f : 7.0f;
        const float rongVung = panel.width - le * 2.0f;
        const float rongO = (rongVung - khoangO * (soCot - 1)) / soCot;
        const float caoO = hep ? 27.0f : 34.0f;
        const float yQuan = yChap + caoPhe + (hep ? 4.0f : 7.0f);
        for (int i = 0; i < 6; ++i)
        {
            const int dong = i / soCot;
            const int cot = i % soCot;
            const Rectangle o{ panel.x + le + cot * (rongO + khoangO),
                yQuan + dong * (caoO + khoangO), rongO, caoO };
            const bool daChon = (chap.matNa & bitQuan[i]) != 0;
            const bool hover = CheckCollisionPointRec(GetMousePosition(), o);
            DrawRectangleRounded(o, 0.16f, 6, daChon ? Color{ 245, 204, 61, 245 } : Color{ 50, 51, 54, 235 });
            if (mucChon == 5 + i || hover)
                DrawRectangleRoundedLinesEx(o, 0.16f, 6, 2.0f, RAYWHITE);
            const char* nhan = d.lay(khoaQuan[i]);
            const float co = Ui::coChuVuaKhung(font, nhan, hep ? 11.0f : 14.0f, o.width - 8.0f, 9.0f);
            Ui::veChu(font, nhan, o.x + (o.width - Ui::rongChu(font, nhan, co)) * 0.5f,
                o.y + (o.height - co) * 0.45f, co,
                daChon ? Color{ 25, 25, 27, 255 } : RAYWHITE);
            if (hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && !(daChon && soQuan == 1))
                return 5 + i;
        }
    }
    if (NutQuayLai::ve(taiNguyen_.muiTenQuayLai(), font, d)) return 3;
    return std::nullopt;
}

std::optional<int> ManHinhMenuUi::veChonVanLuu(Font fontTieuDe, Font font, const BanDich& d,
    const std::vector<MucVanLuu>& cacVan, int mucChon) const
{
    veCanhMenu();
    const int w = GetScreenWidth(), h = GetScreenHeight();
    const float rong = std::min(w - 32.0f, 760.0f);
    const float x = (w - rong) * 0.5f;
    const float coTieuDe = std::clamp(h * 0.058f, 28.0f, 48.0f);
    const char* title = d.lay(KhoaChu::ChonVanLuu);
    Ui::veChu(fontTieuDe, title, (w - Ui::rongChu(fontTieuDe, title, coTieuDe)) * 0.5f,
        std::clamp(h * 0.055f, 24.0f, 52.0f), coTieuDe, RAYWHITE);
    const Rectangle tamDanhSach{ x - 18.0f, std::clamp(h * 0.13f, 86.0f, 112.0f),
        rong + 36.0f, std::max(150.0f, NutQuayLai::boCuc(w, h).y - std::clamp(h * 0.13f, 86.0f, 112.0f) - 14.0f) };
    Ui::veKhung9(taiNguyen_.tamBeTongConcept(), tamDanhSach, WHITE, 0.105f);

    if (cacVan.empty())
    {
        const char* trong = d.lay(KhoaChu::KhongCoTepLuu);
        Ui::veChu(font, trong, (w - Ui::rongChu(font, trong, 24)) * 0.5f,
            h * 0.38f, 24, Color{ 226, 218, 198, 255 });
    }
    else
    {
        const int toiDa = h < 700 ? 4 : 6;
        const int dau = std::max(0, std::min(mucChon - toiDa + 1,
            static_cast<int>(cacVan.size()) - toiDa));
        const int cuoi = std::min(static_cast<int>(cacVan.size()), dau + toiDa);
        const float cao = std::clamp(h * 0.095f, 60.0f, 78.0f);
        const float yDau = std::clamp(h * 0.16f, 105.0f, 138.0f);
        for (int i = dau; i < cuoi; ++i)
        {
            const Rectangle r{ x, yDau + (i - dau) * (cao + 10.0f), rong, cao };
            const bool hover = CheckCollisionPointRec(GetMousePosition(), r);
            const bool chon = i == mucChon;
            Ui::veKhung9(taiNguyen_.theGiayConcept(), r,
                hover || chon ? Color{ 255, 250, 224, 255 } : WHITE, 0.15f);
            DrawRectangleRec({ r.x + 10.0f, r.y + 10.0f, r.width - 20.0f, r.height - 20.0f },
                hover || chon ? Color{ 250, 246, 224, 248 } : Color{ 242, 238, 220, 246 });
            if (chon) DrawLineEx({ r.x + 10, r.y + 3 }, { r.x + r.width - 10, r.y }, 5.0f,
                cacVan[i].hopLe ? Color{ 18, 202, 193, 255 } : Color{ 238, 49, 49, 255 });
            Ui::veChu(font, cacVan[i].ten.c_str(), r.x + 18, r.y + 10, 21, Color{ 30, 31, 33, 255 });
            Ui::veChu(font, cacVan[i].chiTiet.c_str(), r.x + 18, r.y + 38, 15,
                cacVan[i].hopLe ? Color{ 53, 55, 57, 255 } : Color{ 174, 35, 35, 255 });
            if (hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) return i;
        }
    }
    if (NutQuayLai::ve(taiNguyen_.muiTenQuayLai(), font, d)) return -1;
    return std::nullopt;
}

std::optional<int> ManHinhMenuUi::veChonVanLuu(Font fontTieuDe, Font font, const BanDich& d,
    const std::vector<ThongTinVanLuu>& cacVan, int& mucChon) const
{
    veCanhMenu();
    const int w = GetScreenWidth(), h = GetScreenHeight();
    const Rectangle quayLai = NutQuayLai::boCuc(w, h);
    const float le = w < 700 ? 10.0f : std::clamp(w * 0.04f, 28.0f, 52.0f);
    const char* title = d.lay(KhoaChu::ChonVanLuu);
    const float coTieuDe = Ui::coChuVuaKhung(fontTieuDe, title,
        std::clamp(h * 0.060f, 30.0f, 48.0f), w - std::max(36.0f, le * 2.0f), 22.0f);
    Ui::veChu(fontTieuDe, title, (w - Ui::rongChu(fontTieuDe, title, coTieuDe)) * 0.5f,
        w < 700 ? 22.0f : 28.0f, coTieuDe, RAYWHITE);
    const float yTam = w < 700 ? 76.0f : 82.0f;
    const Rectangle tamDanhSach{ le - 9.0f, yTam, w - le * 2.0f + 18.0f,
        std::max(150.0f, quayLai.y - yTam - 14.0f) };
    DrawRectangleRec(tamDanhSach, Color{ 22, 23, 26, 255 });
    Ui::veKhung9(taiNguyen_.tamBeTongConcept(), tamDanhSach, WHITE, 0.105f);

    if (cacVan.empty())
    {
        const char* trong = d.lay(KhoaChu::KhongCoTepLuu);
        Ui::veChu(font, trong, (w - Ui::rongChu(font, trong, 22.0f)) * 0.5f,
            h * 0.38f, 22.0f, Color{ 226, 218, 198, 255 });
    }
    else
    {
        const float yDau = w < 700 ? 86.0f : 94.0f;
        const float caoDung = tamDanhSach.y + tamDanhSach.height - yDau - 12.0f;
        const int toiDa = std::max(1, std::min(static_cast<int>(cacVan.size()), h < 620 ? 3 : 4));
        const float khoang = 8.0f;
        const float caoDong = std::min(98.0f, (caoDung - khoang * (toiDa - 1)) / toiDa);
        const int dauToiDa = std::max(0, static_cast<int>(cacVan.size()) - toiDa);
        dauVanLuu_ = std::clamp(dauVanLuu_, 0, std::max(0, dauToiDa));
        const float lanChuot = GetMouseWheelMove();
        if (lanChuot != 0.0f)
            dauVanLuu_ = std::clamp(dauVanLuu_ + (lanChuot < 0.0f ? 1 : -1), 0, std::max(0, dauToiDa));
        else if (mucChon < dauVanLuu_)
            dauVanLuu_ = mucChon;
        else if (mucChon >= dauVanLuu_ + toiDa)
            dauVanLuu_ = std::clamp(mucChon - toiDa + 1, 0, std::max(0, dauToiDa));
        const int dau = dauVanLuu_;
        const int cuoi = std::min(static_cast<int>(cacVan.size()), dau + toiDa);
        const Rectangle vungCat{ tamDanhSach.x + 8.0f, yTam + 6.0f,
            tamDanhSach.width - 16.0f, tamDanhSach.height - 12.0f };
        BeginScissorMode(static_cast<int>(vungCat.x), static_cast<int>(vungCat.y),
            static_cast<int>(vungCat.width), static_cast<int>(vungCat.height));
        for (int i = dau; i < cuoi; ++i)
        {
            const ThongTinVanLuu& van = cacVan[i];
            const float lech = ((i - dau) % 3 - 1) * (w < 700 ? 1.5f : 3.0f);
            const Rectangle r{ le + lech, yDau + (i - dau) * (caoDong + khoang) + std::abs(lech) * 0.22f,
                w - le * 2.0f, caoDong };
            const bool hover = CheckCollisionPointRec(GetMousePosition(), r);
            const bool chon = i == mucChon;
            Ui::veKhung9(taiNguyen_.theGiayConcept(), r,
                hover || chon ? Color{ 255, 250, 224, 255 } : WHITE, 0.15f);
            Ui::veBangKeo(taiNguyen_.bangKeoConcept(),
                { r.x + r.width * (i % 2 == 0 ? 0.05f : 0.84f), r.y - 5.0f,
                    std::clamp(r.width * 0.10f, 42.0f, std::max(42.0f, 76.0f)), 24.0f },
                Color{ 255, 247, 221, 205 }, i % 2 == 0 ? -4.0f : 4.0f);
            if (chon)
                DrawLineEx({ r.x + 11, r.y + 3 }, { r.x + r.width - 11, r.y }, 5.0f,
                    van.hopLe ? Color{ 43, 211, 199, 255 } : Color{ 238, 73, 67, 255 });

            const float pad = std::clamp(r.height * 0.13f, 9.0f, std::max(9.0f, 14.0f));
            const float rongBadge = std::clamp(r.width * 0.22f, 92.0f, std::max(92.0f, 150.0f));
            KhoaChu khoaKetQua = KhoaChu::KetQuaDangChoi;
            Color mauBadge{ 24, 196, 186, 255 };
            if (van.ketQua == KetQuaVan::DoThang) { khoaKetQua = KhoaChu::KetQuaDoThang; mauBadge = Color{ 226, 61, 58, 255 }; }
            else if (van.ketQua == KetQuaVan::XanhThang) { khoaKetQua = KhoaChu::KetQuaXanhThang; mauBadge = Color{ 25, 196, 187, 255 }; }
            else if (van.ketQua == KetQuaVan::Hoa) { khoaKetQua = KhoaChu::KetQuaHoa; mauBadge = Color{ 234, 176, 48, 255 }; }
            const Rectangle badge{ r.x + r.width - rongBadge - pad, r.y + pad, rongBadge, 30.0f };
            const float xoayTem = (i % 3 - 1) * 2.2f;
            Ui::veBangKeo(taiNguyen_.bangKeoConcept(), badge,
                Color{ mauBadge.r, mauBadge.g, mauBadge.b, 245 }, xoayTem);
            const char* nhanBadge = d.lay(khoaKetQua);
            const float coBadge = Ui::coChuVuaKhung(font, nhanBadge, 14.0f, badge.width - 12.0f, 10.0f);
            Ui::veChu(font, nhanBadge, badge.x + (badge.width - Ui::rongChu(font, nhanBadge, coBadge)) * 0.5f,
                badge.y + (badge.height - coBadge) * 0.43f, coBadge, Color{ 15, 16, 18, 255 });

            const float textX = r.x + (w < 700 ? 36.0f : 44.0f);
            const float rongTen = badge.x - textX - pad;
            const float coTen = Ui::coChuVuaKhung(fontTieuDe, van.ten.c_str(),
                std::clamp(r.height * 0.25f, 18.0f, std::max(18.0f, 25.0f)), rongTen, 14.0f);
            DrawRectangleRec({ textX - 4.0f, r.y + 6.0f, rongTen + 8.0f, coTen + 8.0f },
                hover || chon ? Color{ 250, 246, 224, 248 } : Color{ 242, 238, 220, 246 });
            const float rongGach = std::min(rongTen, std::max(54.0f,
                std::min(110.0f, Ui::rongChu(fontTieuDe, van.ten.c_str(), coTen))));
            DrawLineEx({ textX, r.y + 8.0f + coTen }, { textX + rongGach, r.y + 8.0f + coTen },
                3.0f, van.hopLe ? Color{ 18, 188, 181, 210 } : Color{ 210, 54, 50, 210 });
            Ui::veChu(fontTieuDe, van.ten.c_str(), textX, r.y + 7.0f, coTen,
                van.hopLe ? Color{ 29, 30, 32, 255 } : Color{ 164, 34, 34, 255 });

            const char* cheDo = d.lay(van.cheDo == CheDoChoi::DauMay ? KhoaChu::DauMay :
                (van.cheDo == CheDoChoi::TheCo ? KhoaChu::TheCo : KhoaChu::HaiNguoi));
            char chiTiet[320]{};
            const Color mauChiTiet = van.hopLe ? Color{ 59, 60, 61, 255 } : Color{ 174, 35, 35, 255 };
            if (w < 700 && van.hopLe)
            {
                std::snprintf(chiTiet, sizeof(chiTiet), "%s  |  %s", van.ngayLuu.c_str(), cheDo);
                const float rongDongHep = r.width - rongBadge - pad * 3.0f;
                const float coDong = Ui::coChuVuaKhung(font, chiTiet, 12.0f, rongDongHep, 10.0f);
                Ui::veChu(font, chiTiet, textX, r.y + r.height * 0.55f, coDong, mauChiTiet);
                std::snprintf(chiTiet, sizeof(chiTiet), "%s vs %s  |  %s: %d",
                    van.tenDo.c_str(), van.tenXanh.c_str(), d.lay(KhoaChu::SoNuoc), van.soNuoc);
                const float coDongHai = Ui::coChuVuaKhung(font, chiTiet, 12.0f, rongDongHep, 10.0f);
                Ui::veChu(font, chiTiet, textX, r.y + r.height - coDongHai - pad, coDongHai, mauChiTiet);
            }
            else
            {
                std::snprintf(chiTiet, sizeof(chiTiet), "%s  |  %s vs %s  |  %s  |  %s: %d",
                    van.ngayLuu.c_str(), van.tenDo.c_str(), van.tenXanh.c_str(), cheDo,
                    d.lay(KhoaChu::SoNuoc), van.soNuoc);
                const float rongChiTiet = r.width - rongBadge - pad * 3.0f;
                const float coChiTiet = Ui::coChuVuaKhung(font, chiTiet,
                    std::clamp(r.height * 0.17f, 12.0f, std::max(12.0f, 16.0f)), rongChiTiet, 9.0f);
                Ui::veChu(font, van.hopLe ? chiTiet : d.lay(KhoaChu::LoiTai), textX,
                    r.y + r.height - coChiTiet - pad, coChiTiet, mauChiTiet);
            }
            Rectangle nutTai{};
            if (van.hopLe)
            {
                nutTai = { r.x + r.width - rongBadge - pad, r.y + r.height - 40.0f - pad,
                    rongBadge, 40.0f };
                const Texture2D& texture = taiNguyen_.nutLuuConcept();
                if (texture.id != 0)
                    DrawTexturePro(texture, { 0, 0, static_cast<float>(texture.width), static_cast<float>(texture.height) },
                        nutTai, {}, 0.0f, WHITE);
                const bool daXong = van.ketQua != KetQuaVan::DangChoi;
                const char* tai = d.lay(daXong ? KhoaChu::XemLai : KhoaChu::TaiVan);
                const Rectangle nhanTai{ nutTai.x + nutTai.width * 0.06f, nutTai.y + nutTai.height * 0.18f,
                    nutTai.width * 0.72f, nutTai.height * 0.64f };
                const float coTai = Ui::coChuVuaKhung(fontTieuDe, tai, 15.0f, nhanTai.width - 4.0f, 9.0f);
                Ui::veChuVien(fontTieuDe, tai,
                    nhanTai.x + (nhanTai.width - Ui::rongChu(fontTieuDe, tai, coTai)) * 0.5f,
                    nhanTai.y + (nhanTai.height - coTai) * 0.44f, coTai, Color{ 20, 21, 22, 255 },
                    Color{ 250, 246, 225, 125 }, 1.0f);
            }
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                if (hover || (van.hopLe && CheckCollisionPointRec(GetMousePosition(), nutTai)))
                {
                    mucChon = i;
                    EndScissorMode();
                    return i;
                }
            }
        }
        EndScissorMode();
    }
    if (NutQuayLai::ve(taiNguyen_.muiTenQuayLai(), font, d)) return -1;
    return std::nullopt;
}
