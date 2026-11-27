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

    // Uneven paint rails match the graffiti controls without changing the hitbox.
    const float dauX = duongRay.x;
    const float cuoiX = duongRay.x + duongRay.width;
    DrawLineEx({ dauX - 2.0f, cy - 2.0f }, { cuoiX + 2.0f, cy + 1.0f },
        duongRay.height + 5.0f, Color{ 8, 9, 11, 238 });
    DrawLineEx({ dauX, cy + 2.0f }, { cuoiX, cy - 1.0f },
        std::max(2.0f, duongRay.height * 0.25f), Color{ 242, 238, 220, 100 });

    // ---- Filled portion (left of thumb) -------------------------------------
    if (v > 0.0f)
    {
        const Color mauFill = trang.dangKeo
            ? Color{ mauNhan.r, mauNhan.g, mauNhan.b, 230 }
            : Color{ mauNhan.r, mauNhan.g, mauNhan.b, 190 };
        DrawLineEx({ dauX, cy - 1.0f }, { txCtr, cy + 1.0f },
            duongRay.height * 0.72f, mauFill);
        DrawLineEx({ dauX + 1.0f, cy + 2.0f }, { txCtr, cy },
            std::max(2.0f, duongRay.height * 0.22f), Color{ 255, 245, 173, 155 });
    }

    const Color mauVien = hover || trang.dangFocus
        ? Color{ mauNhan.r, mauNhan.g, mauNhan.b, 200 }
        : Color{ mauNhan.r, mauNhan.g, mauNhan.b, 80  };
    DrawLineEx({ dauX - 1.0f, cy - duongRay.height * 0.65f },
        { cuoiX + 1.0f, cy - duongRay.height * 0.45f }, hover ? 2.0f : 1.0f, mauVien);

    // ---- Thumb --------------------------------------------------------------
    // Outer glow when focused or pressed
    if (trang.dangFocus || trang.dangKeo)
    {
        DrawPoly({ txCtr, cy }, 4, rad * 1.65f, 45.0f,
            Color{ mauNhan.r, mauNhan.g, mauNhan.b, 55 });
    }

    // Thumb fill
    const Color mauThumb = trang.dangKeo
        ? Color{ 255, 255, 255, 240 }
        : (hover ? Color{ 230, 225, 210, 230 } : Color{ 200, 195, 180, 210 });
    DrawPoly({ txCtr, cy }, 4, rad * 1.08f, 45.0f, mauThumb);

    // Thumb border
    const Color mauVienThumb = trang.dangKeo
        ? Color{ mauNhan.r, mauNhan.g, mauNhan.b, 255 }
        : (hover ? Color{ mauNhan.r, mauNhan.g, mauNhan.b, 200 }
                 : Color{ mauNhan.r, mauNhan.g, mauNhan.b, 130 });
    DrawPolyLinesEx({ txCtr, cy }, 4, rad * 1.08f, 45.0f, 2.0f, mauVienThumb);

    // ---- Percent label (right of track) -------------------------------------
    char buf[8];
    std::snprintf(buf, sizeof(buf), "%d%%",
                  static_cast<int>(std::round(v * 100.0f)));

    const float labelSize = std::clamp(duongRay.height * 1.55f, 18.0f, 22.0f);
    const float spacing   = labelSize * 0.035f;
    const Vector2 textSz  = MeasureTextEx(font, buf, labelSize, spacing);
    const float labelX    = duongRay.x + duongRay.width + 14.0f;
    const float labelY    = cy - textSz.y * 0.5f;

    // High contrast outline
    const Vector2 offset[4] = { { -1.5f, 0.0f }, { 1.5f, 0.0f }, { 0.0f, -1.5f }, { 0.0f, 1.5f } };
    for (int i = 0; i < 4; ++i)
        DrawTextEx(font, buf, { labelX + offset[i].x, labelY + offset[i].y }, labelSize, spacing, Color{ 6, 7, 9, 255 });
    DrawTextEx(font, buf, { labelX, labelY }, labelSize, spacing, Color{ 248, 245, 230, 255 });
}
