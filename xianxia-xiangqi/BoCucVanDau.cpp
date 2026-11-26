#include "BoCucVanDau.h"

#include <algorithm>
#include <array>
#include <cmath>

namespace
{
constexpr std::array<float, 9> Cot{
    0.1116f, 0.2121f, 0.3103f, 0.4063f, 0.5000f,
    0.5938f, 0.6875f, 0.7857f, 0.8906f
};
constexpr std::array<float, 10> Hang{
    0.1217f, 0.2000f, 0.2733f, 0.3650f, 0.4533f,
    0.5467f, 0.6250f, 0.7083f, 0.7833f, 0.8583f
};

Rectangle bangNguoiChoi(int rongManHinh, int caoManHinh, bool duoi)
{
    const float rong = rongManHinh < 900 ? std::clamp(rongManHinh * 0.42f, 140.0f, 220.0f) :
        std::clamp(rongManHinh * 0.235f, 250.0f, 350.0f);
    const float cao = rong * 0.515f;
    const float le = rongManHinh < 900 ? 8.0f : 14.0f;
    return { le, duoi ? caoManHinh - cao - le : le, rong, cao };
}

Rectangle nutHanhDong(int rongManHinh, int caoManHinh, int chiSo)
{
    if (rongManHinh < 900)
    {
        const float hudRong = std::clamp(rongManHinh * 0.42f, 140.0f, 220.0f);
        const float hudCao = hudRong * 0.515f;
        const float khoang = 6.0f;
        const float rong = (rongManHinh - 16.0f - khoang * 3.0f) / 4.0f;
        const float cao = std::min(rong * 0.36f, 52.0f);
        return { 8.0f + chiSo * (rong + khoang), 8.0f + hudCao + 6.0f, rong, cao };
    }
    const float rong = std::clamp(rongManHinh * 0.195f, 220.0f, 310.0f);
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

Rectangle BoCucVanDau::vungBanCo(int rongManHinh, int caoManHinh)
{
    if (rongManHinh < 900)
    {
        const float hudRong = std::clamp(rongManHinh * 0.42f, 140.0f, 220.0f);
        const float hudCao = hudRong * 0.515f;
        const float nutRong = (rongManHinh - 34.0f) / 4.0f;
        const float nutCao = std::min(nutRong * 0.36f, 52.0f);
        const float tren = 8.0f + hudCao + 6.0f + nutCao + 8.0f;
        const float duoi = caoManHinh - hudCao - 16.0f;
        const float cao = std::max(160.0f, std::min(duoi - tren, (rongManHinh - 20.0f) * (2400.0f / 1792.0f)));
        const float rong = cao * (1792.0f / 2400.0f);
        return { (rongManHinh - rong) * 0.5f, tren + (duoi - tren - cao) * 0.5f, rong, cao };
    }
    const float cao = std::min(caoManHinh - 24.0f, 870.0f);
    const float rong = cao * (1792.0f / 2400.0f);
    return { (rongManHinh - rong) * 0.5f, (caoManHinh - cao) * 0.5f, rong, cao };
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
Rectangle BoCucVanDau::nutHoanNuoc(int w, int h) { return nutHanhDong(w, h, 3); }
Rectangle BoCucVanDau::nutMenuPhu(int w, int) { return { static_cast<float>(w - 58), 14, 44, 36 }; }
Rectangle BoCucVanDau::nutGoiYNuocDi(int w, int)
{
    return w < 900 ? Rectangle{ static_cast<float>(w - 116), 8, 52, 36 } :
        Rectangle{ static_cast<float>(w - 218), 14, 146, 36 };
}
Rectangle BoCucVanDau::nutVeMenu(int w, int h)
{
    if (w < 900) return { static_cast<float>(w - 142), static_cast<float>(h - 50), 134, 42 };
    return nutHanhDong(w, h, 4);
}

Rectangle BoCucVanDau::nguonNguoiChoiDo() { return { 44, 1078, 360, 424 }; }
Rectangle BoCucVanDau::nguonNguoiChoiXanh() { return { 44, 36, 360, 410 }; }
Rectangle BoCucVanDau::nguonNutXinThua() { return { 1626, 54, 1100, 420 }; }
Rectangle BoCucVanDau::nguonNutCauHoa() { return { 1626, 530, 1100, 430 }; }
Rectangle BoCucVanDau::nguonNutHoanNuoc() { return { 1626, 1014, 1100, 430 }; }
