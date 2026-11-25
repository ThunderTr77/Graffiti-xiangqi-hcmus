#pragma once
// ThanhTruotAmLuong.h – Reusable C++17/raylib volume slider widget
// Language: Vietnamese naming convention, matches the rest of the project.
// No global state; all state lives in TrangThaiThanhTruot.

#include <raylib.h>

// ---------------------------------------------------------------------------
// State (caller owns; pass by reference on each call)
// ---------------------------------------------------------------------------
struct TrangThaiThanhTruot
{
    // Current normalised volume in [0, 1].
    float giaTri = 1.0f;

    // Internal drag / focus bookkeeping – do not read these directly.
    bool dangKeo    = false;   // mouse button is currently held on the thumb
    bool dangFocus  = false;   // widget has keyboard focus
    bool vuaKeoXong = false;   // true for exactly one frame after drag release
};

// ---------------------------------------------------------------------------
// Result returned by capNhat() (the update/input function)
// ---------------------------------------------------------------------------
struct KetQuaThanhTruot
{
    bool daThayDoi  = false;   // value changed this frame
    bool vuaKeoXong = false;   // drag just finished – play one preview sound
};

// ---------------------------------------------------------------------------
// ThanhTruotAmLuong – stateless functions; all mutable state lives in
// TrangThaiThanhTruot so the widget can be used multiple times per frame.
// ---------------------------------------------------------------------------
namespace ThanhTruotAmLuong
{
    // -----------------------------------------------------------------------
    // capNhat – process mouse and keyboard input, update state.giaTri.
    // Call once per frame before ve().
    //
    // Parameters
    //   duongRay   : Rectangle that defines the slider track position/size.
    //                The thumb and filled portion are derived from it.
    //   trang      : Widget state (mutated in place).
    //   coFocusBan : pass true when this slider owns keyboard focus from the
    //                caller's focus-management logic (e.g. tab order).  When
    //                false, the widget still accepts focus on click but won't
    //                consume arrow/Home/End keys.
    // Returns KetQuaThanhTruot { daThayDoi, vuaKeoXong }.
    // -----------------------------------------------------------------------
    KetQuaThanhTruot capNhat(Rectangle duongRay,
                             TrangThaiThanhTruot& trang,
                             bool coFocusBan = true);

    // -----------------------------------------------------------------------
    // ve – draw the slider (rail, fill, thumb, label "0–100%", speaker icon).
    // Call once per frame after capNhat().
    //
    // Parameters
    //   duongRay : same Rectangle passed to capNhat().
    //   trang    : current widget state (read-only).
    //   font     : font for the percent label; pass GetFontDefault() as
    //              fallback.
    //   mauNhan  : accent/tint colour (default: GOLD, matches the game UI).
    // -----------------------------------------------------------------------
    void ve(Rectangle duongRay,
            const TrangThaiThanhTruot& trang,
            Font font,
            Color mauNhan = Color{ 212, 175, 55, 255 });
}
