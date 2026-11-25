// ThanhTruotAmLuong.cpp – implementation of the volume slider widget.
// C++17 | raylib primitives only | no global state.

#include "ThanhTruotAmLuong.h"

#include <algorithm>  // std::clamp
#include <cstdio>     // std::snprintf
#include <cmath>      // std::round

// ---------------------------------------------------------------------------
// Internal helpers (anonymous namespace – not part of the public API)
// ---------------------------------------------------------------------------
namespace
{
    // Height of the thumb circle relative to track height.
    constexpr float THUMB_RATIO    = 1.80f;
    // Keyboard step size (5 %).
    constexpr float STEP_KEYBOARD  = 0.05f;

    // Returns the thumb centre X given track rect + normalised value.
    float thumbCentreX(Rectangle r, float v)
    {
        return r.x + v * r.width;
    }

    // Returns the thumb centre Y (vertically centred on the track).
    float thumbCentreY(Rectangle r)
    {
        return r.y + r.height * 0.5f;
    }

    float thumbRadius(Rectangle r)
    {
        return r.height * THUMB_RATIO * 0.5f;
    }

    // Map a mouse X position to a normalised value [0,1].
    float xToValue(Rectangle r, float mouseX)
    {
        if (r.width <= 0.0f) return 0.0f;
        return std::clamp((mouseX - r.x) / r.width, 0.0f, 1.0f);
    }

    // Rectangle that encompasses the whole interactive area (track + thumb
    // overhang) for hit-testing.
    Rectangle hitRect(Rectangle r)
    {
        const float rad = thumbRadius(r);
        return Rectangle{
            r.x - rad,
            r.y - rad,
            r.width + 2.0f * rad,
            r.height + 2.0f * rad
        };
    }

    // Draw a minimal speaker icon using raw raylib lines/triangles.
    // cx,cy = centre; size = overall height of the icon.
    void veLoa(float cx, float cy, float size, Color col, float volume)
    {
        // Speaker body (box)
        const float bw = size * 0.28f;
        const float bh = size * 0.42f;
        const float bx = cx - size * 0.42f;
        const float by = cy - bh * 0.5f;
        DrawRectangleRec({ bx, by, bw, bh }, col);

        // Cone (triangle pointing right from the box)
        const float cx2 = bx + bw;
        Vector2 p0 = { cx2,              cy - bh * 0.5f };
        Vector2 p1 = { cx2,              cy + bh * 0.5f };
        Vector2 p2 = { cx2 + size * 0.3f, cy - size * 0.4f };
        Vector2 p3 = { cx2 + size * 0.3f, cy + size * 0.4f };
        DrawTriangle(p0, p2, p1, col);  // upper half
        DrawTriangle(p1, p2, p3, col);  // lower half

        // Sound waves (arcs approximated by DrawRing)
        if (volume > 0.01f)
        {
            const float waveCX = cx2 + size * 0.3f;
            const Color waveCol = { col.r, col.g, col.b, static_cast<unsigned char>(col.a * 0.80f) };
            DrawRing({ waveCX, cy }, size * 0.18f, size * 0.26f, -50.0f, 50.0f, 8, waveCol);
        }
        if (volume > 0.4f)
        {
            const float waveCX = cx2 + size * 0.3f;
            const Color waveCol = { col.r, col.g, col.b, static_cast<unsigned char>(col.a * 0.60f) };
            DrawRing({ waveCX, cy }, size * 0.34f, size * 0.42f, -50.0f, 50.0f, 8, waveCol);
        }
        if (volume < 0.01f)
        {
            // Mute X
            const float x1 = cx2 + size * 0.08f;
            const float y1 = cy - size * 0.3f;
            const float x2 = cx2 + size * 0.44f;
            const float y2 = cy + size * 0.3f;
            DrawLineEx({ x1, y1 }, { x2, y2 }, 2.0f, col);
            DrawLineEx({ x2, y1 }, { x1, y2 }, 2.0f, col);
        }
    }
} // anonymous namespace

// ---------------------------------------------------------------------------
// capNhat – input / logic
// ---------------------------------------------------------------------------
KetQuaThanhTruot ThanhTruotAmLuong::capNhat(Rectangle duongRay,
                                             TrangThaiThanhTruot& trang,
                                             bool coFocusBan)
{
    KetQuaThanhTruot kq;
    trang.vuaKeoXong = false;

    const Vector2 chuot = GetMousePosition();
    const float oldVal  = trang.giaTri;

    // --- Mouse drag / click ---------------------------------------------------
    const Rectangle hit = hitRect(duongRay);

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        if (CheckCollisionPointRec(chuot, hit))
        {
            trang.dangKeo   = true;
            trang.dangFocus = true;
            trang.giaTri    = xToValue(duongRay, chuot.x);
        }
        else
        {
            // Click outside → lose focus
            trang.dangFocus = false;
        }
    }

    if (trang.dangKeo)
    {
        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
        {
            trang.giaTri = xToValue(duongRay, chuot.x);
        }
        else
        {
            // Button released
            trang.dangKeo    = false;
            trang.vuaKeoXong = true;
            kq.vuaKeoXong    = true;
        }
    }

    // --- Keyboard (only when focused) ----------------------------------------
    if (trang.dangFocus && coFocusBan)
    {
        if (IsKeyPressed(KEY_LEFT)  || IsKeyPressedRepeat(KEY_LEFT))
            trang.giaTri -= STEP_KEYBOARD;
        if (IsKeyPressed(KEY_RIGHT) || IsKeyPressedRepeat(KEY_RIGHT))
            trang.giaTri += STEP_KEYBOARD;
        if (IsKeyPressed(KEY_HOME))
            trang.giaTri = 0.0f;
        if (IsKeyPressed(KEY_END))
            trang.giaTri = 1.0f;
    }

    // --- Clamp ---------------------------------------------------------------
    trang.giaTri = std::clamp(trang.giaTri, 0.0f, 1.0f);

    kq.daThayDoi = (trang.giaTri != oldVal);
    return kq;
}

// ---------------------------------------------------------------------------
// ve – rendering
// ---------------------------------------------------------------------------
void ThanhTruotAmLuong::ve(Rectangle duongRay,
                            const TrangThaiThanhTruot& trang,
                            Font font,
                            Color mauNhan)
{
    const float v     = trang.giaTri;
    const float rad   = thumbRadius(duongRay);
    const float cy    = thumbCentreY(duongRay);
    const float txCtr = thumbCentreX(duongRay, v);

    // Hover detection (read-only here – drawn differently when hovering)
    const Vector2 chuot = GetMousePosition();
    const Rectangle hit = hitRect(duongRay);
    const bool hover    = CheckCollisionPointRec(chuot, hit);

    // ---- Rail background ----------------------------------------------------
    const Color mauRail = Color{ 50, 48, 54, 220 };
    DrawRectangleRounded(duongRay, 1.0f, 12, mauRail);

    // ---- Filled portion (left of thumb) -------------------------------------
    if (v > 0.0f)
    {
        Rectangle fill = duongRay;
        fill.width = v * duongRay.width;
        // Clamp fill width so the rounded rect never exceeds the rail
        if (fill.width < duongRay.height) fill.width = duongRay.height;
        const Color mauFill = trang.dangKeo
            ? Color{ mauNhan.r, mauNhan.g, mauNhan.b, 230 }
            : Color{ mauNhan.r, mauNhan.g, mauNhan.b, 190 };
        DrawRectangleRounded(fill, 1.0f, 12, mauFill);
    }

    // ---- Rail border --------------------------------------------------------
    const Color mauVien = hover || trang.dangFocus
        ? Color{ mauNhan.r, mauNhan.g, mauNhan.b, 200 }
        : Color{ mauNhan.r, mauNhan.g, mauNhan.b, 80  };
    DrawRectangleRoundedLinesEx(duongRay, 1.0f, 12, hover ? 2.0f : 1.0f, mauVien);

    // ---- Thumb --------------------------------------------------------------
    // Outer glow when focused or pressed
    if (trang.dangFocus || trang.dangKeo)
    {
        DrawCircle(static_cast<int>(txCtr), static_cast<int>(cy),
                   rad * 1.45f,
                   Color{ mauNhan.r, mauNhan.g, mauNhan.b, 55 });
    }

    // Thumb fill
    const Color mauThumb = trang.dangKeo
        ? Color{ 255, 255, 255, 240 }
        : (hover ? Color{ 230, 225, 210, 230 } : Color{ 200, 195, 180, 210 });
    DrawCircle(static_cast<int>(txCtr), static_cast<int>(cy),
               rad, mauThumb);

    // Thumb border
    const Color mauVienThumb = trang.dangKeo
        ? Color{ mauNhan.r, mauNhan.g, mauNhan.b, 255 }
        : (hover ? Color{ mauNhan.r, mauNhan.g, mauNhan.b, 200 }
                 : Color{ mauNhan.r, mauNhan.g, mauNhan.b, 130 });
    DrawCircleLines(static_cast<int>(txCtr), static_cast<int>(cy),
                    rad, mauVienThumb);

    // ---- Percent label (right of track) -------------------------------------
    char buf[8];
    std::snprintf(buf, sizeof(buf), "%d%%",
                  static_cast<int>(std::round(v * 100.0f)));

    const float labelSize = std::max(duongRay.height * 0.95f, 12.0f);
    const float spacing   = labelSize * 0.035f;
    const Vector2 textSz  = MeasureTextEx(font, buf, labelSize, spacing);
    const float labelX    = duongRay.x + duongRay.width + rad + 6.0f;
    const float labelY    = cy - textSz.y * 0.5f;
    DrawTextEx(font, buf, { labelX, labelY }, labelSize, spacing, RAYWHITE);

    // ---- Speaker icon (left of track) ---------------------------------------
    const float iconSize = duongRay.height * 2.6f;
    const float iconCX   = duongRay.x - iconSize * 0.72f;
    const Color iconCol  = hover || trang.dangFocus
        ? Color{ mauNhan.r, mauNhan.g, mauNhan.b, 230 }
        : Color{ 180, 175, 165, 190 };
    veLoa(iconCX, cy, iconSize, iconCol, v);
}
