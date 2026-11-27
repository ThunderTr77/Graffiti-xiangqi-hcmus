#include "HieuUng.h"

#include "UiDungChung.h"

#include <algorithm>
#include <cmath>

namespace
{
float bamBam(int i, int kenh)
{
    const float x = std::sin((i + 1) * (12.9898f + kenh * 5.731f)) * 43758.5453f;
    return x - std::floor(x);
}

float memRa(float t)
{
    t = std::clamp(t, 0.0f, 1.0f);
    return 1.0f - std::pow(1.0f - t, 3.0f);
}

void veTieuDeGraffiti(Font font, const char* text, Vector2 tam, float co, float xoay,
    Color mau)
{
    const float khoangChu = co * 0.035f;
    const Vector2 kichThuoc = MeasureTextEx(font, text, co, khoangChu);
    const Vector2 goc{ kichThuoc.x * 0.5f, kichThuoc.y * 0.5f };
    constexpr Vector2 huong[] = { { -1, -1 }, { 0, -1 }, { 1, -1 }, { -1, 0 },
        { 1, 0 }, { -1, 1 }, { 0, 1 }, { 1, 1 } };
    const float doDay = std::clamp(co * 0.065f, 3.0f, 6.0f);
    for (const Vector2& v : huong)
        DrawTextPro(font, text, { tam.x + v.x * doDay, tam.y + v.y * doDay },
            goc, xoay, co, khoangChu, Color{ 7, 8, 10, 245 });
    DrawTextPro(font, text, tam, goc, xoay, co, khoangChu, mau);
}
}

void HieuUng::batDauAnQuan(Vector2 viTri, Phe phe)
{
    const Color mauChinh = phe == Phe::Do ? Color{ 247, 63, 58, 255 } : Color{ 30, 225, 211, 255 };
    for (int i = 0; i < 24; ++i)
    {
        const float goc = bamBam(i, 0) * 2.0f * PI;
        const float tocDo = 80.0f + bamBam(i, 1) * 180.0f;
        Hat hat;
        hat.viTri = viTri;
        hat.vanToc = { std::cos(goc) * tocDo, std::sin(goc) * tocDo - 45.0f };
        hat.mau = i % 4 == 0 ? Color{ 255, 238, 132, 255 } : mauChinh;
        hat.kichThuoc = 2.0f + bamBam(i, 2) * 6.0f;
        hat.song = 0.34f + bamBam(i, 3) * 0.44f;
        hat_.push_back(hat);
    }
    thoiGianRung_ = 0.22f;
}

void HieuUng::batDauChieu(Vector2 viTriTuong)
{
    viTriChieu_ = viTriTuong;
    thoiGianChieu_ = 0.72f;
}

void HieuUng::batDauKetQua(KieuHieuUngKetQua kieu, std::string nhanKetQua,
    std::string tenNguoiChoi, Texture2D avatar)
{
    kieuKetQua_ = kieu;
    nhanKetQua_ = std::move(nhanKetQua);
    tenNguoiChoi_ = std::move(tenNguoiChoi);
    avatar_ = avatar;
    thoiGianKetQua_ = 0.001f;
    if (kieu != KieuHieuUngKetQua::Thang) return;
    for (int i = 0; i < 90; ++i)
    {
        Hat hat;
        hat.viTri = { bamBam(i, 0) * GetScreenWidth(), -20.0f - bamBam(i, 1) * GetScreenHeight() * 0.45f };
        hat.vanToc = { (bamBam(i, 2) - 0.5f) * 55.0f, 90.0f + bamBam(i, 3) * 125.0f };
        const Color mau[] = { Color{ 200, 243, 29, 255 }, Color{ 238, 49, 49, 255 },
            Color{ 18, 202, 193, 255 }, Color{ 255, 207, 71, 255 } };
        hat.mau = mau[i % 4];
        hat.kichThuoc = 4.0f + bamBam(i, 4) * 7.0f;
        hat.song = 3.8f + bamBam(i, 5) * 2.4f;
        hat_.push_back(hat);
    }
}

void HieuUng::capNhat(float deltaGiay)
{
    const float dt = std::clamp(deltaGiay, 0.0f, 1.0f / 20.0f);
    thoiGianChieu_ = std::max(0.0f, thoiGianChieu_ - dt);
    thoiGianRung_ = std::max(0.0f, thoiGianRung_ - dt);
    if (thoiGianKetQua_ > 0.0f) thoiGianKetQua_ += dt;
    for (Hat& hat : hat_)
    {
        hat.tuoi += dt;
        hat.viTri.x += hat.vanToc.x * dt;
        hat.viTri.y += hat.vanToc.y * dt;
        hat.vanToc.y += 145.0f * dt;
    }
    hat_.erase(std::remove_if(hat_.begin(), hat_.end(), [](const Hat& h) { return h.tuoi >= h.song; }), hat_.end());
}

Vector2 HieuUng::doRungManHinh() const
{
    if (thoiGianRung_ <= 0.0f) return {};
    const float bienDo = 7.0f * std::min(1.0f, thoiGianRung_ / 0.12f);
    return { std::sin(thoiGianRung_ * 177.0f) * bienDo,
        std::cos(thoiGianRung_ * 131.0f) * bienDo * 0.72f };
}

void HieuUng::veTrenBanCo() const
{
    for (const Hat& hat : hat_)
    {
        const float alpha = 1.0f - hat.tuoi / hat.song;
        DrawRectanglePro({ hat.viTri.x, hat.viTri.y, hat.kichThuoc * 1.8f, hat.kichThuoc },
            { hat.kichThuoc * 0.9f, hat.kichThuoc * 0.5f }, hat.tuoi * 420.0f,
            Fade(hat.mau, alpha));
    }
    if (thoiGianChieu_ > 0.0f)
    {
        const float nhip = 0.5f + 0.5f * std::sin(thoiGianChieu_ * 38.0f);
        DrawCircleV(viTriChieu_, 34.0f + nhip * 8.0f, Color{ 240, 30, 39, static_cast<unsigned char>(55 + nhip * 80) });
        DrawCircleLinesV(viTriChieu_, 38.0f + nhip * 7.0f, Color{ 255, 96, 83, 245 });
    }
}

void HieuUng::veKetQua(Font fontTieuDe, Font fontNoiDung) const
{
    if (thoiGianKetQua_ <= 0.0f) return;
    const float w = static_cast<float>(GetScreenWidth());
    const float h = static_cast<float>(GetScreenHeight());
    const float vao = memRa(thoiGianKetQua_ / 0.55f);
    if (kieuKetQua_ == KieuHieuUngKetQua::Thua)
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Color{ 16, 18, 22, static_cast<unsigned char>(120 * vao) });

    const char* nhan = nhanKetQua_.c_str();
    const Color mau = kieuKetQua_ == KieuHieuUngKetQua::Thang ? Color{ 200, 243, 29, 255 } :
        (kieuKetQua_ == KieuHieuUngKetQua::Thua ? Color{ 238, 58, 54, 255 } : Color{ 28, 215, 202, 255 });
    const float co = Ui::coChuVuaKhung(fontTieuDe, nhan, std::clamp(w * 0.07f, 48.0f, 88.0f), w * 0.72f, 34.0f);
    float y = h * 0.11f;
    if (kieuKetQua_ == KieuHieuUngKetQua::Thang)
        y -= std::abs(std::sin(thoiGianKetQua_ * 6.0f)) * 12.0f * std::max(0.0f, 1.0f - thoiGianKetQua_ / 2.0f);
    else if (kieuKetQua_ == KieuHieuUngKetQua::Thua)
        y += (1.0f - vao) * -80.0f;
    const float rongNhan = Ui::rongChu(fontTieuDe, nhan, co);
    for (int i = 0; i < 18; ++i)
    {
        const float x = w * 0.5f + (bamBam(i, 6) - 0.5f) * (rongNhan + co * 0.85f);
        const float yHat = y + co * (0.20f + bamBam(i, 7) * 0.68f);
        const float banKinh = 2.0f + bamBam(i, 8) * 7.0f;
        DrawCircleV({ x, yHat }, banKinh, Color{ mau.r, mau.g, mau.b,
            static_cast<unsigned char>(55 + bamBam(i, 9) * 60.0f) });
    }
    const float xoay = kieuKetQua_ == KieuHieuUngKetQua::Thang ? -1.4f :
        (kieuKetQua_ == KieuHieuUngKetQua::Thua ? 1.2f : -0.8f);
    veTieuDeGraffiti(fontTieuDe, nhan, { w * 0.5f, y + co * 0.52f }, co, xoay, mau);
    const float coTen = Ui::coChuVuaKhung(fontNoiDung, tenNguoiChoi_.c_str(), 24.0f, w * 0.55f, 16.0f);
    Ui::veChu(fontNoiDung, tenNguoiChoi_.c_str(),
        (w - Ui::rongChu(fontNoiDung, tenNguoiChoi_.c_str(), coTen)) * 0.5f,
        y + co + 8.0f, coTen, RAYWHITE);

    if (avatar_.id != 0)
    {
        const float kich = std::clamp(h * 0.14f, 68.0f, 112.0f);
        DrawTexturePro(avatar_, { 0, 0, static_cast<float>(avatar_.width), static_cast<float>(avatar_.height) },
            { (w - kich) * 0.5f, y + co + coTen + 18.0f, kich, kich }, {}, 0.0f, WHITE);
    }
    if (kieuKetQua_ == KieuHieuUngKetQua::Hoa)
    {
        const Rectangle bang{ w * 0.25f, y + co + coTen + 24.0f, w * 0.5f, 42.0f };
        DrawRectangleGradientH(static_cast<int>(bang.x), static_cast<int>(bang.y), static_cast<int>(bang.width),
            static_cast<int>(bang.height), Color{ 238, 49, 49, 230 }, Color{ 18, 202, 193, 230 });
        DrawCircleV({ w * 0.5f - 10.0f, bang.y + bang.height * 0.5f }, 11.0f, Color{ 247, 239, 215, 255 });
        DrawCircleV({ w * 0.5f + 10.0f, bang.y + bang.height * 0.5f }, 11.0f, Color{ 247, 239, 215, 255 });
    }
}

bool HieuUng::dangChayKetQua() const
{
    return thoiGianKetQua_ > 0.0f;
}
