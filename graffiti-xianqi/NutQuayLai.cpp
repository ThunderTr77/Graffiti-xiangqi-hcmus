#include "NutQuayLai.h"

#include "UiDungChung.h"

#include <algorithm>

Rectangle NutQuayLai::boCuc(int rongManHinh, int caoManHinh)
{
    const float rong = rongManHinh < 700 ? std::clamp(rongManHinh * 0.42f, 150.0f, 190.0f) :
        std::clamp(rongManHinh * 0.255f, 250.0f, 360.0f);
    const float cao = rong * (300.0f / 760.0f);
    const float le = rongManHinh < 700 ? 8.0f : 14.0f;
    return { rongManHinh - rong - le, caoManHinh - cao - le, rong, cao };
}

bool NutQuayLai::chuaDiem(Rectangle khung, Vector2 diem)
{
    return diem.x >= khung.x && diem.x < khung.x + khung.width &&
        diem.y >= khung.y && diem.y < khung.y + khung.height;
}

bool NutQuayLai::ve(const Texture2D& texture, Font font, const BanDich& banDich)
{
    const Rectangle khung = boCuc(GetScreenWidth(), GetScreenHeight());
    const bool hover = chuaDiem(khung, GetMousePosition());
    DrawTexturePro(texture, { 0, 0, static_cast<float>(texture.width), static_cast<float>(texture.height) },
        khung, {}, 0, hover ? Color{ 255, 255, 255, 255 } : Color{ 238, 238, 238, 255 });
    if (hover) DrawRectangleRoundedLinesEx(khung, 0.08f, 6, 3, Color{ 255, 232, 116, 245 });
    const char* nhan = banDich.lay(KhoaChu::QuayLai);
    const float co = std::clamp(khung.height * 0.29f, 15.0f, 31.0f);
    const Rectangle than{ khung.x + khung.width * 0.35f, khung.y, khung.width * 0.61f, khung.height };
    Ui::veChu(font, nhan, than.x + (than.width - Ui::rongChu(font, nhan, co)) * 0.5f,
        than.y + (than.height - co) * 0.45f, co, Color{ 18, 16, 18, 255 });
    return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}
