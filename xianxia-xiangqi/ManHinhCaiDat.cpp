#include "ManHinhCaiDat.h"

#include "UiDungChung.h"

#include <algorithm>
#include <string>

namespace
{
Color doTuong() { return Color{ 238, 49, 49, 255 }; }
Color xanhNgoc() { return Color{ 18, 202, 193, 255 }; }

void veTextureFit(const Texture2D& texture, Rectangle dich, Color mau = WHITE)
{
    DrawTexturePro(texture, { 0, 0, static_cast<float>(texture.width), static_cast<float>(texture.height) },
        dich, { 0, 0 }, 0, mau);
}

void veTieuDe(Font font, const char* chu)
{
    const float co = 54.0f;
    const float x = GetScreenWidth() - Ui::rongChu(font, chu, co) - 52.0f;
    DrawRectangle(static_cast<int>(x - 22), 31, static_cast<int>(GetScreenWidth() - x + 12), 70,
        Color{ 8, 8, 10, 220 });
    Ui::veChu(font, chu, x, 38, co, Color{ 255, 245, 221, 255 });
}

bool veCongTac(Font font, Rectangle r, const BanDich& dich, bool bat, bool chon, Color mau)
{
    const bool hover = CheckCollisionPointRec(GetMousePosition(), r);
    DrawRectangleRounded(r, 0.5f, 10, bat ? Color{ mau.r, mau.g, mau.b, 235 } : Color{ 55, 54, 58, 235 });
    DrawRectangleRoundedLinesEx(r, 0.5f, 10, chon || hover ? 3.0f : 1.0f,
        chon || hover ? RAYWHITE : Color{ 190, 188, 183, 180 });
    const char* text = dich.lay(bat ? KhoaChu::Bat : KhoaChu::Tat);
    Ui::veChu(font, text, r.x + (r.width - Ui::rongChu(font, text, 18)) * 0.5f, r.y + 11, 18, RAYWHITE);
    return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}
}

ManHinhCaiDat::ManHinhCaiDat(const TaiNguyenGame& taiNguyen) : taiNguyen_(taiNguyen) {}

void ManHinhCaiDat::dongBo(const CaiDatGame& caiDat)
{
    nhac_.giaTri = caiDat.amLuongNhac;
    hieuUng_.giaTri = caiDat.amLuongHieuUng;
    nhac_.dangFocus = true;
    hieuUng_.dangFocus = false;
    mucChon_ = 0;
}

TuongTacCaiDat ManHinhCaiDat::capNhatVaVe(Font font, const BanDich& dich, CaiDatGame& caiDat)
{
    TuongTacCaiDat kq;
    Ui::veNenTexture(taiNguyen_.nenGiaoDien(), Color{ 5, 5, 8, 72 });
    veTieuDe(font, dich.lay(KhoaChu::TieuDeCaiDat));

    const Rectangle panel{ GetScreenWidth() * 0.5f - 465.0f, 118, 930, 590 };
    veTextureFit(taiNguyen_.bangGiay(), panel, WHITE);
    DrawRectangleRounded({ panel.x + 80, panel.y + 48, panel.width - 160, 64 }, 0.12f, 8, Color{ 15, 15, 18, 238 });
    Ui::veChu(font, dich.lay(KhoaChu::AmThanh), panel.x + 112, panel.y + 63, 31, Color{ 249, 209, 63, 255 });

    if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) mucChon_ = (mucChon_ + 5) % 6;
    if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S) || IsKeyPressed(KEY_TAB)) mucChon_ = (mucChon_ + 1) % 6;
    nhac_.dangFocus = mucChon_ == 0;
    hieuUng_.dangFocus = mucChon_ == 1;

    const Rectangle rayNhac{ panel.x + 250, panel.y + 190, 390, 18 };
    const Rectangle rayHieuUng{ panel.x + 250, panel.y + 302, 390, 18 };
    Ui::veChu(font, dich.lay(KhoaChu::AmNhac), panel.x + 105, panel.y + 174, 25, Color{ 28, 28, 31, 255 });
    Ui::veChu(font, dich.lay(KhoaChu::HieuUng), panel.x + 105, panel.y + 286, 25, Color{ 28, 28, 31, 255 });

    const auto kqNhac = ThanhTruotAmLuong::capNhat(rayNhac, nhac_, mucChon_ == 0);
    const auto kqHieuUng = ThanhTruotAmLuong::capNhat(rayHieuUng, hieuUng_, mucChon_ == 1);
    if (nhac_.dangKeo) mucChon_ = 0;
    if (hieuUng_.dangKeo) mucChon_ = 1;
    if (kqNhac.daThayDoi || kqHieuUng.daThayDoi)
    {
        caiDat.amLuongNhac = nhac_.giaTri;
        caiDat.amLuongHieuUng = hieuUng_.giaTri;
        kq.daThayDoi = true;
    }
    if (kqHieuUng.vuaKeoXong || (kqHieuUng.daThayDoi && !hieuUng_.dangKeo))
        kq.xemTruocHieuUng = true;

    const Rectangle nutNhac{ panel.x + 705, panel.y + 172, 90, 46 };
    const Rectangle nutHieuUng{ panel.x + 705, panel.y + 284, 90, 46 };
    if (veCongTac(font, nutNhac, dich, caiDat.batNhac, mucChon_ == 0, Color{ 154, 202, 27, 255 }))
    { caiDat.batNhac = !caiDat.batNhac; kq.daThayDoi = true; mucChon_ = 0; }
    if (veCongTac(font, nutHieuUng, dich, caiDat.batHieuUng, mucChon_ == 1, xanhNgoc()))
    { caiDat.batHieuUng = !caiDat.batHieuUng; kq.daThayDoi = true; kq.xemTruocHieuUng = caiDat.batHieuUng; mucChon_ = 1; }

    if ((mucChon_ == 0 || mucChon_ == 1) && (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)))
    {
        bool& bat = mucChon_ == 0 ? caiDat.batNhac : caiDat.batHieuUng;
        bat = !bat;
        kq.daThayDoi = true;
        kq.xemTruocHieuUng = mucChon_ == 1 && bat;
    }

    std::string ngonNgu = std::string(dich.lay(KhoaChu::NgonNgu)) + ": " +
        dich.lay(caiDat.ngonNgu == NgonNgu::TiengViet ? KhoaChu::TiengViet : KhoaChu::English);
    const Rectangle nutNgonNgu{ panel.x + 105, panel.y + 382, 330, 52 };
    const Rectangle nutMacDinh{ panel.x + 455, panel.y + 382, 170, 52 };
    const Rectangle nutApDung{ panel.x + 645, panel.y + 382, 150, 52 };
    const Rectangle nutQuayLai{ panel.x + 585, panel.y + 468, 210, 52 };

    bool doiNgonNgu = Ui::veNut(font, nutNgonNgu, ngonNgu.c_str(), mucChon_ == 2, xanhNgoc());
    bool macDinh = Ui::veNut(font, nutMacDinh, dich.lay(KhoaChu::MacDinh), mucChon_ == 3, Color{ 232, 156, 35, 255 });
    bool apDung = Ui::veNut(font, nutApDung, dich.lay(KhoaChu::ApDung), mucChon_ == 4, Color{ 154, 202, 27, 255 });
    bool quayLai = Ui::veNut(font, nutQuayLai, dich.lay(KhoaChu::QuayLai), mucChon_ == 5, doTuong());

    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER))
    {
        doiNgonNgu = doiNgonNgu || mucChon_ == 2;
        macDinh = macDinh || mucChon_ == 3;
        apDung = apDung || mucChon_ == 4;
        quayLai = quayLai || mucChon_ == 5;
    }
    if (doiNgonNgu)
    {
        caiDat.ngonNgu = caiDat.ngonNgu == NgonNgu::TiengViet ? NgonNgu::English : NgonNgu::TiengViet;
        kq.daThayDoi = true;
    }
    if (macDinh)
    {
        const NgonNgu hienTai = caiDat.ngonNgu;
        caiDat.macDinh();
        caiDat.ngonNgu = hienTai;
        dongBo(caiDat);
        kq.daThayDoi = true;
        kq.xemTruocHieuUng = true;
    }
    if (apDung) kq.apDung = true;
    if (quayLai || IsKeyPressed(KEY_ESCAPE)) kq.quayLai = true;

    ThanhTruotAmLuong::ve(rayNhac, nhac_, font, Color{ 154, 202, 27, 255 });
    ThanhTruotAmLuong::ve(rayHieuUng, hieuUng_, font, Color{ 18, 202, 193, 255 });
    Ui::veChu(font, dich.lay(KhoaChu::MeoThanhTruot), panel.x + 105, panel.y + 454, 17, Color{ 60, 59, 62, 255 });
    return kq;
}
