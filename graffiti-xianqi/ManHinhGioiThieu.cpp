#include "ManHinhGioiThieu.h"

#include "DuongDanTaiNguyen.h"
#include "DocTepUnicode.h"
#include "NutQuayLai.h"
#include "UiDungChung.h"
#include "GiaoDienGraffiti.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <filesystem>

namespace
{
constexpr std::array<const char*, 3> ThanhVienNhom{
    "Trần Gia Sang - 25310031",
    "Trương Hoài Đức - 25310050",
    "Cao Thanh Danh - 25310004"
};

Rectangle giao(Rectangle a, Rectangle b)
{
    const float trai = std::max(a.x, b.x);
    const float tren = std::max(a.y, b.y);
    const float phai = std::min(a.x + a.width, b.x + b.width);
    const float duoi = std::min(a.y + a.height, b.y + b.height);
    return { trai, tren, std::max(0.0f, phai - trai), std::max(0.0f, duoi - tren) };
}

Rectangle anhSangManHinh(Rectangle nguon, Rectangle tiLe, int rong, int cao)
{
    if (nguon.width <= 0.0f || nguon.height <= 0.0f) return {};
    return {
        (tiLe.x * 2752.0f - nguon.x) * rong / nguon.width,
        (tiLe.y * 1536.0f - nguon.y) * cao / nguon.height,
        tiLe.width * 2752.0f * rong / nguon.width,
        tiLe.height * 1536.0f * cao / nguon.height
    };
}

Rectangle nguonPhuKinTrongVung(const Texture2D& texture, Rectangle vungTiLe,
    float rongDich, float caoDich)
{
    if (texture.width <= 0 || texture.height <= 0 || rongDich <= 0.0f || caoDich <= 0.0f)
        return {};

    const Rectangle vung{
        vungTiLe.x * texture.width,
        vungTiLe.y * texture.height,
        vungTiLe.width * texture.width,
        vungTiLe.height * texture.height
    };
    const float tyLe = std::max(rongDich / vung.width, caoDich / vung.height);
    const float rongNguon = std::min(rongDich / tyLe, vung.width);
    const float caoNguon = std::min(caoDich / tyLe, vung.height);
    return {
        vung.x + (vung.width - rongNguon) * 0.5f,
        vung.y + (vung.height - caoNguon) * 0.5f,
        rongNguon,
        caoNguon
    };
}

Rectangle chenLe(Rectangle r, float leX, float leY)
{
    const float dx = std::min(r.width * leX, r.width * 0.45f);
    const float dy = std::min(r.height * leY, r.height * 0.45f);
    return { r.x + dx, r.y + dy, std::max(1.0f, r.width - dx * 2.0f),
        std::max(1.0f, r.height - dy * 2.0f) };
}

void veChuCat(Font font, const char* text, Rectangle khung, float coMongMuon,
    float coNhoNhat, Color mau, bool canGiua = false)
{
    const Rectangle manHinh{ 0.0f, 0.0f,
        static_cast<float>(GetScreenWidth()), static_cast<float>(GetScreenHeight()) };
    khung = giao(khung, manHinh);
    if (khung.width < 1.0f || khung.height < 1.0f) return;

    const float gioiHanCao = std::max(coNhoNhat, khung.height * 0.76f);
    const float co = Ui::coChuVuaKhung(font, text, std::min(coMongMuon, gioiHanCao),
        std::max(1.0f, khung.width), coNhoNhat);
    const Vector2 doChu = MeasureTextEx(font, text, co, co * 0.03f);
    const float x = canGiua ? khung.x + (khung.width - doChu.x) * 0.5f : khung.x;
    const int catX = static_cast<int>(std::floor(khung.x));
    const int catY = static_cast<int>(std::floor(khung.y));
    const int catW = std::max(1, static_cast<int>(std::ceil(khung.x + khung.width)) - catX);
    const int catH = std::max(1, static_cast<int>(std::ceil(khung.y + khung.height)) - catY);
    BeginScissorMode(catX, catY, catW, catH);
    Ui::veChu(font, text, x, khung.y + (khung.height - doChu.y) * 0.5f, co, mau);
    EndScissorMode();
}

float coChuTheoRong(Font font, const char* text, float rongMucTieu,
    float coNhoNhat, float coLonNhat)
{
    const float rongMau = Ui::rongChu(font, text, 100.0f);
    if (rongMau <= 0.0f) return coNhoNhat;
    return std::clamp(100.0f * rongMucTieu / rongMau, coNhoNhat, coLonNhat);
}

Rectangle boCucQuayLai(int w, int h, bool doc)
{
    const float rong = doc ? 160.0f : 168.0f;
    const float cao = doc ? 42.0f : 58.0f;
    const float leAnToan = 14.0f;
    const float x = std::clamp(w * (doc ? 0.06f : 0.24f), leAnToan,
        std::max(leAnToan, w - rong - leAnToan));
    const float yMucTieu = h * (doc ? 0.90f : 0.87f);
    const float y = std::clamp(yMucTieu, leAnToan,
        std::max(leAnToan, h - cao - leAnToan));
    return { x, y, rong, cao };
}

bool veQuayLaiGon(const Texture2D& texture, Font font, const BanDich& d,
    Rectangle khung)
{
    const bool hover = NutQuayLai::chuaDiem(khung, GetMousePosition());
    if (texture.id != 0 && texture.width > 0 && texture.height > 0)
    {
        const Rectangle nguon = Ui::nguonPhuKin(texture, khung.width, khung.height, 0.5f, 0.5f);
        DrawTexturePro(texture, nguon, khung, {}, 0.0f,
            hover ? WHITE : Color{ 238, 238, 238, 255 });
    }
    else
    {
        DrawRectangleRounded(khung, 0.08f, 6, Ui::DoSon);
    }
    if (hover)
        DrawRectangleRoundedLinesEx(khung, 0.08f, 6, 2.0f, Color{ 255, 232, 116, 245 });

    const Rectangle than{
        khung.x + khung.width * 0.32f,
        khung.y,
        khung.width * 0.66f,
        khung.height
    };
    veChuCat(font, d.lay(KhoaChu::QuayLai), than,
        khung.height >= 50.0f ? 20.0f : 16.0f, 13.0f, Ui::MucDen, true);
    return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}
}

ManHinhGioiThieu::ManHinhGioiThieu(const TaiNguyenGame& tn)
    : taiNguyen_(tn)
{
    const auto goc = DuongDanTaiNguyen::timThuMucTaiNguyen();
    if (!goc) return;
    const std::filesystem::path tep = *goc / "asset" / "game" / "ui" / "guide-clean.png";
    anhGioiThieu_ = taiTextureUnicode(tep);
    if (anhGioiThieu_.id != 0) SetTextureFilter(anhGioiThieu_, TEXTURE_FILTER_BILINEAR);

    // KhoaChu::GioiThieu only contributes lower-case 'e' with dot below to the
    // shared UI atlas.  Load the tiny upper-case title set here so the required
    // "GIOI THIEU" rendering does not fall back to '?'.
    constexpr const char* ChuTieuDe = u8"GIỚI THIỆUABOUTTHÀNH VIÊNTEAMNhóm thực hiệnGVHD: Trương Toàn ThịnhTrần Gia SangTrương Hoài ĐứcCao Thanh Danh - 0123456789";
    int soMa = 0;
    int* maChu = LoadCodepoints(ChuTieuDe, &soMa);
    if (maChu && soMa > 0)
    {
        const std::filesystem::path tepFont = *goc / "asset" / "game" / "fonts" / "BeVietnamPro-Bold.ttf";
        const auto data = docTepUnicode(tepFont);
        if (!data.empty()) fontGioiThieu_ = LoadFontFromMemory(".ttf", data.data(), static_cast<int>(data.size()), 64, maChu, soMa);
        soHuuFontGioiThieu_ = IsFontValid(fontGioiThieu_) &&
            fontGioiThieu_.texture.id != GetFontDefault().texture.id;
        if (soHuuFontGioiThieu_)
            SetTextureFilter(fontGioiThieu_.texture, TEXTURE_FILTER_BILINEAR);
    }
    if (maChu) UnloadCodepoints(maChu);
}

ManHinhGioiThieu::~ManHinhGioiThieu()
{
    // UngDung closes the raylib window before local UI objects are destroyed.
    // The graphics context already owns/releases the texture in that case.
    if (!IsWindowReady()) return;
    if (soHuuFontGioiThieu_) UnloadFont(fontGioiThieu_);
    if (anhGioiThieu_.id != 0) UnloadTexture(anhGioiThieu_);
}

bool ManHinhGioiThieu::ve(Font fontTieuDe, Font fontNoiDung, const BanDich& d)
{
    const float w = static_cast<float>(GetScreenWidth());
    const float h = static_cast<float>(GetScreenHeight());
    const bool doc = w / h < 0.9f;
    const Font dam = soHuuFontGioiThieu_ ? fontGioiThieu_ : taiNguyen_.fontNoiDungDam();
    Ui::veNenPhuKin(taiNguyen_.nenGiaoDien(), BLANK);
    // Reuse only the concrete frame and torn team panel from the concept.
    // The right-hand gameplay instructions are not part of this screen.
    const Rectangle frame{w * 0.10f, h * 0.08f, w * 0.80f, h * 0.76f};
    if (anhGioiThieu_.id)
    {
        DrawTexturePro(anhGioiThieu_, {510, 420, 1020, 990}, frame, {}, 0, WHITE);
    }
    const Rectangle title{w * 0.19f, h * 0.12f, w * 0.62f, h * 0.10f};
    GiaoDien::veVetSon(title, GiaoDien::Muc, -1, 1);
    veChuCat(dam, d.ngonNgu() == NgonNgu::TiengViet ? "GIỚI THIỆU" : "ABOUT",
        title, doc ? 34.0f : 52.0f, 16, Ui::VangChanh, true);
    const Rectangle body{w * 0.19f, h * 0.30f, w * 0.62f, h * 0.47f};
    const float row = body.height / 6;
    veChuCat(dam, d.lay(KhoaChu::NhomThucHien), {body.x, body.y, body.width, row},
        doc ? 26.0f : 36.0f, 16, Ui::VangChanh, true);
    veChuCat(dam, "GVHD: Trương Toàn Thịnh", {body.x, body.y + row, body.width, row},
        doc ? 23.0f : 31.0f, 14, Color{255, 104, 46, 255}, true);
    veChuCat(dam, d.ngonNgu() == NgonNgu::TiengViet ? "THÀNH VIÊN" : "TEAM",
        {body.x, body.y + row * 2, body.width, row}, doc ? 22.0f : 29.0f, 14, Ui::TrangKem, true);
    for (int i = 0; i < 3; ++i)
        veChuCat(fontNoiDung, ThanhVienNhom[i],
            {body.x, body.y + row * (3 + i), body.width, row},
            doc ? 18.0f : 25.0f, 12, Ui::TrangKem, true);
    return veQuayLaiGon(taiNguyen_.muiTenQuayLai(), fontNoiDung, d,
        {w * 0.38f, h * 0.88f, w * 0.24f, h * 0.07f}) ||
        IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_BACKSPACE);
}

