#pragma once
#include <raylib.h>

#include <string>

namespace Ui
{
// High-contrast street art palette
constexpr Color MucDen{ 16, 17, 19, 255 };         // Ink black for paper/tape (contrast >= 14:1)
constexpr Color TrangKem{ 248, 245, 230, 255 };     // Paper cream for light text on dark backgrounds
constexpr Color VangChanh{ 200, 243, 29, 255 };     // Electric lime for highlights, win, active states
constexpr Color DoSon{ 238, 49, 49, 255 };          // Vermilion red for loss, errors, red pieces
constexpr Color XanhNgoc{ 18, 202, 193, 255 };      // Vibrant teal for draw, teal pieces, secondary
constexpr Color VangHoPhach{ 249, 209, 63, 255 };   // Amber yellow for selections, warnings
constexpr Color DenBong{ 6, 7, 9, 245 };            // Dark shadow/outline for busy backgrounds

void veChu(Font font, const char* text, float x, float y, float co, Color mau);
void veChuVien(Font font, const char* text, float x, float y, float co, Color mau,
    Color vien = Color{ 8, 9, 11, 235 }, float doDay = 2.0f);
std::string catChuVuaKhung(Font font, const char* text, float co, float rong);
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
float veDoanChuCanGiua(Font font, const std::string& text, Rectangle khung, float co,
    float gianDong, Color mau);
void veKhungLichSu(const Texture2D& anh, Rectangle khung, float caoDau);
bool veKhung9(const Texture2D& texture, Rectangle dich, Color mau = WHITE,
    float tyLeVien = 0.12f);
void veBangKeo(const Texture2D& texture, Rectangle dich, Color mau = WHITE,
    float xoay = 0.0f);
void veAnhVuaKhung(const Texture2D& texture, Rectangle dich, Color mau = WHITE);
}
