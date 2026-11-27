#include "GiaoDienGraffiti.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstring>

namespace
{
constexpr float Pi = 3.14159265358979323846f;
constexpr int SoDiemToiDa = 60;

struct BoSinh
{
    std::uint32_t trangThai;

    explicit BoSinh(std::uint32_t seed) : trangThai(seed != 0 ? seed : 0x9e3779b9u) {}

    std::uint32_t tiep()
    {
        trangThai ^= trangThai << 13;
        trangThai ^= trangThai >> 17;
        trangThai ^= trangThai << 5;
        return trangThai;
    }

    float donVi()
    {
        return static_cast<float>(tiep() & 0x00ffffffu) / static_cast<float>(0x01000000u);
    }

    float trong(float nho, float lon)
    {
        return nho + (lon - nho) * donVi();
    }

    int nguyen(int nho, int lon)
    {
        return nho + static_cast<int>(tiep() % static_cast<std::uint32_t>(lon - nho + 1));
    }
};

std::uint32_t bitCua(float giaTri)
{
    std::uint32_t bit = 0;
    std::memcpy(&bit, &giaTri, sizeof(bit));
    return bit;
}

void tron(std::uint32_t& hash, std::uint32_t giaTri)
{
    hash ^= giaTri + 0x9e3779b9u + (hash << 6) + (hash >> 2);
    hash *= 16777619u;
}

std::uint32_t taoSeed(Rectangle vung, Color mau, float gocDeg, std::uint32_t muoi)
{
    std::uint32_t hash = 2166136261u ^ muoi;
    tron(hash, bitCua(vung.x));
    tron(hash, bitCua(vung.y));
    tron(hash, bitCua(vung.width));
    tron(hash, bitCua(vung.height));
    tron(hash, bitCua(gocDeg));
    tron(hash, static_cast<std::uint32_t>(mau.r) |
        (static_cast<std::uint32_t>(mau.g) << 8) |
        (static_cast<std::uint32_t>(mau.b) << 16) |
        (static_cast<std::uint32_t>(mau.a) << 24));
    return hash;
}

Color voiAlpha(Color mau, float heSo)
{
    mau.a = static_cast<unsigned char>(std::clamp(
        static_cast<int>(std::lround(mau.a * std::clamp(heSo, 0.0f, 1.0f))), 0, 255));
    return mau;
}

Vector2 xoayQuanh(Vector2 diem, Vector2 tam, float gocDeg)
{
    const float rad = gocDeg * Pi / 180.0f;
    const float c = std::cos(rad);
    const float s = std::sin(rad);
    const float x = diem.x - tam.x;
    const float y = diem.y - tam.y;
    return { tam.x + x * c - y * s, tam.y + x * s + y * c };
}

Vector2 diemCucBo(Rectangle vung, float x, float y, float gocDeg)
{
    const Vector2 tam{ vung.x + vung.width * 0.5f, vung.y + vung.height * 0.5f };
    return xoayQuanh({ vung.x + x, vung.y + y }, tam, gocDeg);
}

struct DaGiac
{
    std::array<Vector2, SoDiemToiDa> diem{};
    int soDiem = 0;
};

DaGiac taoDaGiacRach(Rectangle vung, float gocDeg, std::uint32_t seed,
    int moiCanh, float doRachNho = 0.004f, float doRachLon = 0.020f)
{
    DaGiac kq;
    BoSinh rng(seed);
    const int n = std::clamp(moiCanh, 2, SoDiemToiDa / 4);
    const float buocX = vung.width / n;
    const float buocY = vung.height / n;

    auto them = [&](float x, float y, int canh)
    {
        const float dau = rng.donVi() < 0.5f ? -1.0f : 1.0f;
        const float rach = rng.trong(doRachNho, doRachLon);
        const float tiepTuyen = rng.trong(-0.0035f, 0.0035f);
        if (canh == 0 || canh == 2)
        {
            y += dau * vung.height * rach;
            x += vung.width * tiepTuyen;
        }
        else
        {
            x += dau * vung.width * rach;
            y += vung.height * tiepTuyen;
        }
        kq.diem[kq.soDiem++] = diemCucBo(vung, x, y, gocDeg);
    };

    for (int i = 0; i < n; ++i) them(i * buocX, 0.0f, 0);
    for (int i = 0; i < n; ++i) them(vung.width, i * buocY, 1);
    for (int i = 0; i < n; ++i) them(vung.width - i * buocX, vung.height, 2);
    for (int i = 0; i < n; ++i) them(0.0f, vung.height - i * buocY, 3);
    return kq;
}

void veDaGiac(const DaGiac& daGiac, Color mau, Vector2 lech = {})
{
    if (daGiac.soDiem < 3) return;
    std::array<Vector2, SoDiemToiDa + 2> quat{};
    Vector2 tam{};
    for (int i = 0; i < daGiac.soDiem; ++i)
    {
        tam.x += daGiac.diem[i].x;
        tam.y += daGiac.diem[i].y;
    }
    tam.x = tam.x / daGiac.soDiem + lech.x;
    tam.y = tam.y / daGiac.soDiem + lech.y;
    quat[0] = tam;
    // raylib bat face-culling cho tam giac 2D; dao thu tu de fan co winding CCW
    // trong he toa do man hinh (truc Y huong xuong).
    for (int i = 0; i < daGiac.soDiem; ++i)
        quat[i + 1] = { daGiac.diem[daGiac.soDiem - 1 - i].x + lech.x,
            daGiac.diem[daGiac.soDiem - 1 - i].y + lech.y };
    quat[daGiac.soDiem + 1] = quat[1];
    DrawTriangleFan(quat.data(), daGiac.soDiem + 2, mau);
}

void veVienDaGiac(const DaGiac& daGiac, Color mau, float day, Vector2 lech = {})
{
    if (daGiac.soDiem < 2) return;
    for (int i = 0; i < daGiac.soDiem; ++i)
    {
        const Vector2 a{ daGiac.diem[i].x + lech.x, daGiac.diem[i].y + lech.y };
        const Vector2 b{ daGiac.diem[(i + 1) % daGiac.soDiem].x + lech.x,
            daGiac.diem[(i + 1) % daGiac.soDiem].y + lech.y };
        const float dayLech = day * (0.82f + 0.28f * ((i * 37) % 11) / 10.0f);
        DrawLineEx(a, b, std::max(0.5f, dayLech), mau);
    }
}

void veEllipseXoay(Vector2 tam, float banKinhX, float banKinhY, float gocDeg, Color mau)
{
    constexpr int SoDoan = 14;
    std::array<Vector2, SoDoan + 2> diem{};
    diem[0] = tam;
    const float rad = gocDeg * Pi / 180.0f;
    const float c = std::cos(rad);
    const float s = std::sin(rad);
    for (int i = 0; i <= SoDoan; ++i)
    {
        const float t = -2.0f * Pi * i / SoDoan;
        const float x = std::cos(t) * banKinhX;
        const float y = std::sin(t) * banKinhY;
        diem[i + 1] = { tam.x + x * c - y * s, tam.y + x * s + y * c };
    }
    DrawTriangleFan(diem.data(), static_cast<int>(diem.size()), mau);
}

float khoangChu(float co)
{
    return std::max(0.0f, co * 0.025f);
}

void veChuVienXoay(Font font, const char* text, Vector2 viTri, Vector2 goc,
    float gocDeg, float co, Color mauChu, Color mauVien, float dayVien)
{
    constexpr std::array<Vector2, 12> Huong{
        Vector2{-1, 0}, Vector2{1, 0}, Vector2{0, -1}, Vector2{0, 1},
        Vector2{-0.707f, -0.707f}, Vector2{0.707f, -0.707f},
        Vector2{-0.707f, 0.707f}, Vector2{0.707f, 0.707f},
        Vector2{-0.35f, -0.94f}, Vector2{0.35f, -0.94f},
        Vector2{-0.35f, 0.94f}, Vector2{0.35f, 0.94f}
    };
    for (const Vector2 huong : Huong)
        DrawTextPro(font, text,
            { viTri.x + huong.x * dayVien, viTri.y + huong.y * dayVien }, goc,
            gocDeg, co, khoangChu(co), mauVien);
    DrawTextPro(font, text, viTri, goc, gocDeg, co, khoangChu(co), mauChu);
}
}

namespace GiaoDien
{
const Color Chanh{ 200, 243, 29, 255 };
const Color DoSon{ 238, 49, 49, 255 };
const Color Teal{ 18, 202, 193, 255 };
const Color Kem{ 248, 245, 230, 255 };
const Color Than{ 26, 26, 27, 255 };
const Color Muc{ 18, 18, 20, 255 };

void veTuong(const Texture2D& anh, float doToi, unsigned seed)
{
    const int rong = GetScreenWidth();
    const int cao = GetScreenHeight();
    if (rong <= 0 || cao <= 0) return;

    if (anh.id != 0 && anh.width > 0 && anh.height > 0)
    {
        const float tiLe = std::max(rong / static_cast<float>(anh.width),
            cao / static_cast<float>(anh.height));
        const float rongNguon = rong / tiLe;
        const float caoNguon = cao / tiLe;
        DrawTexturePro(anh,
            { (anh.width - rongNguon) * 0.5f, (anh.height - caoNguon) * 0.5f,
                rongNguon, caoNguon },
            { 0.0f, 0.0f, static_cast<float>(rong), static_cast<float>(cao) },
            {}, 0.0f, WHITE);
    }
    else
    {
        DrawRectangleGradientV(0, 0, rong, cao, Color{ 48, 48, 49, 255 }, Color{ 21, 21, 23, 255 });
    }

    DrawRectangle(0, 0, rong, cao, Color{ 0, 0, 0,
        static_cast<unsigned char>(std::lround(std::clamp(doToi, 0.0f, 1.0f) * 190.0f)) });

    BoSinh rng(seed ^ 0x4f1bbcddu);
    const int soHat = std::clamp((rong * cao) / 1500, 260, 1100);
    for (int i = 0; i < soHat; ++i)
    {
        const Vector2 p{ rng.trong(0.0f, static_cast<float>(rong)),
            rng.trong(0.0f, static_cast<float>(cao)) };
        const float r = rng.trong(0.35f, 1.45f);
        const unsigned char mucXam = static_cast<unsigned char>(rng.nguyen(160, 235));
        DrawCircleV(p, r, Color{ mucXam, mucXam, mucXam,
            static_cast<unsigned char>(rng.nguyen(6, 14)) });
    }

    const float banKinh = std::max(rong, cao) * 0.82f;
    const Color toi{ 0, 0, 0, 118 };
    const Color trong{ 0, 0, 0, 0 };
    DrawCircleGradient({ 0.0f, 0.0f }, banKinh, toi, trong);
    DrawCircleGradient({ static_cast<float>(rong), 0.0f }, banKinh, toi, trong);
    DrawCircleGradient({ 0.0f, static_cast<float>(cao) }, banKinh, toi, trong);
    DrawCircleGradient({ static_cast<float>(rong), static_cast<float>(cao) }, banKinh, toi, trong);
}

void veVetSon(Rectangle vung, Color mau, float gocDeg, float doDam)
{
    if (vung.width <= 0.0f || vung.height <= 0.0f || doDam <= 0.0f) return;
    BoSinh rng(taoSeed(vung, mau, gocDeg, 0x736f6e21u));
    const Vector2 tam{ vung.x + vung.width * 0.5f, vung.y + vung.height * 0.5f };
    const int soStamp = rng.nguyen(52, 76);
    for (int i = 0; i < soStamp; ++i)
    {
        const float heSoCanh = i < 14 ? 1.0f : rng.trong(0.15f, 0.82f);
        const float x = rng.trong(-0.48f, 0.48f) * vung.width * heSoCanh;
        const float y = rng.trong(-0.34f, 0.34f) * vung.height *
            (i < 14 ? rng.trong(0.75f, 1.0f) : 1.0f);
        const Vector2 p = xoayQuanh({ tam.x + x, tam.y + y }, tam, gocDeg);
        const float rx = rng.trong(0.035f, 0.125f) * vung.width;
        const float ry = rng.trong(0.055f, 0.19f) * vung.height;
        const float dam = rng.trong(0.12f, 0.30f) * std::clamp(doDam, 0.0f, 1.0f);
        veEllipseXoay(p, rx, ry, gocDeg + rng.trong(-28.0f, 28.0f), voiAlpha(mau, dam));
    }

    const int soHat = rng.nguyen(180, 260);
    for (int i = 0; i < soHat; ++i)
    {
        const float t = rng.trong(0.0f, 2.0f * Pi);
        const float xa = rng.trong(0.76f, 1.48f);
        const float x = std::cos(t) * vung.width * 0.52f * xa;
        const float y = std::sin(t) * vung.height * 0.52f * xa;
        const Vector2 p = xoayQuanh({ tam.x + x, tam.y + y }, tam, gocDeg);
        const float giam = std::clamp(1.55f - xa, 0.12f, 0.82f);
        DrawCircleV(p, rng.trong(0.45f, std::max(0.8f, std::min(vung.width, vung.height) * 0.018f)) * giam,
            voiAlpha(mau, doDam * rng.trong(0.18f, 0.52f) * giam));
    }

    const int soGiot = rng.nguyen(3, 6);
    for (int i = 0; i < soGiot; ++i)
    {
        const Vector2 batDau = xoayQuanh({ tam.x + rng.trong(-0.38f, 0.38f) * vung.width,
            tam.y + rng.trong(0.10f, 0.34f) * vung.height }, tam, gocDeg);
        const float dai = rng.trong(0.04f, 0.14f) * vung.height;
        const float day = std::max(1.0f, rng.trong(0.010f, 0.028f) * vung.width);
        const Vector2 giua{ batDau.x + rng.trong(-2.2f, 2.2f), batDau.y + dai * 0.52f };
        const Vector2 cuoi{ batDau.x + rng.trong(-2.8f, 2.8f), batDau.y + dai };
        const Color giot = voiAlpha(mau, doDam * rng.trong(0.58f, 0.88f));
        DrawLineEx(batDau, giua, day, giot);
        DrawLineEx(giua, cuoi, day * 0.72f, giot);
        DrawCircleV(cuoi, day * 0.55f, giot);
    }
}

void veHalftone(Rectangle vung, Color mau, float banKinh, float gocDeg, float doDam)
{
    if (vung.width <= 0.0f || vung.height <= 0.0f || banKinh <= 0.0f || doDam <= 0.0f) return;
    const float buoc = std::max(3.0f, banKinh * 2.75f);
    const float rad = gocDeg * Pi / 180.0f;
    const Vector2 huong{ std::cos(rad), std::sin(rad) };
    const std::array<Vector2, 4> goc{
        Vector2{vung.x, vung.y}, Vector2{vung.x + vung.width, vung.y},
        Vector2{vung.x, vung.y + vung.height}, Vector2{vung.x + vung.width, vung.y + vung.height}
    };
    float nho = goc[0].x * huong.x + goc[0].y * huong.y;
    float lon = nho;
    for (const Vector2 p : goc)
    {
        const float chieu = p.x * huong.x + p.y * huong.y;
        nho = std::min(nho, chieu);
        lon = std::max(lon, chieu);
    }

    BoSinh rng(taoSeed(vung, mau, gocDeg, 0x68616c66u));
    int hang = 0;
    for (float y = vung.y + banKinh; y <= vung.y + vung.height; y += buoc, ++hang)
    {
        const float lech = (hang & 1) ? buoc * 0.5f : 0.0f;
        for (float x = vung.x + banKinh + lech; x <= vung.x + vung.width; x += buoc)
        {
            const float chieu = x * huong.x + y * huong.y;
            const float tien = std::clamp((chieu - nho) / std::max(0.001f, lon - nho), 0.0f, 1.0f);
            const float mo = (1.0f - tien) * (0.86f + rng.trong(-0.08f, 0.08f));
            DrawCircleV({ x + rng.trong(-0.35f, 0.35f), y + rng.trong(-0.35f, 0.35f) },
                std::max(0.35f, banKinh * (0.28f + mo * 0.72f)),
                voiAlpha(mau, doDam * mo));
        }
    }
}

void veToGiay(Rectangle vung, Color mauGiay, bool bangKeo, float gocDeg)
{
    if (vung.width <= 0.0f || vung.height <= 0.0f) return;
    const std::uint32_t seed = taoSeed(vung, mauGiay, gocDeg, 0x67696179u);
    const DaGiac giay = taoDaGiacRach(vung, gocDeg, seed, 12);
    veDaGiac(giay, Color{ 0, 0, 0, 70 }, { 5.0f, 7.0f });
    veDaGiac(giay, mauGiay);

    BoSinh rng(seed ^ 0xa511e9b3u);
    const int soHat = std::clamp(static_cast<int>(vung.width * vung.height / 220.0f), 40, 420);
    for (int i = 0; i < soHat; ++i)
    {
        const Vector2 p = diemCucBo(vung, rng.trong(3.0f, std::max(3.0f, vung.width - 3.0f)),
            rng.trong(3.0f, std::max(3.0f, vung.height - 3.0f)), gocDeg);
        const bool toi = (rng.tiep() & 1u) != 0;
        DrawCircleV(p, rng.trong(0.25f, 0.85f),
            toi ? Color{ 70, 61, 48, static_cast<unsigned char>(rng.nguyen(7, 18)) }
                : Color{ 255, 255, 255, static_cast<unsigned char>(rng.nguyen(5, 14)) });
    }
    for (int i = 0; i < 3; ++i)
    {
        const float y = rng.trong(0.18f, 0.82f) * vung.height;
        const float x = rng.trong(0.08f, 0.32f) * vung.width;
        const float dai = rng.trong(0.22f, 0.52f) * vung.width;
        DrawLineEx(diemCucBo(vung, x, y, gocDeg),
            diemCucBo(vung, std::min(vung.width - 4.0f, x + dai), y + rng.trong(-1.8f, 1.8f), gocDeg),
            rng.trong(0.6f, 1.4f), Color{ 91, 75, 57, static_cast<unsigned char>(rng.nguyen(18, 35)) });
    }
    veVienDaGiac(giay, Color{ 54, 48, 42, 105 }, std::max(0.8f, std::min(vung.width, vung.height) * 0.006f));

    if (bangKeo)
    {
        const Rectangle keo{ vung.x + vung.width * 0.30f, vung.y - vung.height * 0.075f,
            vung.width * 0.40f, std::max(12.0f, vung.height * 0.16f) };
        veBangKeo(keo, gocDeg - 3.5f);
    }
}

void veBangKeo(Rectangle vung, float gocDeg)
{
    if (vung.width <= 0.0f || vung.height <= 0.0f) return;
    const Color mauKeo{ 220, 202, 155, 142 };
    const std::uint32_t seed = taoSeed(vung, mauKeo, gocDeg, 0x6b656f21u);
    const DaGiac keo = taoDaGiacRach(vung, gocDeg, seed, 6, 0.006f, 0.035f);
    veDaGiac(keo, Color{ 0, 0, 0, 34 }, { 2.0f, 3.0f });
    veDaGiac(keo, mauKeo);
    veVienDaGiac(keo, Color{ 255, 246, 207, 80 }, 1.0f);

    BoSinh rng(seed ^ 0x72ad39f1u);
    for (int i = 0; i < 9; ++i)
    {
        const float y = (i + 0.7f) * vung.height / 10.0f;
        DrawLineEx(diemCucBo(vung, vung.width * 0.06f, y, gocDeg),
            diemCucBo(vung, vung.width * 0.94f, y + rng.trong(-1.0f, 1.0f), gocDeg),
            rng.trong(0.35f, 0.9f), Color{ 255, 251, 221, static_cast<unsigned char>(rng.nguyen(18, 42)) });
    }
}

void veGachTay(Vector2 tu, Vector2 den, Color mau, float day)
{
    if (day <= 0.0f) return;
    const float dx = den.x - tu.x;
    const float dy = den.y - tu.y;
    const float dai = std::sqrt(dx * dx + dy * dy);
    if (dai < 0.01f) return;
    const Vector2 phap{ -dy / dai, dx / dai };
    Rectangle dau{ tu.x, tu.y, den.x, den.y };
    BoSinh rng(taoSeed(dau, mau, day, 0x62757421u));
    for (int net = 0; net < 3; ++net)
    {
        std::array<Vector2, 7> diem{};
        const float lechNet = rng.trong(-0.22f, 0.22f) * day;
        for (int i = 0; i < static_cast<int>(diem.size()); ++i)
        {
            const float t = i / static_cast<float>(diem.size() - 1);
            const float run = (i == 0 || i + 1 == static_cast<int>(diem.size())) ? 0.0f : rng.trong(-0.34f, 0.34f) * day;
            diem[i] = { tu.x + dx * t + phap.x * (lechNet + run),
                tu.y + dy * t + phap.y * (lechNet + run) };
        }
        for (int i = 0; i + 1 < static_cast<int>(diem.size()); ++i)
            DrawLineEx(diem[i], diem[i + 1], day * rng.trong(0.28f, 0.48f),
                voiAlpha(mau, rng.trong(0.48f, 0.78f)));
    }
}

void veChuStencil(Font font, const char* text, Vector2 viTri, float co,
    Color mauChu, Color mauVien, float dayVien)
{
    if (!text || !*text || co <= 0.0f) return;
    DrawTextEx(font, text, { viTri.x + 3.0f, viTri.y + 3.0f }, co, khoangChu(co), Color{ 0, 0, 0, 180 });
    veChuVienXoay(font, text, viTri, {}, 0.0f, co, mauChu, mauVien, std::max(0.0f, dayVien));

    const Vector2 kichThuoc = MeasureTextEx(font, text, co, khoangChu(co));
    Rectangle vung{ viTri.x, viTri.y, kichThuoc.x, kichThuoc.y };
    BoSinh rng(taoSeed(vung, mauChu, dayVien, 0x7374656eu));
    const int soVet = std::clamp(static_cast<int>(kichThuoc.x / std::max(8.0f, co * 0.55f)), 4, 24);
    for (int i = 0; i < soVet; ++i)
    {
        const Vector2 p{ viTri.x + rng.trong(0.04f, 0.96f) * kichThuoc.x,
            viTri.y + rng.trong(0.22f, 0.82f) * co };
        DrawCircleV(p, rng.trong(0.5f, std::max(0.8f, co * 0.035f)), voiAlpha(mauVien, rng.trong(0.62f, 0.90f)));
    }
}

void veSticker(Font font, Rectangle vung, const char* text,
    Color mauNen, Color mauChu, float gocDeg)
{
    if (vung.width <= 0.0f || vung.height <= 0.0f || !text) return;
    const std::uint32_t seed = taoSeed(vung, mauNen, gocDeg, 0x73746963u);
    const DaGiac sticker = taoDaGiacRach(vung, gocDeg, seed, 8, 0.004f, 0.018f);
    veDaGiac(sticker, Color{ 0, 0, 0, 82 }, { 4.0f, 5.0f });
    veDaGiac(sticker, mauNen);
    veVienDaGiac(sticker, WHITE, 2.0f);

    std::array<char, 256> inHoa{};
    std::size_t i = 0;
    for (; text[i] != '\0' && i + 1 < inHoa.size(); ++i)
    {
        const unsigned char kyTu = static_cast<unsigned char>(text[i]);
        inHoa[i] = kyTu < 128 ? static_cast<char>(std::toupper(kyTu)) : text[i];
    }
    inHoa[i] = '\0';

    float co = std::max(10.0f, vung.height * 0.48f);
    Vector2 kichThuoc = MeasureTextEx(font, inHoa.data(), co, khoangChu(co));
    if (kichThuoc.x > vung.width * 0.84f)
    {
        co *= vung.width * 0.84f / std::max(1.0f, kichThuoc.x);
        kichThuoc = MeasureTextEx(font, inHoa.data(), co, khoangChu(co));
    }
    const Vector2 tam{ vung.x + vung.width * 0.5f, vung.y + vung.height * 0.5f };
    const Vector2 gocChu{ kichThuoc.x * 0.5f, kichThuoc.y * 0.5f };
    veChuVienXoay(font, inHoa.data(), tam, gocChu, gocDeg, co, mauChu, WHITE, 2.0f);
}

bool veNut(Font font, Rectangle vung, const char* nhan, bool chinh, bool dangChon, bool mo)
{
    const bool hover = CheckCollisionPointRec(GetMousePosition(), vung);
    const bool noiBat = dangChon || hover;
    const Color nen = chinh ? Chanh : (mo ? Muc : Kem);
    const Color vien = mo ? Kem : Than;
    const Color chu = chinh || !mo ? Than : Kem;
    const float goc = ((taoSeed(vung, nen, 0.0f, 0x6e757421u) & 0xffffu) / 65535.0f * 2.4f) - 1.2f;

    if (noiBat)
    {
        const Rectangle son{ vung.x - 7.0f, vung.y + 3.0f, vung.width + 14.0f, vung.height + 2.0f };
        veVetSon(son, voiAlpha(Chanh, chinh ? 0.58f : 0.76f), goc - 1.8f, 0.70f);
    }

    const DaGiac giay = taoDaGiacRach(vung, goc, taoSeed(vung, nen, goc, 0x62746e21u), 10, 0.003f, 0.014f);
    veDaGiac(giay, Color{ 0, 0, 0, 88 }, { 5.0f, 6.0f });
    veDaGiac(giay, nen);
    veVienDaGiac(giay, vien, noiBat ? 4.0f : 3.2f);
    veVienDaGiac(giay, voiAlpha(vien, 0.46f), 1.1f, { -1.1f, 0.8f });

    if (nhan && *nhan)
    {
        float co = std::max(11.0f, vung.height * 0.42f);
        Vector2 kichThuoc = MeasureTextEx(font, nhan, co, khoangChu(co));
        if (kichThuoc.x > vung.width * 0.82f)
        {
            co *= vung.width * 0.82f / std::max(1.0f, kichThuoc.x);
            kichThuoc = MeasureTextEx(font, nhan, co, khoangChu(co));
        }
        const Vector2 tam{ vung.x + vung.width * 0.5f, vung.y + vung.height * 0.5f };
        DrawTextPro(font, nhan, tam, { kichThuoc.x * 0.5f, kichThuoc.y * 0.5f },
            goc, co, khoangChu(co), chu);
    }
    return hover && IsMouseButtonReleased(MOUSE_BUTTON_LEFT);
}
}
