#include "UiDungChung.h"
#include <algorithm>

namespace Ui
{
void veChu(Font font, const char* text, float x, float y, float co, Color mau)
{
    DrawTextEx(font, text, { x, y }, co, co * 0.035f, mau);
}

float rongChu(Font font, const char* text, float co)
{
    return MeasureTextEx(font, text, co, co * 0.035f).x;
}

bool veNut(Font font, Rectangle khung, const char* text, bool dangChon, Color mauNhan)
{
    const bool hover = CheckCollisionPointRec(GetMousePosition(), khung);
    const Color nen = dangChon || hover ? Color{ 45, 40, 42, 244 } : Color{ 18, 18, 21, 226 };
    DrawRectangleRounded(khung, 0.14f, 8, nen);
    DrawRectangleRoundedLinesEx(khung, 0.14f, 8, dangChon ? 4.0f : 2.0f,
        dangChon ? mauNhan : Color{ mauNhan.r, mauNhan.g, mauNhan.b, 150 });
    DrawLineEx({ khung.x + 15, khung.y + khung.height - 9 },
        { khung.x + khung.width - 15, khung.y + khung.height - 9 }, 3.0f, mauNhan);
    const float co = std::min(25.0f, khung.height * 0.43f);
    veChu(font, text, khung.x + (khung.width - rongChu(font, text, co)) * 0.5f,
        khung.y + (khung.height - co) * 0.46f, co, RAYWHITE);
    return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

void veNenTexture(const Texture2D& texture, Color phuMau)
{
    const float tiLe = std::max(GetScreenWidth() / static_cast<float>(texture.width),
        GetScreenHeight() / static_cast<float>(texture.height));
    const float rongNguon = GetScreenWidth() / tiLe;
    const float caoNguon = GetScreenHeight() / tiLe;
    DrawTexturePro(texture,
        { (texture.width - rongNguon) * 0.5f, (texture.height - caoNguon) * 0.5f, rongNguon, caoNguon },
        { 0, 0, static_cast<float>(GetScreenWidth()), static_cast<float>(GetScreenHeight()) }, {}, 0, WHITE);
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), phuMau);
}
}
