#include "ManHinhHuongDan.h"

#include "NutQuayLai.h"
#include "UiDungChung.h"

#include <algorithm>
#include <array>

namespace
{
constexpr std::array<KhoaChu, 3> TieuDeTrang{
    KhoaChu::MucTieu, KhoaChu::LuatTungQuan, KhoaChu::DieuKhien
};

constexpr std::array<KhoaChu, 7> LuatQuan{
    KhoaChu::XeMoTa, KhoaChu::VoiMoTa, KhoaChu::MaMoTa, KhoaChu::PhaoMoTa,
    KhoaChu::TuongMoTa, KhoaChu::SiMoTa, KhoaChu::TotMoTa
};

constexpr std::array<LoaiQuan, 7> LoaiQuanTheoDong{
    LoaiQuan::Xe, LoaiQuan::Voi, LoaiQuan::Ma, LoaiQuan::Phao,
    LoaiQuan::Tuong, LoaiQuan::Si, LoaiQuan::Tot
};

const char* kyHieu(LoaiQuan loai)
{
    switch (loai)
    {
    case LoaiQuan::Xe: return u8"俥";
    case LoaiQuan::Voi: return u8"相";
    case LoaiQuan::Ma: return u8"傌";
    case LoaiQuan::Phao: return u8"炮";
    case LoaiQuan::Tuong: return u8"帥";
    case LoaiQuan::Si: return u8"仕";
    case LoaiQuan::Tot: return u8"兵";
    }
    return "";
}

Rectangle noiDungHuongDan(int w, int h)
{
    const Rectangle quayLai = NutQuayLai::boCuc(w, h);
    const float le = w < 700 ? 10.0f : std::clamp(w * 0.035f, 24.0f, 46.0f);
    const float y = w < 700 ? 126.0f : 138.0f;
    return { le, y, w - le * 2.0f, quayLai.y - y - 10.0f };
}

void vePanel(const TaiNguyenGame& taiNguyen, Rectangle r, Color nhan)
{
    DrawRectangle(static_cast<int>(r.x + 5), static_cast<int>(r.y + 7),
        static_cast<int>(r.width), static_cast<int>(r.height), Color{ 0, 0, 0, 90 });
    if (!Ui::veKhung9(taiNguyen.theGiayConcept(), r, WHITE, 0.15f))
        DrawRectangle(static_cast<int>(r.x), static_cast<int>(r.y),
            static_cast<int>(r.width), static_cast<int>(r.height), Color{ 239, 235, 220, 250 });
    const float leTrong = std::clamp(std::min(r.width, r.height) * 0.075f, 6.0f, 12.0f);
    DrawRectangle(static_cast<int>(r.x + leTrong), static_cast<int>(r.y + 4.0f),
        static_cast<int>(std::min(r.width * 0.33f, 220.0f)), 5, nhan);
}



void veQuanMinhHoa(const TaiNguyenGame& taiNguyen, LoaiQuan loai, Rectangle r)
{
    const Texture2D& texture = taiNguyen.quanDo();
    const float kichThuoc = std::min(r.width, r.height);
    const Rectangle dich{ r.x + (r.width - kichThuoc) * 0.5f,
        r.y + (r.height - kichThuoc) * 0.5f, kichThuoc, kichThuoc };
    if (texture.id != 0)
        DrawTexturePro(texture, { 0, 0, static_cast<float>(texture.width), static_cast<float>(texture.height) },
            dich, {}, 0.0f, WHITE);
    else
    {
        DrawCircleV({ dich.x + dich.width * 0.5f, dich.y + dich.height * 0.5f },
            kichThuoc * 0.46f, Color{ 235, 220, 186, 255 });
        DrawCircleLinesV({ dich.x + dich.width * 0.5f, dich.y + dich.height * 0.5f },
            kichThuoc * 0.46f, Color{ 112, 21, 25, 255 });
    }
    const char* chu = kyHieu(loai);
    const float co = kichThuoc * 0.49f;
    Ui::veChu(taiNguyen.fontQuanCo(), chu,
        dich.x + (dich.width - Ui::rongChu(taiNguyen.fontQuanCo(), chu, co)) * 0.5f,
        dich.y + (dich.height - co) * 0.46f, co, Color{ 111, 14, 19, 255 });
}

void veDongQuan(const TaiNguyenGame& taiNguyen, Font font, const BanDich& d,
    Rectangle r, int i)
{
    const Color mau = i % 2 == 0 ? Ui::VangHoPhach : Ui::XanhNgoc;
    vePanel(taiNguyen, r, mau);
    const float le = std::clamp(r.height * 0.11f, 6.0f, 10.0f);
    const float kichQuan = std::min(r.height - le * 2.0f, std::clamp(r.width * 0.16f, 40.0f, 68.0f));
    veQuanMinhHoa(taiNguyen, LoaiQuanTheoDong[i], { r.x + le + 6.0f, r.y + (r.height - kichQuan) * 0.5f, kichQuan, kichQuan });
    const float co = GetScreenWidth() >= 760 ? 22.5f : std::clamp(r.height * 0.22f, 13.0f, 16.0f);
    const float xChu = r.x + le + kichQuan + 20.0f;
    const float rongChu = r.width - (xChu - r.x) - 16.0f;
    const Rectangle vungChu{ xChu, r.y + 4.0f, rongChu, r.height - 8.0f };
    Ui::veDoanChuCanGiua(font, d.lay(LuatQuan[i]), vungChu, co, 1.35f, Ui::MucDen);
}

void veTheHuongDan(const TaiNguyenGame& taiNguyen, Font fontTieuDe, Font fontNoiDung,
    const BanDich& d, Rectangle r, KhoaChu tieuDe, KhoaChu noiDung, Color mauNhan)
{
    DrawRectangle(static_cast<int>(r.x + 6), static_cast<int>(r.y + 8),
        static_cast<int>(r.width), static_cast<int>(r.height), Color{ 0, 0, 0, 110 });

    const Texture2D& texPaper = taiNguyen.theGiayConcept();
    if (texPaper.id != 0)
    {
        DrawTexturePro(texPaper,
            { 0, 0, static_cast<float>(texPaper.width), static_cast<float>(texPaper.height) },
            r, {}, 0.0f, WHITE);
    }
    else
    {
        DrawRectangleRec(r, Color{ 239, 235, 220, 250 });
        DrawRectangleLinesEx(r, 2.0f, Color{ 60, 58, 52, 255 });
    }

    DrawRectangleRec({ r.x + r.width * 0.16f, r.y + 6.0f, r.width * 0.35f, 5.0f }, mauNhan);

    // Header rect based on antigravity-art-m3b: [159, 138, 580, 90] out of 944x800
    const Rectangle vungTieuDe{
        r.x + r.width * (159.0f / 944.0f),
        r.y + r.height * (138.0f / 800.0f),
        r.width * (580.0f / 944.0f),
        r.height * (90.0f / 800.0f)
    };

    const char* strTieuDe = d.lay(tieuDe);
    const float coTieuDe = Ui::coChuVuaKhung(fontTieuDe, strTieuDe,
        std::clamp(vungTieuDe.height * 0.75f, 16.0f, 28.0f), vungTieuDe.width - 12.0f, 14.0f);
    Ui::veChuVien(fontTieuDe, strTieuDe,
        vungTieuDe.x + (vungTieuDe.width - Ui::rongChu(fontTieuDe, strTieuDe, coTieuDe)) * 0.5f,
        vungTieuDe.y + (vungTieuDe.height - coTieuDe) * 0.44f, coTieuDe,
        Ui::TrangKem, Ui::DenBong, 2.0f);

    // Label rect based on antigravity-art-m3b: [134, 234, 630, 506] out of 944x800
    // Strictly bounds text to the right of left icons and left of doodles
    const Rectangle vungNoiDung{
        r.x + r.width * (134.0f / 944.0f) + 12.0f,
        r.y + r.height * (234.0f / 800.0f) + 10.0f,
        r.width * (630.0f / 944.0f) - 24.0f,
        r.height * (506.0f / 800.0f) - 10.0f
    };

    const int w = GetScreenWidth();
    const float coNoiDung = w < 700
        ? std::clamp(vungNoiDung.height * 0.09f, 14.0f, 17.0f)
        : std::clamp(vungNoiDung.width * 0.065f, 26.0f, 29.0f);

    Ui::veDoanChuCanGiua(fontNoiDung, d.lay(noiDung), vungNoiDung, coNoiDung, 1.62f, Ui::MucDen);
}

bool veTab(const TaiNguyenGame& taiNguyen, Font font, Rectangle r, const char* text, bool chon)
{
    const bool hover = CheckCollisionPointRec(GetMousePosition(), r);
    const Color mauBangKeo = chon
        ? Ui::VangChanh
        : (hover ? Color{ 245, 238, 205, 255 } : Color{ 220, 208, 175, 245 });

    Ui::veBangKeo(taiNguyen.bangKeoConcept(), r, mauBangKeo, chon ? -1.0f : 0.8f);

    const int w = GetScreenWidth();
    const float coMongMuon = w < 700 ? 17.0f : 24.0f;
    const float co = Ui::coChuVuaKhung(font, text, coMongMuon, r.width - 16.0f, w < 700 ? 12.0f : 22.0f);

    const Color mauChu = chon ? Ui::MucDen : Color{ 38, 36, 32, 255 };
    const Color mauVien = chon ? Color{ 255, 255, 255, 220 } : Color{ 250, 245, 225, 140 };

    Ui::veChuVien(font, text,
        r.x + (r.width - Ui::rongChu(font, text, co)) * 0.5f,
        r.y + (r.height - co) * 0.46f, co, mauChu, mauVien, chon ? 1.5f : 1.0f);

    if (chon)
    {
        DrawRectangleRec({ r.x + 10.0f, r.y + r.height - 4.5f, r.width - 20.0f, 4.5f }, Ui::VangChanh);
        DrawRectangleLinesEx({ r.x + 9.0f, r.y + r.height - 5.5f, r.width - 18.0f, 6.5f }, 1.0f, Ui::DenBong);
    }
    return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}
}

ManHinhHuongDan::ManHinhHuongDan(const TaiNguyenGame& taiNguyen) : taiNguyen_(taiNguyen) {}

void ManHinhHuongDan::mo() { trang_ = 0; }
void ManHinhHuongDan::datTrang(int trang) { trang_ = std::clamp(trang, 0, 2); }

TuongTacHuongDan ManHinhHuongDan::capNhatVaVe(Font font, const BanDich& d)
{
    TuongTacHuongDan kq;
    if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_BACKSPACE)) kq.quayLai = true;
    if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D) || IsKeyPressed(KEY_PAGE_DOWN)) trang_ = (trang_ + 1) % 3;
    if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A) || IsKeyPressed(KEY_PAGE_UP)) trang_ = (trang_ + 2) % 3;

    const int w = GetScreenWidth(), h = GetScreenHeight();
    Ui::veNenPhuKin(taiNguyen_.nenGiaoDien(), Color{ 4, 6, 9, 118 }, 0.5f, 0.5f);
    const Font fontTieuDe = taiNguyen_.fontTieuDe();
    const char* title = d.lay(KhoaChu::TieuDeHuongDan);
    const float coTitle = Ui::coChuVuaKhung(fontTieuDe, title, w < 700 ? 35.0f : 50.0f,
        w - 24.0f, 26.0f);
    Ui::veChuVien(fontTieuDe, title, (w - Ui::rongChu(fontTieuDe, title, coTitle)) * 0.5f,
        w < 700 ? 13.0f : 18.0f, coTitle, Color{ 248, 245, 230, 255 }, BLACK, 3.0f);

    const float leTab = w < 700 ? 8.0f : std::clamp(w * 0.08f, 24.0f, 80.0f);
    const float khoang = 8.0f;
    const float yTab = w < 700 ? 67.0f : 76.0f;
    const float caoTab = w < 700 ? 46.0f : 56.0f;
    const float rongTab = (w - leTab * 2.0f - khoang * 2.0f) / 3.0f;
    for (int i = 0; i < 3; ++i)
        if (veTab(taiNguyen_, fontTieuDe, { leTab + i * (rongTab + khoang), yTab, rongTab, caoTab },
            d.lay(TieuDeTrang[i]), trang_ == i)) trang_ = i;

    const Rectangle noiDung = noiDungHuongDan(w, h);
    const Rectangle tamBeTong{ noiDung.x - 9.0f, noiDung.y - 9.0f,
        noiDung.width + 18.0f, noiDung.height + 18.0f };
    Ui::veKhung9(taiNguyen_.tamBeTongConcept(), tamBeTong, WHITE, 0.105f);
    if (trang_ == 0)
    {
        const bool haiCot = w >= 760;
        if (haiCot)
        {
            const float khoangThe = 18.0f;
            const float rongThe = (noiDung.width - khoangThe) * 0.5f;
            const float caoThe = std::min(noiDung.height, std::max(250.0f, h * 0.48f));
            const float yThe = noiDung.y + (noiDung.height - caoThe) * 0.5f;
            veTheHuongDan(taiNguyen_, fontTieuDe, font, d,
                { noiDung.x, yThe, rongThe, caoThe },
                KhoaChu::MucTieu, KhoaChu::MucTieuNoiDung, Ui::VangHoPhach);
            veTheHuongDan(taiNguyen_, fontTieuDe, font, d,
                { noiDung.x + rongThe + khoangThe, yThe, rongThe, caoThe },
                KhoaChu::LuotVaBatQuan, KhoaChu::LuotVaBatQuanNoiDung, Ui::XanhNgoc);
        }
        else
        {
            const float khoangDoc = 10.0f;
            const float caoThe = (noiDung.height - khoangDoc) * 0.5f;
            veTheHuongDan(taiNguyen_, fontTieuDe, font, d,
                { noiDung.x, noiDung.y, noiDung.width, caoThe },
                KhoaChu::MucTieu, KhoaChu::MucTieuNoiDung, Ui::VangHoPhach);
            veTheHuongDan(taiNguyen_, fontTieuDe, font, d,
                { noiDung.x, noiDung.y + caoThe + khoangDoc, noiDung.width, caoThe },
                KhoaChu::LuotVaBatQuan, KhoaChu::LuotVaBatQuanNoiDung, Ui::XanhNgoc);
        }
    }
    else if (trang_ == 1)
    {
        const bool haiCot = w >= 760;
        const int soCot = haiCot ? 2 : 1;
        const int soHang = haiCot ? 4 : 7;
        const float khoangDong = haiCot ? 10.0f : 6.0f;
        const float rongDong = (noiDung.width - khoangDong * (soCot - 1)) / soCot;
        const float caoDong = (noiDung.height - khoangDong * (soHang - 1)) / soHang;
        for (int i = 0; i < 7; ++i)
        {
            const int cot = haiCot ? i % 2 : 0;
            const int hang = haiCot ? i / 2 : i;
            const float rongThe = haiCot && i == 6 ? noiDung.width : rongDong;
            veDongQuan(taiNguyen_, font, d,
                { noiDung.x + cot * (rongDong + khoangDong), noiDung.y + hang * (caoDong + khoangDong),
                    rongThe, caoDong }, i);
        }
    }
    else
    {
        const std::array<KhoaChu, 3> tieuDe{ KhoaChu::DieuKhien, KhoaChu::LuuTaiLichSu, KhoaChu::PhimNhanh };
        const std::array<KhoaChu, 3> vanBan{ KhoaChu::DieuKhienNoiDung, KhoaChu::LuuTaiLichSuNoiDung,
            KhoaChu::DieuKhienNgan };
        const std::array<Color, 3> mau{ Ui::XanhNgoc, Ui::VangHoPhach, Ui::DoSon };

        const bool baCot = w >= 760;
        if (baCot)
        {
            const float khoangThe = 14.0f;
            const float rongThe = (noiDung.width - khoangThe * 2.0f) / 3.0f;
            const float caoThe = std::min(noiDung.height, std::max(270.0f, h * 0.50f));
            const float yThe = noiDung.y + (noiDung.height - caoThe) * 0.5f;
            for (int i = 0; i < 3; ++i)
                veTheHuongDan(taiNguyen_, fontTieuDe, font, d,
                    { noiDung.x + i * (rongThe + khoangThe), yThe, rongThe, caoThe },
                    tieuDe[i], vanBan[i], mau[i]);
        }
        else
        {
            const float khoangThe = 8.0f;
            const float caoThe = (noiDung.height - khoangThe * 2.0f) / 3.0f;
            for (int i = 0; i < 3; ++i)
                veTheHuongDan(taiNguyen_, fontTieuDe, font, d,
                    { noiDung.x, noiDung.y + i * (caoThe + khoangThe), noiDung.width, caoThe },
                    tieuDe[i], vanBan[i], mau[i]);
        }
    }

    if (NutQuayLai::ve(taiNguyen_.muiTenQuayLai(), font, d)) kq.quayLai = true;
    return kq;
}
