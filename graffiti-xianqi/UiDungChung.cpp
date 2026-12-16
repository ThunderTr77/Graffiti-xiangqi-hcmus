#include "UiDungChung.h"
#include <algorithm>
#include <array>
#include <string>
#include <vector>

namespace Ui
{
void veChu(Font font, const char* text, float x, float y, float co, Color mau)
{
    DrawTextEx(font, text, { x, y }, co, co * 0.035f, mau);
}

void veChuVien(Font font, const char* text, float x, float y, float co, Color mau,
    Color vien, float doDay)
{
    const std::array<Vector2, 8> huong{ Vector2{ -1, -1 }, Vector2{ 0, -1 }, Vector2{ 1, -1 },
        Vector2{ -1, 0 }, Vector2{ 1, 0 }, Vector2{ -1, 1 }, Vector2{ 0, 1 }, Vector2{ 1, 1 } };
    for (const Vector2& v : huong)
        veChu(font, text, x + v.x * doDay, y + v.y * doDay, co, vien);
    veChu(font, text, x, y, co, mau);
}

float rongChu(Font font, const char* text, float co)
{
    return MeasureTextEx(font, text, co, co * 0.035f).x;
}

std::string catChuVuaKhung(Font font, const char* ten, float co, float rong)
{
    std::string ketQua = ten ? ten : "";
    if (Ui::rongChu(font, ketQua.c_str(), co) <= rong) return ketQua;
    if (Ui::rongChu(font, "...", co) > rong) return "";
    while (!ketQua.empty() && Ui::rongChu(font, (ketQua + "...").c_str(), co) > rong)
    {
        auto i = ketQua.size() - 1;
        while (i > 0 && (static_cast<unsigned char>(ketQua[i]) & 0xc0u) == 0x80u) --i;
        ketQua.resize(i);
    }
    return ketQua + "...";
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
    const float rongNguon = std::min(rongDich / tyLe, static_cast<float>(texture.width));
    const float caoNguon = std::min(caoDich / tyLe, static_cast<float>(texture.height));
    const float x = std::clamp(texture.width * tamX - rongNguon * 0.5f,
        0.0f, std::max(0.0f, texture.width - rongNguon));
    const float y = std::clamp(texture.height * tamY - caoNguon * 0.5f,
        0.0f, std::max(0.0f, texture.height - caoNguon));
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

float veDoanChuCanGiua(Font font, const std::string& text, Rectangle khung, float co,
    float gianDong, Color mau)
{
    std::vector<std::string> dsDong;
    std::string dong;
    std::string tu;
    const float buoc = co * gianDong;
    for (std::size_t i = 0; i <= text.size(); ++i)
    {
        const char c = i < text.size() ? text[i] : '\n';
        if (c == ' ' || c == '\n')
        {
            if (!tu.empty())
            {
                const std::string thu = dong.empty() ? tu : dong + " " + tu;
                if (!dong.empty() && rongChu(font, thu.c_str(), co) > khung.width)
                {
                    dsDong.push_back(dong);
                    dong.clear();
                }
                dong = dong.empty() ? tu : dong + " " + tu;
                tu.clear();
            }
            if (c == '\n')
            {
                if (!dong.empty()) dsDong.push_back(dong);
                dong.clear();
            }
        }
        else tu.push_back(c);
    }
    if (!dong.empty()) dsDong.push_back(dong);

    const float tongCao = dsDong.empty() ? 0.0f : ((dsDong.size() - 1) * buoc + co);
    float y = khung.y + std::max(0.0f, (khung.height - tongCao) * 0.5f);
    for (const auto& d : dsDong)
    {
        if (y + co > khung.y + khung.height) break;
        veChu(font, d.c_str(), khung.x, y, co, mau);
        y += buoc;
    }
    return y;
}

void veKhungLichSu(const Texture2D& anh, Rectangle khung, float caoDau)
{
    if (!anh.id)
    {
        DrawRectangleRec(khung, Color{ 230, 235, 232, 255 });
        DrawRectangleLinesEx(khung, 2, MucDen);
        return;
    }
    const float w = static_cast<float>(anh.width), h = static_cast<float>(anh.height);
    const Rectangle than{ khung.x + 2, khung.y + caoDau - 3, khung.width - 4, khung.height - caoDau + 1 };
    // Sample the unlettered painted surface to keep the list clear of the emblem.
    DrawRectangleRec(than, MucDen);
    DrawTexturePro(anh, { w * 0.39f, h * 0.14f, w * 0.55f, h * 0.69f },
        { than.x + 2, than.y, than.width - 4, than.height - 2 }, {}, 0, WHITE);
    const float xs[]{ 0, w * 0.38f, w * 0.91f, w };
    const float scale = std::min(caoDau / h, khung.width / (w * 0.55f));
    const float xd[]{ 0, xs[1] * scale, khung.width - (w - xs[2]) * scale, khung.width };
    for (int i = 0; i < 3; ++i)
        DrawTexturePro(anh, { xs[i], 0, xs[i+1] - xs[i], h },
            { khung.x + xd[i], khung.y, xd[i+1] - xd[i], caoDau }, {}, 0, WHITE);
}
bool veKhung9(const Texture2D& texture, Rectangle dich, Color mau, float tyLeVien)
{
    if (texture.id == 0 || texture.width <= 0 || texture.height <= 0) return false;
    const bool tamBeTong = texture.width == 2190 && texture.height == 1119;
    const float vienNguonTrai = tamBeTong ? 238.0f : std::max(8.0f, texture.width * tyLeVien);
    const float vienNguonTren = tamBeTong ? 233.0f : std::max(8.0f, texture.height * tyLeVien);
    const float vienNguonPhai = tamBeTong ? 258.0f : vienNguonTrai;
    const float vienNguonDuoi = tamBeTong ? 242.0f : vienNguonTren;

    // DrawTextureNPatch keeps border pixels at source size.  These concept layers
    // are large originals, so map their source cells to a target-relative border
    // instead of letting 200+ pixel corners consume a compact dialog/card.
    const float canhNgan = std::min(dich.width, dich.height);
    float vienDichCoSo = tamBeTong
        ? std::clamp(canhNgan * 0.12f, 40.0f, 84.0f)
        : std::clamp(canhNgan * 0.18f, 8.0f, 60.0f);
    float vienDichTrai = vienDichCoSo * vienNguonTrai /
        ((vienNguonTrai + vienNguonPhai) * 0.5f);
    float vienDichPhai = vienDichCoSo * vienNguonPhai /
        ((vienNguonTrai + vienNguonPhai) * 0.5f);
    float vienDichTren = vienDichCoSo * vienNguonTren /
        ((vienNguonTren + vienNguonDuoi) * 0.5f);
    float vienDichDuoi = vienDichCoSo * vienNguonDuoi /
        ((vienNguonTren + vienNguonDuoi) * 0.5f);
    const float heSoNgang = std::min(1.0f, dich.width / std::max(1.0f, vienDichTrai + vienDichPhai));
    const float heSoDoc = std::min(1.0f, dich.height / std::max(1.0f, vienDichTren + vienDichDuoi));
    vienDichTrai *= heSoNgang;
    vienDichPhai *= heSoNgang;
    vienDichTren *= heSoDoc;
    vienDichDuoi *= heSoDoc;

    const std::array<float, 4> xNguon{ 0.0f, vienNguonTrai,
        texture.width - vienNguonPhai, static_cast<float>(texture.width) };
    const std::array<float, 4> yNguon{ 0.0f, vienNguonTren,
        texture.height - vienNguonDuoi, static_cast<float>(texture.height) };
    const std::array<float, 4> xDich{ dich.x, dich.x + vienDichTrai,
        dich.x + dich.width - vienDichPhai, dich.x + dich.width };
    const std::array<float, 4> yDich{ dich.y, dich.y + vienDichTren,
        dich.y + dich.height - vienDichDuoi, dich.y + dich.height };
    for (int hang = 0; hang < 3; ++hang)
    {
        for (int cot = 0; cot < 3; ++cot)
        {
            const Rectangle nguon{ xNguon[cot], yNguon[hang],
                xNguon[cot + 1] - xNguon[cot], yNguon[hang + 1] - yNguon[hang] };
            const Rectangle oDich{ xDich[cot], yDich[hang],
                xDich[cot + 1] - xDich[cot], yDich[hang + 1] - yDich[hang] };
            if (nguon.width > 0.0f && nguon.height > 0.0f && oDich.width > 0.0f && oDich.height > 0.0f)
                DrawTexturePro(texture, nguon, oDich, {}, 0.0f, mau);
        }
    }
    return true;
}

void veBangKeo(const Texture2D& texture, Rectangle dich, Color mau, float xoay)
{
    if (texture.id == 0 || texture.width <= 0 || texture.height <= 0)
    {
        DrawRectanglePro(dich, { dich.width * 0.5f, dich.height * 0.5f }, xoay,
            Color{ 193, 166, 112, 205 });
        return;
    }
    const Rectangle nguon = nguonPhuKin(texture, dich.width, dich.height, 0.5f, 0.31f);
    const Rectangle dichTam{ dich.x + dich.width * 0.5f, dich.y + dich.height * 0.5f,
        dich.width, dich.height };
    DrawTexturePro(texture, nguon, dichTam,
        { dich.width * 0.5f, dich.height * 0.5f }, xoay, mau);
}

void veAnhVuaKhung(const Texture2D& texture, Rectangle dich, Color mau)
{
    if (texture.id == 0 || texture.width <= 0 || texture.height <= 0) return;
    const float tyLe = std::min(dich.width / texture.width, dich.height / texture.height);
    const Rectangle vua{ dich.x + (dich.width - texture.width * tyLe) * 0.5f,
        dich.y + (dich.height - texture.height * tyLe) * 0.5f,
        texture.width * tyLe, texture.height * tyLe };
    DrawTexturePro(texture, { 0, 0, static_cast<float>(texture.width), static_cast<float>(texture.height) },
        vua, {}, 0.0f, mau);
}
}
