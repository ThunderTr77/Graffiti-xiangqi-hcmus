#pragma once
#include <raylib.h>

namespace Ui
{
void veChu(Font font, const char* text, float x, float y, float co, Color mau);
float rongChu(Font font, const char* text, float co);
bool veNut(Font font, Rectangle khung, const char* text, bool dangChon, Color mauNhan);
void veNenTexture(const Texture2D& texture, Color phuMau = Color{ 0, 0, 0, 55 });
}
