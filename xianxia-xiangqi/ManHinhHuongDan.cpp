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

void vePanel(Rectangle r, Color vien)
{
    DrawRectangleRounded({ r.x + 4.0f, r.y + 5.0f, r.width, r.height }, 0.06f, 8,
        Color{ 0, 0, 0, 130 });
    DrawRectangleRounded(r, 0.06f, 8, Color{ 17, 20, 24, 246 });
    DrawRectangleRoundedLinesEx(r, 0.06f, 8, 2.0f, vien);
}

void veTheNoiDung(Font fontTieuDe, Font fontNoiDung, const BanDich& d, Rectangle r,
    KhoaChu tieuDe, KhoaChu noiDung, Color mau)
{
    vePanel(r, mau);
    const float le = std::clamp(std::min(r.width * 0.045f, r.height * 0.12f), 8.0f, 22.0f);
    const float coTieuDe = Ui::coChuVuaKhung(fontTieuDe, d.lay(tieuDe),
        std::clamp(r.height * 0.18f, 16.0f, 30.0f), r.width - le * 2.0f, 14.0f);
    Ui::veChu(fontTieuDe, d.lay(tieuDe), r.x + le, r.y + le, coTieuDe, mau);
    const float khoang = std::clamp(r.height * 0.07f, 5.0f, 12.0f);
    const float coNoiDung = std::clamp(std::min(r.width * 0.038f, r.height * 0.17f), 12.0f, 21.0f);
    Ui::veDoanChu(fontNoiDung, d.lay(noiDung),
        { r.x + le, r.y + le + coTieuDe + khoang, r.width - le * 2.0f,
            r.height - le * 2.0f - coTieuDe - khoang }, coNoiDung, 1.30f,
        Color{ 241, 241, 236, 255 });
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
    const Color mau = i % 2 == 0 ? Color{ 244, 194, 61, 255 } : Color{ 54, 216, 205, 255 };
    vePanel(r, Color{ mau.r, mau.g, mau.b, 210 });
    const float le = std::clamp(r.height * 0.11f, 6.0f, 10.0f);
    const float kichQuan = std::min(r.height - le * 2.0f, std::clamp(r.width * 0.18f, 42.0f, 70.0f));
    veQuanMinhHoa(taiNguyen, LoaiQuanTheoDong[i], { r.x + le, r.y + le, kichQuan, kichQuan });
    const float co = std::clamp(r.height * 0.21f, 12.0f, 17.0f);
    Ui::veDoanChu(font, d.lay(LuatQuan[i]),
        { r.x + le + kichQuan + 10.0f, r.y + le,
            r.width - kichQuan - le * 2.0f - 10.0f, r.height - le * 2.0f },
        co, 1.28f, Color{ 247, 247, 241, 255 });
}

bool veTab(Font font, Rectangle r, const char* text, bool chon)
{
    const bool hover = CheckCollisionPointRec(GetMousePosition(), r);
    DrawRectangleRounded(r, 0.13f, 7, chon ? Color{ 200, 243, 29, 255 } : Color{ 15, 17, 20, 238 });
    DrawRectangleRoundedLinesEx(r, 0.13f, 7, chon ? 3.0f : 1.5f,
        chon ? Color{ 250, 255, 220, 255 } : Color{ 120, 128, 132, 225 });
    const float co = Ui::coChuVuaKhung(font, text, std::clamp(r.height * 0.42f, 14.0f, 20.0f),
        r.width - 14.0f, 11.0f);
    Ui::veChu(font, text, r.x + (r.width - Ui::rongChu(font, text, co)) * 0.5f,
        r.y + (r.height - co) * 0.46f, co, chon ? Color{ 19, 21, 22, 255 } : RAYWHITE);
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
    Ui::veNenPhuKin(taiNguyen_.anhHuongDanSach(), Color{ 4, 6, 9, 185 }, 0.5f, 0.5f);
    const Font fontTieuDe = taiNguyen_.fontTieuDe();
    const char* title = d.lay(KhoaChu::TieuDeHuongDan);
    const float coTitle = Ui::coChuVuaKhung(fontTieuDe, title, w < 700 ? 35.0f : 50.0f,
        w - 24.0f, 26.0f);
    Ui::veChu(fontTieuDe, title, (w - Ui::rongChu(fontTieuDe, title, coTitle)) * 0.5f,
        w < 700 ? 13.0f : 18.0f, coTitle, Color{ 248, 245, 230, 255 });

    const float leTab = w < 700 ? 8.0f : std::max(28.0f, w * 0.18f);
    const float khoang = 7.0f;
    const float yTab = w < 700 ? 67.0f : 76.0f;
    const float caoTab = w < 700 ? 48.0f : 52.0f;
    const float rongTab = (w - leTab * 2.0f - khoang * 2.0f) / 3.0f;
    for (int i = 0; i < 3; ++i)
        if (veTab(fontTieuDe, { leTab + i * (rongTab + khoang), yTab, rongTab, caoTab },
            d.lay(TieuDeTrang[i]), trang_ == i)) trang_ = i;

    const Rectangle noiDung = noiDungHuongDan(w, h);
    if (trang_ == 0)
    {
        const float khoangDoc = 10.0f;
        const float caoThe = (noiDung.height - khoangDoc) * 0.5f;
        veTheNoiDung(fontTieuDe, font, d, { noiDung.x, noiDung.y, noiDung.width, caoThe },
            KhoaChu::MucTieu, KhoaChu::MucTieuNoiDung, Color{ 244, 194, 61, 255 });
        veTheNoiDung(fontTieuDe, font, d,
            { noiDung.x, noiDung.y + caoThe + khoangDoc, noiDung.width, caoThe },
            KhoaChu::LuotVaBatQuan, KhoaChu::LuotVaBatQuanNoiDung, Color{ 54, 216, 205, 255 });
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
            veDongQuan(taiNguyen_, font, d,
                { noiDung.x + cot * (rongDong + khoangDong), noiDung.y + hang * (caoDong + khoangDong),
                    rongDong, caoDong }, i);
        }
    }
    else
    {
        const std::array<KhoaChu, 3> tieuDe{ KhoaChu::DieuKhien, KhoaChu::LuuTaiLichSu, KhoaChu::PhimNhanh };
        const std::array<KhoaChu, 3> vanBan{ KhoaChu::DieuKhienNoiDung, KhoaChu::LuuTaiLichSuNoiDung,
            KhoaChu::DieuKhienNgan };
        const std::array<Color, 3> mau{ Color{ 54, 216, 205, 255 }, Color{ 244, 194, 61, 255 },
            Color{ 222, 91, 77, 255 } };
        const float khoangThe = 8.0f;
        const float caoThe = (noiDung.height - khoangThe * 2.0f) / 3.0f;
        for (int i = 0; i < 3; ++i)
            veTheNoiDung(fontTieuDe, font, d,
                { noiDung.x, noiDung.y + i * (caoThe + khoangThe), noiDung.width, caoThe },
                tieuDe[i], vanBan[i], mau[i]);
    }

    if (NutQuayLai::ve(taiNguyen_.muiTenQuayLai(), font, d)) kq.quayLai = true;
    return kq;
}
