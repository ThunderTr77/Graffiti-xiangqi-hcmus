#pragma once
#include <raylib.h>

#include <string>

namespace Ui
{
void veChu(Font font, const char* text, float x, float y, float co, Color mau);
float rongChu(Font font, const char* text, float co);
bool veNut(Font font, Rectangle khung, const char* text, bool dangChon, Color mauNhan);
void veNenTexture(const Texture2D& texture, Color phuMau = Color{ 0, 0, 0, 55 });
Rectangle nguonPhuKin(const Texture2D& texture, float rongDich, float caoDich,
    float tamX = 0.5f, float tamY = 0.5f);
void veNenPhuKin(const Texture2D& texture, Color phuMau = Color{ 0, 0, 0, 55 },
    float tamX = 0.5f, float tamY = 0.5f);
float coChuVuaKhung(Font font, const char* text, float coMongMuon, float rongToiDa,
    float coNhoNhat = 10.0f);
float veDoanChu(Font font, const std::string& text, Rectangle khung, float co,
    float gianDong, Color mau);
}
