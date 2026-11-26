#include "UiDungChung.h"
#include <algorithm>
#include <string>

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

Rectangle nguonPhuKin(const Texture2D& texture, float rongDich, float caoDich,
    float tamX, float tamY)
{
    if (texture.width <= 0 || texture.height <= 0 || rongDich <= 0.0f || caoDich <= 0.0f)
        return {};
    const float tyLe = std::max(rongDich / texture.width, caoDich / texture.height);
    const float rongNguon = rongDich / tyLe;
    const float caoNguon = caoDich / tyLe;
    const float x = std::clamp(texture.width * tamX - rongNguon * 0.5f,
        0.0f, texture.width - rongNguon);
    const float y = std::clamp(texture.height * tamY - caoNguon * 0.5f,
        0.0f, texture.height - caoNguon);
    return { x, y, rongNguon, caoNguon };
}

void veNenPhuKin(const Texture2D& texture, Color phuMau, float tamX, float tamY)
{
    if (texture.id == 0 || texture.width <= 0 || texture.height <= 0)
    {
        DrawRectangleGradientV(0, 0, GetScreenWidth(), GetScreenHeight(),
            Color{ 38, 40, 46, 255 }, Color{ 7, 8, 11, 255 });
        return;
    }
    DrawTexturePro(texture,
        nguonPhuKin(texture, static_cast<float>(GetScreenWidth()), static_cast<float>(GetScreenHeight()), tamX, tamY),
        { 0, 0, static_cast<float>(GetScreenWidth()), static_cast<float>(GetScreenHeight()) }, {}, 0.0f, WHITE);
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), phuMau);
}

float coChuVuaKhung(Font font, const char* text, float coMongMuon, float rongToiDa,
    float coNhoNhat)
{
    const float rong = rongChu(font, text, coMongMuon);
    if (rong <= rongToiDa || rong <= 0.0f) return coMongMuon;
    return std::max(coNhoNhat, coMongMuon * rongToiDa / rong);
}

float veDoanChu(Font font, const std::string& text, Rectangle khung, float co,
    float gianDong, Color mau)
{
    std::string dong;
    std::string tu;
    float y = khung.y;
    const float buoc = co * gianDong;
    auto veDong = [&]()
    {
        if (dong.empty() || y + co > khung.y + khung.height) return;
        veChu(font, dong.c_str(), khung.x, y, co, mau);
        y += buoc;
        dong.clear();
    };
    for (std::size_t i = 0; i <= text.size() && y + co <= khung.y + khung.height; ++i)
    {
        const char c = i < text.size() ? text[i] : '\n';
        if (c == ' ' || c == '\n')
        {
            if (!tu.empty())
            {
                const std::string thu = dong.empty() ? tu : dong + " " + tu;
                if (!dong.empty() && rongChu(font, thu.c_str(), co) > khung.width) veDong();
                dong = dong.empty() ? tu : dong + " " + tu;
                tu.clear();
            }
            if (c == '\n') veDong();
        }
        else tu.push_back(c);
    }
    return y;
}
}
