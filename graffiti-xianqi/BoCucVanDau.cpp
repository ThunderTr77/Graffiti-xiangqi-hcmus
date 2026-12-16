#include "BoCucVanDau.h"

#include <algorithm>
#include <array>
#include <cmath>

namespace
{
bool coLichSu = false;
constexpr std::array<float, 9> Cot{
    0.0636f, 0.1765f, 0.2869f, 0.3947f, 0.5000f,
    0.6054f, 0.7107f, 0.8210f, 0.9389f
};
constexpr std::array<float, 10> Hang{
    0.0387f, 0.1341f, 0.2235f, 0.3354f, 0.4430f,
    0.5570f, 0.6524f, 0.7540f, 0.8455f, 0.9370f
};

constexpr float TyLeBanDaCat = (1792.0f * 0.89f) / (2400.0f * 0.82f);

constexpr float LeBenTapTrung = 234.0f;

float rongBangNguoiChoi(int rongManHinh)
{
    if (rongManHinh >= 900)
        return std::clamp(rongManHinh * 0.235f, 250.0f, std::max(250.0f, 350.0f));
    const float rongMongMuon = std::clamp(rongManHinh * 0.48f, 140.0f, std::max(140.0f, 220.0f));
    const float gioiHanNutTren = std::max(140.0f, rongManHinh - 202.0f);
    return std::min(rongMongMuon, gioiHanNutTren);
}

Rectangle bangNguoiChoi(int rongManHinh, int caoManHinh, bool duoi)
{
    const float rongTinh = rongBangNguoiChoi(rongManHinh);
    const float leX = rongManHinh < 900 ? 12.0f : 14.0f;
    const float rong = std::min(rongTinh, std::max(1.0f, rongManHinh - leX * 2.0f));
    const float cao = rong * 0.515f;
    const float leY = rongManHinh < 900 ? (duoi ? 16.0f : 10.0f) : 14.0f;
    return { leX, duoi ? caoManHinh - cao - leY : leY, rong, cao };
}

Rectangle nutHanhDong(int rongManHinh, int caoManHinh, int chiSo)
{
    if (rongManHinh < 900)
    {
        const float hudRong = rongBangNguoiChoi(rongManHinh);
        const float hudCao = hudRong * 0.515f;
        const float khoang = 6.0f;
        const float rong = (rongManHinh - 16.0f - khoang * 2.0f) / 3.0f;
        const float cao = std::min(rong * 0.34f, 44.0f);
        const int hang = chiSo / 3;
        const int cot = chiSo % 3;
        return { 8.0f + cot * (rong + khoang),
            8.0f + hudCao + 6.0f + hang * (cao + 5.0f), rong, cao };
    }
    const float rong = std::clamp(rongManHinh * 0.195f, 220.0f, std::max(220.0f, 310.0f));
    const float cao = rong * 0.36f;
    const float khoang = 14.0f;
    const float tong = cao * 5.0f + khoang * 4.0f;
    return { rongManHinh - rong - 14.0f,
        (caoManHinh - tong) * 0.5f + chiSo * (cao + khoang), rong, cao };
}

template <std::size_t N>
int ganNhat(const std::array<float, N>& mang, float giaTri)
{
    int ketQua = 0;
    float saiSo = std::abs(giaTri - mang[0]);
    for (int i = 1; i < static_cast<int>(N); ++i)
    {
        const float moi = std::abs(giaTri - mang[i]);
        if (moi < saiSo) { saiSo = moi; ketQua = i; }
    }
    return ketQua;
}

template <std::size_t N>
float nuaKhoangGan(const std::array<float, N>& mang, int i)
{
    const float truoc = i > 0 ? mang[i] - mang[i - 1] : mang[1] - mang[0];
    const float sau = i + 1 < static_cast<int>(N) ? mang[i + 1] - mang[i] : mang[N - 1] - mang[N - 2];
    return std::min(truoc, sau) * 0.48f;
}
}

void BoCucVanDau::datLichSu(bool hien) { coLichSu = hien; }

Rectangle BoCucVanDau::vungLichSu(int w, int h)
{
    const Rectangle top=bangNguoiChoiXanh(w,h), bottom=bangNguoiChoiDo(w,h);
    if(w<900) return {12, bottom.y-140, static_cast<float>(w)-24, 128};
    const Rectangle board=vungBanCo(w,h);
    return {14, top.y+top.height+16, std::max(100.0f,board.x-42),
        std::max(110.0f,bottom.y-top.y-top.height-32)};
}

Rectangle BoCucVanDau::vungBanCo(int rongManHinh, int caoManHinh)
{
    if (rongManHinh < 900)
    {
        const float hudRong = rongBangNguoiChoi(rongManHinh);
        const float hudCao = hudRong * 0.515f;
        const float nutRong = (rongManHinh - 28.0f) / 3.0f;
        const float nutCao = std::min(nutRong * 0.34f, 44.0f);
        const float tren = 8.0f + hudCao + 6.0f + nutCao * 2.0f + 13.0f;
        const float duoi = std::max(tren + 1.0f, caoManHinh - hudCao - 16.0f - (coLichSu ? 152.0f : 0.0f));
        const float khoangDoc = std::max(1.0f, duoi - tren);
        const float khoangNgang = std::max(1.0f, rongManHinh - 20.0f);
        const float cao = std::max(1.0f, std::min(khoangDoc, khoangNgang / TyLeBanDaCat));
        const float rong = cao * TyLeBanDaCat;
        const float y = tren + std::max(0.0f, (khoangDoc - cao) * 0.5f);
        return { (rongManHinh - rong) * 0.5f, y, rong, cao };
    }
    const float rong = std::max(1.0f, std::min({ std::max(1.0f, caoManHinh - 24.0f) * TyLeBanDaCat,
        std::max(1.0f, rongManHinh * 0.48f), 680.0f }));
    const float cao = rong / TyLeBanDaCat;
    return { (rongManHinh - rong) * 0.5f, (caoManHinh - cao) * 0.5f, rong, cao };
}

Rectangle BoCucVanDau::banTapTrung(int w, int h)
{
    // Chọn cách đặt khung người chơi bên trái hoặc trên/dưới để bàn cờ lớn nhất.
    const float leDoc = std::clamp(h * 0.18f, 118.0f, 154.0f);
    const float benTrai = std::min(w - 2 * LeBenTapTrung, (h - 56.0f) * TyLeBanDaCat);
    const float trenDuoi = std::min(w - 44.0f, (h - 2 * leDoc) * TyLeBanDaCat);
    const float rong = std::max({ 1.0f, benTrai, trenDuoi });
    const float cao = rong / TyLeBanDaCat;
    return { (w - rong) / 2, (h - cao) / 2, rong, cao };
}

Rectangle BoCucVanDau::nutCaiDatTapTrung(int w, int h)
{
    const float rong = banTapTrung(w, h).x >= LeBenTapTrung ? 184.0f :
        std::clamp(w * 0.31f, 96.0f, 150.0f);
    return { w - 14.0f - rong, 14.0f, rong, rong * 0.34f };
}

Rectangle BoCucVanDau::bangTapTrung(int w, int h, bool tren)
{
    const Rectangle ban = banTapTrung(w, h);
    const bool benTrai = ban.x >= LeBenTapTrung;
    const float rong = benTrai ? std::min(rongBangNguoiChoi(w), ban.x - 44.0f) :
        std::clamp(nutCaiDatTapTrung(w, h).x - 32.0f, 1.0f, 280.0f);
    const float cao = std::min(rong * 0.515f, benTrai ? h * 0.36f : ban.y - 46.0f);
    return { 14.0f, tren ? 14.0f : h - cao - 14.0f, rong, cao };
}

Vector2 BoCucVanDau::tamO(Rectangle banCo, ViTri viTri)
{
    return { banCo.x + banCo.width * Cot[viTri.cot], banCo.y + banCo.height * Hang[viTri.hang] };
}

bool BoCucVanDau::oDuoiChuot(Rectangle banCo, Vector2 chuot, ViTri& ketQua)
{
    const float x = (chuot.x - banCo.x) / banCo.width;
    const float y = (chuot.y - banCo.y) / banCo.height;
    const int cot = ganNhat(Cot, x);
    const int hang = ganNhat(Hang, y);
    if (std::abs(x - Cot[cot]) > nuaKhoangGan(Cot, cot) ||
        std::abs(y - Hang[hang]) > nuaKhoangGan(Hang, hang)) return false;
    ketQua = { hang, cot };
    return true;
}

Rectangle BoCucVanDau::bangNguoiChoiDo(int w, int h) { return bangNguoiChoi(w, h, true); }
Rectangle BoCucVanDau::bangNguoiChoiXanh(int w, int h) { return bangNguoiChoi(w, h, false); }
Rectangle BoCucVanDau::nutLuuVan(int w, int h) { return nutHanhDong(w, h, 0); }
Rectangle BoCucVanDau::nutXinThua(int w, int h) { return nutHanhDong(w, h, 1); }
Rectangle BoCucVanDau::nutCauHoa(int w, int h) { return nutHanhDong(w, h, 2); }
Rectangle BoCucVanDau::nutHoanNuoc(int w, int h)
{
    return nutHanhDong(w, h, 3);
}
Rectangle BoCucVanDau::nutLamLai(int w, int h)
{
    return nutHanhDong(w, h, 4);
}
Rectangle BoCucVanDau::nutMenuPhu(int w, int)
{
    return w < 900 ? Rectangle{ static_cast<float>(w - 54), 8, 46, 44 } :
        Rectangle{ static_cast<float>(w - 68), 10, 58, 56 };
}
Rectangle BoCucVanDau::nutGoiYNuocDi(int w, int)
{
    return w < 900 ? Rectangle{ static_cast<float>(w - 182), 8, 120, 44 } :
        Rectangle{ static_cast<float>(w - 282), 10, 202, 56 };
}
Rectangle BoCucVanDau::nutVeMenu(int w, int h)
{
    if (w < 900)
    {
        const float rong = std::min(190.0f, std::max(148.0f, w * 0.44f));
        return { w - rong - 8.0f, static_cast<float>(h - 56), rong, 48.0f };
    }
    return nutHanhDong(w, h, 5);
}

Rectangle BoCucVanDau::nguonNguoiChoiDo() { return { 44, 1078, 360, 424 }; }
Rectangle BoCucVanDau::nguonNguoiChoiXanh() { return { 44, 36, 360, 410 }; }
Rectangle BoCucVanDau::nguonNutXinThua() { return { 1626, 54, 1100, 420 }; }
Rectangle BoCucVanDau::nguonNutCauHoa() { return { 1626, 530, 1100, 430 }; }
Rectangle BoCucVanDau::nguonNutHoanNuoc() { return { 1626, 1014, 1100, 430 }; }
