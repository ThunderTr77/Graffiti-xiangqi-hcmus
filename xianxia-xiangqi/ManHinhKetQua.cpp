#include "ManHinhKetQua.h"

#include "DuongDanTaiNguyen.h"
#include "GiaoDienGraffiti.h"
#include "UiDungChung.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <string>
#include <utility>

namespace Ui
{
namespace
{
std::string catChuTheoRong(Font font, const char* text, float co, float rongToiDa)
{
    std::string ketQua = text ? text : "";
    if (rongChu(font, ketQua.c_str(), co) <= rongToiDa) return ketQua;
    constexpr const char* BaCham = "...";
    while (!ketQua.empty() && rongChu(font, (ketQua + BaCham).c_str(), co) > rongToiDa)
    {
        std::size_t dauKyTu = ketQua.size() - 1;
        while (dauKyTu > 0 &&
            (static_cast<unsigned char>(ketQua[dauKyTu]) & 0xc0u) == 0x80u)
            --dauKyTu;
        ketQua.resize(dauKyTu);
    }
    return ketQua.empty() ? std::string(BaCham) : ketQua + BaCham;
}

void veChuCat(Font font, const char* text, Rectangle khung, float co,
    Color mau, bool canGiua = false)
{
    co = std::min(co, std::max(10.0f, khung.height * 0.78f));
    const std::string daCat = catChuTheoRong(font, text, co, std::max(1.0f, khung.width));
    const float rong = rongChu(font, daCat.c_str(), co);
    const float x = canGiua ? khung.x + (khung.width - rong) * 0.5f : khung.x;
    BeginScissorMode(static_cast<int>(std::floor(khung.x)), static_cast<int>(std::floor(khung.y)),
        std::max(1, static_cast<int>(std::ceil(khung.width))),
        std::max(1, static_cast<int>(std::ceil(khung.height))));
    veChu(font, daCat.c_str(), x, khung.y + (khung.height - co) * 0.45f, co, mau);
    EndScissorMode();
}
}
}

namespace
{
constexpr float Pi = 3.14159265358979323846f;

Color mauPhe(Phe phe)
{
    return phe == Phe::Do ? GiaoDien::DoSon : GiaoDien::Teal;
}

Color voiAlpha(Color mau, unsigned char alpha)
{
    mau.a = alpha;
    return mau;
}

Vector2 xoayDiem(Vector2 diem, Vector2 tam, float gocDeg)
{
    const float rad = gocDeg * Pi / 180.0f;
    const float c = std::cos(rad);
    const float s = std::sin(rad);
    const float x = diem.x - tam.x;
    const float y = diem.y - tam.y;
    return { tam.x + x * c - y * s, tam.y + x * s + y * c };
}

std::array<Vector2, 4> gocKhung(Rectangle vung, float gocDeg)
{
    const Vector2 tam{ vung.x + vung.width * 0.5f, vung.y + vung.height * 0.5f };
    return {
        xoayDiem({ vung.x, vung.y }, tam, gocDeg),
        xoayDiem({ vung.x + vung.width, vung.y }, tam, gocDeg),
        xoayDiem({ vung.x + vung.width, vung.y + vung.height }, tam, gocDeg),
        xoayDiem({ vung.x, vung.y + vung.height }, tam, gocDeg)
    };
}

void veHinhChuNhatXoay(Rectangle vung, float gocDeg, Color mau)
{
    DrawRectanglePro({ vung.x + vung.width * 0.5f, vung.y + vung.height * 0.5f,
        vung.width, vung.height }, { vung.width * 0.5f, vung.height * 0.5f }, gocDeg, mau);
}

void veVienKhungXoay(Rectangle vung, float gocDeg, Color mau, float day)
{
    const auto goc = gocKhung(vung, gocDeg);
    for (std::size_t i = 0; i < goc.size(); ++i)
        DrawLineEx(goc[i], goc[(i + 1) % goc.size()], day, mau);
}

void veEllipseXoay(Rectangle vung, float gocDeg, Color mau, bool vien = false, float day = 1.0f)
{
    constexpr int SoDoan = 24;
    const Vector2 tam{ vung.x + vung.width * 0.5f, vung.y + vung.height * 0.5f };
    std::array<Vector2, SoDoan + 1> bien{};
    for (int i = 0; i <= SoDoan; ++i)
    {
        const float t = 2.0f * Pi * i / SoDoan;
        const float rung = 1.0f + ((i * 17) % 5 - 2) * 0.007f;
        bien[i] = xoayDiem({ tam.x + std::cos(t) * vung.width * 0.5f * rung,
            tam.y + std::sin(t) * vung.height * 0.5f * rung }, tam, gocDeg);
    }
    if (vien)
    {
        for (int i = 0; i < SoDoan; ++i)
            DrawLineEx(bien[i], bien[i + 1], day * (0.88f + (i % 3) * 0.08f), mau);
        return;
    }
    std::array<Vector2, SoDoan + 2> quat{};
    quat[0] = tam;
    for (int i = 0; i <= SoDoan; ++i) quat[i + 1] = bien[SoDoan - i];
    DrawTriangleFan(quat.data(), static_cast<int>(quat.size()), mau);
}

std::string inHoaNhan(const char* text)
{
    std::string kq = text ? text : "";
    // Font noi dung chi nap bo glyph Viet thuong; bo dau rieng cho nhan chu hoa
    // nho de khong hien o vuong/"?" khi dung cac glyph Viet hoa hiem gap.
    constexpr std::array<std::pair<const char*, const char*>, 7> DauTiengViet{
        std::pair{"ố", "o"}, std::pair{"ư", "u"}, std::pair{"ớ", "o"},
        std::pair{"ờ", "o"}, std::pair{"ế", "e"}, std::pair{"đ", "d"},
        std::pair{"ộ", "o"}
    };
    for (const auto& [thuong, hoa] : DauTiengViet)
    {
        std::size_t viTri = 0;
        while ((viTri = kq.find(thuong, viTri)) != std::string::npos)
        {
            kq.replace(viTri, std::char_traits<char>::length(thuong), hoa);
            viTri += std::char_traits<char>::length(hoa);
        }
    }
    for (char& kyTu : kq)
    {
        const unsigned char ma = static_cast<unsigned char>(kyTu);
        if (ma < 128) kyTu = static_cast<char>(std::toupper(ma));
    }
    return kq;
}

KhoaChu khoaLyDo(const BoDieuKhienVan& van)
{
    if (van.ketQua() == KetQuaVan::Hoa) return KhoaChu::Hoa;
    switch (van.thongBaoVan().loai)
    {
    case LoaiThongBao::HetGio: return KhoaChu::HetGio;
    case LoaiThongBao::XinThua: return KhoaChu::DaXinThua;
    default: return KhoaChu::ChieuHet;
    }
}

Rectangle chuyenVungAnh(const Texture2D& texture, Rectangle nguon,
    float x0, float y0, float x1, float y1, float w, float h)
{
    const float trai = (texture.width * x0 - nguon.x) / nguon.width * w;
    const float tren = (texture.height * y0 - nguon.y) / nguon.height * h;
    const float phai = (texture.width * x1 - nguon.x) / nguon.width * w;
    const float duoi = (texture.height * y1 - nguon.y) / nguon.height * h;
    const float x = std::clamp(trai, 0.0f, w);
    const float y = std::clamp(tren, 0.0f, h);
    return { x, y, std::max(1.0f, std::clamp(phai, 0.0f, w) - x),
        std::max(1.0f, std::clamp(duoi, 0.0f, h) - y) };
}

void vePolaroid(const Texture2D& avatar, Rectangle anh, Color mau, float gocDeg,
    bool haiBangKeo = false)
{
    const float vien = std::clamp(anh.width * 0.085f, 4.0f, 7.0f);
    const Rectangle khung{ anh.x - vien, anh.y - vien, anh.width + vien * 2.0f,
        anh.height + vien * 2.0f + std::clamp(anh.height * 0.13f, 5.0f, 10.0f) };
    veHinhChuNhatXoay({ khung.x + 4.0f, khung.y + 6.0f, khung.width, khung.height },
        gocDeg, Color{ 0, 0, 0, 72 });
    veHinhChuNhatXoay(khung, gocDeg, Color{ 248, 241, 215, 255 });
    veHinhChuNhatXoay(anh, gocDeg, mau);
    if (avatar.id != 0)
    {
        DrawTexturePro(avatar, Ui::nguonPhuKin(avatar, anh.width, anh.height),
            { anh.x + anh.width * 0.5f, anh.y + anh.height * 0.5f, anh.width, anh.height },
            { anh.width * 0.5f, anh.height * 0.5f }, gocDeg, WHITE);
    }
    veVienKhungXoay(khung, gocDeg, Color{ 61, 52, 42, 150 }, 1.4f);
    veVienKhungXoay(anh, gocDeg, Color{ 50, 42, 36, 145 }, 1.0f);

    const float keoH = std::clamp(khung.height * 0.15f, 8.0f, 13.0f);
    GiaoDien::veBangKeo({ khung.x - khung.width * 0.08f, khung.y - keoH * 0.25f,
        khung.width * 0.48f, keoH }, gocDeg - 8.0f);
    if (haiBangKeo)
        GiaoDien::veBangKeo({ khung.x + khung.width * 0.64f, khung.y + khung.height - keoH * 0.68f,
            khung.width * 0.38f, keoH }, gocDeg + 7.0f);
}

void veAvatarHoa(const Texture2D& do_, const Texture2D& xanh, Rectangle khung, float canh)
{
    const float nho = canh * 0.78f;
    vePolaroid(do_, { khung.x, khung.y + canh * 0.10f, nho, nho },
        GiaoDien::DoSon, -3.0f);
    vePolaroid(xanh, { khung.x + canh * 0.54f, khung.y, nho, nho },
        GiaoDien::Teal, 2.4f, true);
}

void veStickerPhe(Font font, Rectangle vung, const char* nhan, Color mau, float gocDeg)
{
    veEllipseXoay({ vung.x + 3.0f, vung.y + 4.0f, vung.width, vung.height },
        gocDeg, Color{ 0, 0, 0, 68 });
    veEllipseXoay(vung, gocDeg, mau);
    veEllipseXoay(vung, gocDeg, Color{ 255, 248, 222, 220 }, true, 1.8f);

    float co = std::clamp(vung.height * 0.44f, 9.0f, 14.0f);
    Vector2 kichThuoc = MeasureTextEx(font, nhan, co, co * 0.025f);
    if (kichThuoc.x > vung.width * 0.78f)
    {
        co *= vung.width * 0.78f / std::max(1.0f, kichThuoc.x);
        kichThuoc = MeasureTextEx(font, nhan, co, co * 0.025f);
    }
    const Vector2 tam{ vung.x + vung.width * 0.5f, vung.y + vung.height * 0.5f };
    DrawTextPro(font, nhan, tam, { kichThuoc.x * 0.5f, kichThuoc.y * 0.5f },
        gocDeg, co, co * 0.025f, GiaoDien::Kem);
}

void veChipLyDo(Font font, Rectangle vung, const char* nhan, float gocDeg)
{
    GiaoDien::veToGiay(vung, Color{ 236, 222, 184, 255 }, false, gocDeg);
    float co = std::clamp(vung.height * 0.46f, 12.0f, 19.0f);
    Vector2 kichThuoc = MeasureTextEx(font, nhan, co, co * 0.025f);
    if (kichThuoc.x > vung.width * 0.82f)
    {
        co *= vung.width * 0.82f / std::max(1.0f, kichThuoc.x);
        kichThuoc = MeasureTextEx(font, nhan, co, co * 0.025f);
    }
    const Vector2 tam{ vung.x + vung.width * 0.5f, vung.y + vung.height * 0.5f };
    DrawTextPro(font, nhan, tam, { kichThuoc.x * 0.5f, kichThuoc.y * 0.5f },
        gocDeg, co, co * 0.025f, GiaoDien::Muc);
}

void veVoCuc(Rectangle vung, Color mau);

void veMemo(Font fontNhan, Font fontGiaTri, Rectangle dong, const char* nhan,
    const char* giaTri, Color mauNhan, bool hep, std::size_t chiSo, bool voCuc = false)
{
    constexpr std::array<float, 3> LechX{ 2.0f, -3.0f, 3.0f };
    constexpr std::array<float, 3> TiLeRong{ 0.92f, 0.86f, 0.90f };
    constexpr std::array<Color, 3> MauGiay{
        Color{ 242, 227, 190, 246 }, Color{ 235, 220, 184, 246 },
        Color{ 246, 230, 193, 246 }
    };
    const float rong = dong.width;
    const float canPhai = chiSo == 1 ? dong.width - rong : 0.0f;
    const Rectangle memo{ dong.x + canPhai + LechX[chiSo % LechX.size()], dong.y,
        rong, dong.height - 3.0f };
    GiaoDien::veToGiay(memo, MauGiay[chiSo % MauGiay.size()], false, 0.0f);

    const float rongNhan = memo.width * (hep ? 0.36f : 0.31f);
    const float khe = hep ? 7.0f : 14.0f;
    const std::string nhanHoa = inHoaNhan(nhan);
    GiaoDien::veVetSon({memo.x + 5, memo.y + 5, rongNhan, memo.height - 16}, GiaoDien::Chanh, -2, 1);
    const float coNhan = hep ? 11.0f : std::clamp(memo.height * 0.34f, 10.0f, 21.0f);
    const float coGiaTri = std::clamp(memo.height * 0.42f, 14.0f, 28.0f);
    Ui::veChuCat(fontNhan, nhanHoa.c_str(),
        { memo.x + 10.0f, memo.y + 5.0f, rongNhan - 10.0f, memo.height - 14.0f },
        coNhan, GiaoDien::Muc);
    const Rectangle khungGiaTri{ memo.x + rongNhan + khe, memo.y + 2.0f,
        memo.width - rongNhan - khe - 10.0f, memo.height - 10.0f };
    Ui::veChuCat(fontGiaTri, giaTri, khungGiaTri, coGiaTri, GiaoDien::Muc);
    GiaoDien::veGachTay({ memo.x + 10.0f, memo.y + memo.height - 9.0f },
        { memo.x + 10.0f + memo.width * (0.42f + 0.055f * static_cast<float>(chiSo)),
            memo.y + memo.height - 8.0f + static_cast<float>(static_cast<int>(chiSo) - 1) },
        voiAlpha(mauNhan, 150), 2.2f);

    if (voCuc)
    {
        const float rongChu = Ui::rongChu(fontGiaTri, giaTri, coGiaTri);
        const float x = std::min(khungGiaTri.x + rongChu + 7.0f,
            khungGiaTri.x + khungGiaTri.width - coGiaTri * 1.10f);
        veVoCuc({ x, memo.y + memo.height * 0.34f, coGiaTri * 1.08f, coGiaTri * 0.54f },
            GiaoDien::Muc);
    }
}

struct ThongTinThoiGian
{
    int daChoi = 0;
    int gioiHan = 0;
    bool voHan = false;
};

ThongTinThoiGian tinhThoiGian(const BoDieuKhienVan& van)
{
    const float conLaiDo = std::max(0.0f, van.thoiGianDo());
    const float conLaiXanh = std::max(0.0f, van.thoiGianXanh());
    const float conLaiLonNhat = std::max(conLaiDo, conLaiXanh);

    // Cac moc nay la ba gioi han dong ho ma man cai dat dang cung cap. Bo dieu
    // khien chi cong khai hai dong ho con lai, nen chon moc nho nhat van bao
    // phu dong ho lon nhat de khoi dao thu tu "gioi han / da choi".
    constexpr std::array<int, 3> CacMocGioiHan{ 300, 600, 900 };
    int gioiHan = 0;
    for (const int moc : CacMocGioiHan)
    {
        if (conLaiLonNhat <= moc + 0.5f)
        {
            gioiHan = moc;
            break;
        }
    }
    if (gioiHan == 0 && conLaiLonNhat > 0.5f)
        gioiHan = static_cast<int>(std::ceil(conLaiLonNhat / 60.0f)) * 60;

    if (conLaiLonNhat <= 0.5f && van.thongBaoVan().loai != LoaiThongBao::HetGio)
        return { 0, 0, true };
    if (gioiHan == 0) gioiHan = 300;

    const float conLaiItNhat = std::min(conLaiDo, conLaiXanh);
    const int daChoi = std::clamp(static_cast<int>(std::lround(gioiHan - conLaiItNhat)),
        0, gioiHan);
    return { daChoi, gioiHan, false };
}

void veVoCuc(Rectangle vung, Color mau)
{
    constexpr int SoDoan = 32;
    Vector2 truoc{};
    for (int i = 0; i <= SoDoan; ++i)
    {
        const float t = 2.0f * PI * i / SoDoan;
        const Vector2 p{ vung.x + vung.width * (0.5f + 0.46f * std::sin(t)),
            vung.y + vung.height * (0.5f + 0.34f * std::sin(t) * std::cos(t)) };
        if (i > 0) DrawLineEx(truoc, p, std::max(1.5f, vung.height * 0.09f), mau);
        truoc = p;
    }
}

constexpr std::array<Vector2, 16> HinhBaoNut{
    Vector2{ 0.018f, 0.055f }, Vector2{ 0.245f, 0.018f },
    Vector2{ 0.515f, 0.035f }, Vector2{ 0.770f, 0.012f },
    Vector2{ 0.982f, 0.060f }, Vector2{ 0.994f, 0.285f },
    Vector2{ 0.980f, 0.535f }, Vector2{ 0.996f, 0.925f },
    Vector2{ 0.760f, 0.982f }, Vector2{ 0.505f, 0.962f },
    Vector2{ 0.235f, 0.988f }, Vector2{ 0.012f, 0.935f },
    Vector2{ 0.025f, 0.705f }, Vector2{ 0.006f, 0.515f },
    Vector2{ 0.022f, 0.315f }, Vector2{ 0.008f, 0.155f }
};

std::array<Vector2, HinhBaoNut.size()> diemHinhBaoNut(Rectangle vung, Vector2 lech = {},
    float gocDeg = 0.0f)
{
    std::array<Vector2, HinhBaoNut.size()> kq{};
    const Vector2 tam{ vung.x + vung.width * 0.5f + lech.x,
        vung.y + vung.height * 0.5f + lech.y };
    for (std::size_t i = 0; i < HinhBaoNut.size(); ++i)
        kq[i] = xoayDiem({ vung.x + HinhBaoNut[i].x * vung.width + lech.x,
            vung.y + HinhBaoNut[i].y * vung.height + lech.y }, tam, gocDeg);
    return kq;
}

void veMatNut(Rectangle vung, Color mau, Vector2 lech = {}, float gocDeg = 0.0f)
{
    const auto diem = diemHinhBaoNut(vung, lech, gocDeg);
    std::array<Vector2, HinhBaoNut.size() + 2> quat{};
    quat[0] = { vung.x + vung.width * 0.5f + lech.x,
        vung.y + vung.height * 0.5f + lech.y };
    for (std::size_t i = 0; i < diem.size(); ++i)
        quat[i + 1] = diem[diem.size() - 1 - i];
    quat.back() = quat[1];
    DrawTriangleFan(quat.data(), static_cast<int>(quat.size()), mau);
}

void veVienNut(Rectangle vung, Color mau, float day, float gocDeg = 0.0f)
{
    const auto diem = diemHinhBaoNut(vung, {}, gocDeg);
    for (std::size_t i = 0; i < diem.size(); ++i)
        DrawLineEx(diem[i], diem[(i + 1) % diem.size()], day, mau);
}

bool veNutKetQua(Font font, Rectangle vung, const char* nhan, bool chinh, bool dangChon,
    float gocDeg = 0.0f)
{
    const bool hover = CheckCollisionPointRec(GetMousePosition(), vung);
    if (dangChon || hover)
    {
        const Rectangle son{ vung.x - 7.0f, vung.y + 3.0f,
            vung.width + 14.0f, vung.height + 2.0f };
        GiaoDien::veVetSon(son, Color{ 200, 243, 29, 180 }, -0.8f, 0.70f);
    }

    veMatNut(vung, Color{ 0, 0, 0, 88 }, { 5.0f, 6.0f }, gocDeg);
    veMatNut(vung, chinh ? GiaoDien::Chanh : GiaoDien::Muc, {}, gocDeg);
    veVienNut(vung, GiaoDien::Kem, dangChon || hover ? 4.0f : 3.2f, gocDeg);

    const Color mauChu = chinh ? GiaoDien::Muc : GiaoDien::Kem;
    float co = std::max(11.0f, vung.height * 0.42f);
    const float rongToiDa = vung.width * 0.82f;
    const float rong = Ui::rongChu(font, nhan, co);
    if (rong > rongToiDa) co *= rongToiDa / std::max(1.0f, rong);
    const float rongSau = Ui::rongChu(font, nhan, co);
    const Vector2 kichThuoc{ rongSau, co };
    DrawTextPro(font, nhan,
        { vung.x + vung.width * 0.5f, vung.y + vung.height * 0.5f },
        { kichThuoc.x * 0.5f, kichThuoc.y * 0.50f }, gocDeg, co,
        std::max(0.0f, co * 0.025f), mauChu);
    return hover && IsMouseButtonReleased(MOUSE_BUTTON_LEFT);
}
}

ManHinhKetQua::ManHinhKetQua(const TaiNguyenGame& taiNguyen) : taiNguyen_(&taiNguyen) {}

ManHinhKetQua::~ManHinhKetQua()
{
    if (!IsWindowReady()) return;
    if (nenRong_.id != 0) UnloadTexture(nenRong_);
    if (nenDoc_.id != 0) UnloadTexture(nenDoc_);
}

void ManHinhKetQua::taiNenKetQua() const
{
    if (daTaiNen_) return;
    daTaiNen_ = true;
    const auto goc = DuongDanTaiNguyen::timThuMucTaiNguyen();
    if (!goc) return;
    const std::filesystem::path thuMucBrand = *goc / "asset" / "Brand";
    const std::filesystem::path rong = thuMucBrand / "result-bg.png";
    const std::filesystem::path doc = thuMucBrand / "result-bg-narrow.png";
    const std::filesystem::path tam = *goc / "asset" / "Clean Runtime" / "background-clean.png";
    nenRong_ = LoadTexture((std::filesystem::exists(rong) ? rong : tam).string().c_str());
    nenDoc_ = LoadTexture((std::filesystem::exists(doc) ? doc : tam).string().c_str());
    if (nenRong_.id != 0) SetTextureFilter(nenRong_, TEXTURE_FILTER_BILINEAR);
    if (nenDoc_.id != 0) SetTextureFilter(nenDoc_, TEXTURE_FILTER_BILINEAR);
}

void ManHinhKetQua::datTaiNguyen(const TaiNguyenGame& taiNguyen)
{
    taiNguyen_ = &taiNguyen;
}

std::optional<int> ManHinhKetQua::ve(const BoDieuKhienVan& van, Font font,
    const BanDich& d, int mucChon, bool xemTruoc) const
{
    const int w = GetScreenWidth();
    const int h = GetScreenHeight();
    const bool hep = w < 700 || static_cast<float>(w) / std::max(1, h) < 0.78f;
    const Font fontTieuDe = taiNguyen_ ? taiNguyen_->fontTieuDe() : font;
    const Font fontNoiDung = taiNguyen_ ? taiNguyen_->fontNoiDung() : font;
    const Font fontDam = taiNguyen_ ? taiNguyen_->fontNoiDungDam() : font;
    hieuUng_.capNhat(GetFrameTime());

    const bool hoa = van.ketQua() == KetQuaVan::Hoa;
    const Phe pheThang = van.ketQua() == KetQuaVan::XanhThang ? Phe::Xanh : Phe::Do;
    const bool thuaMay = !hoa && van.cheDo() == CheDoChoi::DauMay && pheThang == Phe::Xanh;
    const Phe pheNoiBat = thuaMay ? Phe::Do : pheThang;
    const KhoaChu khoaKetQua = hoa ? KhoaChu::Hoa :
        (thuaMay ? KhoaChu::ThatBai : KhoaChu::ChienThang);
    const Color mauKetQua = hoa ? GiaoDien::Teal :
        (thuaMay ? GiaoDien::DoSon : GiaoDien::Chanh);
    const std::string tenNoiBat = hoa ? van.tenDo() + "  &  " + van.tenXanh() :
        (pheNoiBat == Phe::Do ? van.tenDo() : van.tenXanh());
    Texture2D avatar{};
    if (taiNguyen_ && !hoa)
        avatar = pheNoiBat == Phe::Do ? taiNguyen_->avatarDo() : taiNguyen_->avatarXanh();

    const int theHe = van.thongBaoVan().theHe;
    if (theHeKetQua_ != theHe)
    {
        theHeKetQua_ = theHe;
        const KieuHieuUngKetQua kieu = hoa ? KieuHieuUngKetQua::Hoa :
            (thuaMay ? KieuHieuUngKetQua::Thua : KieuHieuUngKetQua::Thang);
        hieuUng_.batDauKetQua(kieu, d.lay(khoaKetQua), tenNoiBat, avatar);
    }

    taiNenKetQua();
    const Texture2D nen = hep ? nenDoc_ : nenRong_;
    ClearBackground(BLACK);
    Ui::veNenPhuKin(nen, BLANK);
    const Rectangle nguon = Ui::nguonPhuKin(nen, static_cast<float>(w), static_cast<float>(h));
    const Rectangle giay = nen.id != 0
        ? chuyenVungAnh(nen, nguon, 0.14f, 0.08f, 0.86f, 0.74f,
            static_cast<float>(w), static_cast<float>(h))
        : Rectangle{ 0.06f * w, 0.08f * h, 0.88f * w, 0.66f * h };
    const Rectangle daiNut = nen.id != 0
        ? chuyenVungAnh(nen, nguon, 0.14f, 0.76f, 0.86f, 0.94f,
            static_cast<float>(w), static_cast<float>(h))
        : Rectangle{ 0.06f * w, 0.76f * h, 0.88f * w, 0.18f * h };
    const float le = std::clamp(giay.width * (hep ? 0.055f : 0.10f), 16.0f, 86.0f);
    const Rectangle noiDung{ giay.x + le, giay.y, giay.width - le * 2.0f, giay.height };
    const float titleY = h * 0.09f;
    const float titleH = h * 0.19f;
    const char* nhanLon = hoa ? (d.ngonNgu() == NgonNgu::TiengViet ? "HÒA" : "DRAW") : d.lay(khoaKetQua);
    const float coTieuDe = Ui::coChuVuaKhung(fontTieuDe, nhanLon,
        hep ? 52.0f : std::clamp(h * 0.082f, 62.0f, 88.0f),
        noiDung.width - (hep ? 12.0f : 80.0f), hep ? 28.0f : 44.0f);
    const float rongTieuDe = Ui::rongChu(fontTieuDe, nhanLon, coTieuDe);
    const float xTieuDe = giay.x + (giay.width - rongTieuDe) * 0.5f;
    const Rectangle vetTieuDe{ xTieuDe - (hep ? 16.0f : 28.0f),
        titleY + titleH * 0.13f, rongTieuDe + (hep ? 32.0f : 56.0f), titleH * 0.72f };
    // Native lettering: no raster background, correct localization and crisp edges.
    const Color accent = hoa ? Color{32,164,239,255} :
        (thuaMay ? Color{245,44,55,255} : Color{255,153,24,255});
    const Rectangle splash{xTieuDe-24, titleY+titleH*0.22f,
        rongTieuDe+48, titleH*0.56f};
    GiaoDien::veVetSon(splash, accent, -5.0f, 1.0f);
    GiaoDien::veGachTay({splash.x-15,splash.y+splash.height},
        {splash.x+splash.width+18,splash.y+splash.height*0.45f}, accent, 8);
    const Vector2 label{xTieuDe,titleY+(titleH-coTieuDe)*0.45f};
    GiaoDien::veChuStencil(fontTieuDe, nhanLon,
        {label.x+4,label.y+6},coTieuDe,accent,BLACK,5);
    GiaoDien::veChuStencil(fontTieuDe, nhanLon,label,coTieuDe,
        GiaoDien::Kem,BLACK,hep ? 2.8f : 4.0f);

    GiaoDien::veVetSon({ giay.x + giay.width * 0.025f, giay.y + giay.height * 0.59f,
        std::clamp(giay.width * 0.08f, 24.0f, 72.0f), 16.0f },
        voiAlpha(mauKetQua, 62), -7.0f, 0.38f);
    if (!hep)
        GiaoDien::veVetSon({ giay.x + giay.width * 0.90f, giay.y + giay.height * 0.25f,
            std::clamp(giay.width * 0.065f, 30.0f, 64.0f), 14.0f },
            voiAlpha(mauKetQua, 52), 9.0f, 0.32f);

    const float reasonY = std::max(titleY + titleH, h * 0.285f);
    const char* lyDo = d.lay(khoaLyDo(van));
    const float reasonH = std::clamp(h * 0.040f, 29.0f, 38.0f);
    const float coLyDo = hep ? 15.0f : 18.0f;
    const float reasonW = std::clamp(Ui::rongChu(fontDam, lyDo, coLyDo) + 34.0f,
        112.0f, std::min(noiDung.width * 0.68f, 300.0f));
    veChipLyDo(fontDam,
        { giay.x + (giay.width - reasonW) * 0.5f, reasonY, reasonW, reasonH },
        lyDo, hoa ? 1.2f : -1.1f);

    const float playerY = std::max(reasonY + reasonH + (hep ? 9.0f : 12.0f), h * 0.33f);
    const float playerH = std::clamp(h * 0.085f, 62.0f, 88.0f);
    const float avatarSize = std::min({ playerH - 16.0f, 68.0f, noiDung.width * 0.17f });
    const Rectangle khungAvatar{ noiDung.x + (hep ? 2.0f : 5.0f),
        playerY + (playerH - avatarSize) * 0.42f,
        avatarSize, avatarSize };
    Texture2D avatarDo{}, avatarXanh{};
    if (taiNguyen_)
    {
        avatarDo = taiNguyen_->avatarDo();
        avatarXanh = taiNguyen_->avatarXanh();
    }
    if (hoa) veAvatarHoa(avatarDo, avatarXanh, khungAvatar, avatarSize);
    else vePolaroid(avatar, khungAvatar, mauPhe(pheNoiBat),
        pheNoiBat == Phe::Do ? -2.4f : 2.1f, true);

    const float rongAvatar = hoa ? avatarSize * 1.36f : avatarSize + 12.0f;
    const float tenX = khungAvatar.x + rongAvatar + (hep ? 10.0f : 20.0f);
    const float tenRong = std::max(36.0f, noiDung.x + noiDung.width - tenX);
    const float coTen = hep ? 20.0f : 29.0f;
    const float stickerH = hep ? 22.0f : 27.0f;
    const float stickerW = hep ? 64.0f : 88.0f;
    const float tenY = playerY + playerH * (hoa ? 0.05f : 0.22f);
    const float rongTenToiDa = hoa ? tenRong : std::max(30.0f, tenRong - stickerW - 9.0f);
    const std::string tenDaCat = Ui::catChuTheoRong(fontTieuDe, tenNoiBat.c_str(),
        coTen, rongTenToiDa);
    Ui::veChuCat(fontTieuDe, tenDaCat.c_str(),
        { tenX, tenY, rongTenToiDa, playerH * 0.54f }, coTen, GiaoDien::Muc);
    if (hoa)
    {
        const float ySticker = playerY + playerH * 0.55f;
        const float w = hep ? 58.0f : 78.0f;
        veStickerPhe(fontDam, { tenX, ySticker, w, stickerH },
            d.lay(KhoaChu::PheDo), GiaoDien::DoSon, -2.0f);
        veStickerPhe(fontDam, { tenX + w + 5.0f, ySticker - 1.0f, w, stickerH },
            d.lay(KhoaChu::PheXanh), GiaoDien::Teal, 1.8f);
    }
    else
    {
        const float rongTen = Ui::rongChu(fontTieuDe, tenDaCat.c_str(), coTen);
        const float xSticker = std::min(tenX + rongTen + 7.0f,
            noiDung.x + noiDung.width - stickerW);
        veStickerPhe(fontDam,
            { xSticker, tenY + playerH * 0.08f, stickerW, stickerH },
            d.lay(pheNoiBat == Phe::Do ? KhoaChu::PheDo : KhoaChu::PheXanh),
            mauPhe(pheNoiBat), pheNoiBat == Phe::Do ? 1.6f : -1.4f);
    }

    const float receiptY = std::max(playerY + playerH + (hep ? 10.0f : 16.0f), h * 0.44f);
    const float receiptBottom = std::min(giay.y + giay.height - (hep ? 26.0f : 12.0f),
        h * (hep ? 0.685f : 0.72f));
    const float receiptH = std::max(150.0f, receiptBottom - receiptY);
    const float lineH = receiptH / 3.0f;
    char soNuoc[32]{};
    std::snprintf(soNuoc, sizeof(soNuoc), "%d", static_cast<int>(van.lichSu().size()));
    char thoiGian[64]{};
    const ThongTinThoiGian thongTinThoiGian = tinhThoiGian(van);
    if (thongTinThoiGian.voHan)
        std::snprintf(thoiGian, sizeof(thoiGian), "%02d:%02d  /",
            thongTinThoiGian.daChoi / 60, thongTinThoiGian.daChoi % 60);
    else
        std::snprintf(thoiGian, sizeof(thoiGian), "%02d:%02d  /  %02d:%02d",
            thongTinThoiGian.daChoi / 60, thongTinThoiGian.daChoi % 60,
            thongTinThoiGian.gioiHan / 60, thongTinThoiGian.gioiHan % 60);

    const char* nhanCheDo = d.ngonNgu() == NgonNgu::TiengViet ? "Chế độ" : "Mode";
    const char* giaTriCheDo = d.lay(van.cheDo() == CheDoChoi::HaiNguoi
        ? KhoaChu::HaiNguoi : KhoaChu::DauMay);
    const std::array<const char*, 3> nhanDong{
        d.lay(KhoaChu::SoNuoc), d.lay(KhoaChu::ThoiGianVan), nhanCheDo
    };
    const std::array<const char*, 3> giaTriDong{ soNuoc, thoiGian, giaTriCheDo };
    for (std::size_t i = 0; i < nhanDong.size(); ++i)
        veMemo(fontDam, fontNoiDung,
            { noiDung.x, receiptY + lineH * i, noiDung.width, lineH },
            nhanDong[i], giaTriDong[i], GiaoDien::DoSon, hep, i,
            i == 1 && thongTinThoiGian.voHan);

    if (xemTruoc)
    {
        const float rong = std::min(noiDung.width, hep ? 280.0f : 300.0f);
        const Rectangle nutQuayLai{ daiNut.x + (daiNut.width - rong) * 0.5f,
            daiNut.y + (daiNut.height - 58.0f) * 0.5f, rong, 58.0f };
        if (veNutKetQua(fontTieuDe, nutQuayLai, d.lay(KhoaChu::QuayLai),
            true, false, -1.5f)) return 2;
        return std::nullopt;
    }

    Rectangle nutChoiLai{};
    Rectangle nutXemLai{};
    Rectangle nutMenu{};
    if (hep)
    {
        const float gap = 6.0f;
        const float nutH = std::max(36.0f, (daiNut.height - 16.0f - gap * 2.0f) / 3.0f);
        const float tong = nutH * 3.0f + gap * 2.0f;
        const float yDau = daiNut.y + (daiNut.height - tong) * 0.5f;
        const float x = noiDung.x;
        nutChoiLai = { x, yDau, noiDung.width, nutH };
        nutXemLai = { x, yDau + nutH + gap, noiDung.width, nutH };
        nutMenu = { x, yDau + (nutH + gap) * 2.0f, noiDung.width, nutH };
    }
    else
    {
        const float gap = std::clamp(noiDung.width * 0.018f, 12.0f, 20.0f);
        const float nutH = std::clamp(daiNut.height * 0.48f, 58.0f, 76.0f);
        const float nutW = (noiDung.width - gap * 2.0f) / 3.0f;
        const float y = daiNut.y + (daiNut.height - nutH) * 0.5f;
        nutChoiLai = { noiDung.x, y, nutW, nutH };
        nutXemLai = { nutChoiLai.x + nutW + gap, y, nutW, nutH };
        nutMenu = { nutXemLai.x + nutW + gap, y, nutW, nutH };
    }

    if (veNutKetQua(fontTieuDe, nutChoiLai, d.lay(KhoaChu::ChoiLai), true,
        mucChon == 0, -1.5f)) return 0;
    if (veNutKetQua(fontTieuDe, nutXemLai, d.lay(KhoaChu::XemLai), false, mucChon == 1)) return 1;
    if (veNutKetQua(fontTieuDe, nutMenu, d.lay(KhoaChu::VeMenuChinh), false, mucChon == 2)) return 2;
    return std::nullopt;
}
