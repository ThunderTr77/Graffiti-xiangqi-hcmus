#include "ManHinhDangTai.h"

#include "UiDungChung.h"

#include <algorithm>
#include <cstdio>

namespace
{
void veHinhBinhHanh(Rectangle khung, float doNghieng, Color mau)
{
    const Vector2 trenTrai{ khung.x + doNghieng, khung.y };
    const Vector2 trenPhai{ khung.x + khung.width, khung.y };
    const Vector2 duoiPhai{ khung.x + khung.width - doNghieng, khung.y + khung.height };
    const Vector2 duoiTrai{ khung.x, khung.y + khung.height };
    DrawTriangle(trenTrai, duoiTrai, trenPhai, mau);
    DrawTriangle(trenPhai, duoiTrai, duoiPhai, mau);
}

void veVienHinhBinhHanh(Rectangle khung, float doNghieng, float doDay, Color mau)
{
    const Vector2 diem[] = {
        { khung.x + doNghieng, khung.y },
        { khung.x + khung.width, khung.y },
        { khung.x + khung.width - doNghieng, khung.y + khung.height },
        { khung.x, khung.y + khung.height }
    };
    for (int i = 0; i < 4; ++i)
        DrawLineEx(diem[i], diem[(i + 1) % 4], doDay, mau);
}
}

void ManHinhDangTai::ve(Font fontTieuDe, Font fontNoiDung, const BanDich& d,
    const Texture2D* nen, float tienDo)
{
    const int rong = GetScreenWidth();
    const int cao = GetScreenHeight();
    const float tienDoHopLe = std::clamp(tienDo, 0.0f, 1.0f);

    if (nen != nullptr && nen->id != 0 && nen->width > 0 && nen->height > 0)
        Ui::veNenTexture(*nen, Color{ 7, 7, 11, 178 });
    else
        DrawRectangleGradientV(0, 0, rong, cao, Color{ 30, 32, 38, 255 }, Color{ 5, 6, 9, 255 });

    const char* tieuDe = d.lay(KhoaChu::TieuDe);
    const float coTieuDe = std::clamp(rong * 0.078f, 52.0f, 106.0f);
    const float rongTieuDe = Ui::rongChu(fontTieuDe, tieuDe, coTieuDe);
    const float xTieuDe = (rong - rongTieuDe) * 0.5f;
    const float yTieuDe = std::max(38.0f, cao * 0.20f - coTieuDe * 0.5f);
    Ui::veChu(fontTieuDe, tieuDe, xTieuDe + 4.0f, yTieuDe + 6.0f,
        coTieuDe, Color{ 0, 0, 0, 190 });
    Ui::veChu(fontTieuDe, tieuDe, xTieuDe, yTieuDe, coTieuDe,
        Color{ 245, 242, 230, 255 });

    const float rongThanh = std::clamp(rong * 0.58f, 270.0f, 780.0f);
    const float caoThanh = std::clamp(cao * 0.055f, 28.0f, 44.0f);
    const float xThanh = (rong - rongThanh) * 0.5f;
    const float yThanh = cao * 0.55f;
    const float nghieng = caoThanh * 0.45f;
    const Rectangle khungThanh{ xThanh, yThanh, rongThanh, caoThanh };
    veHinhBinhHanh(khungThanh, nghieng, Color{ 13, 15, 18, 245 });

    const float dem = 6.0f;
    const Rectangle longThanh{ xThanh + dem, yThanh + dem,
        std::max(0.0f, rongThanh - dem * 2.0f), std::max(0.0f, caoThanh - dem * 2.0f) };
    const float rongDaTai = longThanh.width * tienDoHopLe;
    if (rongDaTai > 1.0f)
    {
        const float nghiengMau = std::min(nghieng * 0.62f, rongDaTai * 0.45f);
        veHinhBinhHanh({ longThanh.x, longThanh.y, rongDaTai, longThanh.height },
            nghiengMau, Color{ 200, 243, 29, 255 });
    }
    veVienHinhBinhHanh(khungThanh, nghieng, 3.0f, Color{ 248, 248, 244, 255 });

    char dongTrangThai[96]{};
    std::snprintf(dongTrangThai, sizeof(dongTrangThai), "%s %d%%", d.lay(KhoaChu::DangTai),
        static_cast<int>(tienDoHopLe * 100.0f + 0.5f));
    const float coTrangThai = std::clamp(cao * 0.041f, 25.0f, 38.0f);
    const float rongTrangThai = Ui::rongChu(fontNoiDung, dongTrangThai, coTrangThai);
    Ui::veChu(fontNoiDung, dongTrangThai, (rong - rongTrangThai) * 0.5f,
        yThanh + caoThanh + std::max(20.0f, cao * 0.035f), coTrangThai,
        Color{ 245, 245, 239, 255 });
}
