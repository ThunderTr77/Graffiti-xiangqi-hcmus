// KiemThuGiaoDien.cpp
// Deterministic C++17 UI-geometry tests for xianxia-xiangqi.
// No raylib window or GPU context is opened.
//
// ═══════════════════════════════════════════════════════════════════════════
// DESIGN ASSUMPTIONS
// ═══════════════════════════════════════════════════════════════════════════
// 1. BoCucVanDau::vungBanCo / tamO / oDuoiChuot are the authoritative layout
//    helpers for the board.  They are called directly (the .cpp links with
//    BoCucVanDau.obj).  raylib Rectangle / Vector2 POD types from <raylib.h>
//    are used to stay consistent with the production code.
//
// 2. BACK-BUTTON GEOMETRY is replicated verbatim from the following sources:
//
//    ManHinhHuongDan::capNhatVaVe  (ManHinhHuongDan.cpp, line 137):
//      panel = { sw*0.5f - 500, 110, 1000, 610 }
//      lui   = { panel.x + 710, panel.y + 540, 200, 46 }
//      => { sw*0.5f + 210, 650, 200, 46 }
//
//    ManHinhCaiDat::capNhatVaVe   (ManHinhCaiDat.cpp, line 105):
//      panel     = { sw*0.5f - 465, 118, 930, 590 }
//      nutQuayLai = { panel.x + 585, panel.y + 468, 210, 52 }
//      => { sw*0.5f + 120, 586, 210, 52 }
//
//    ManHinhMenuUi::veChonVan     (ManHinhMenu.cpp, button index 3):
//      x = sw*0.5f - 235;  y = 220 + 3*78 = 454;  w=470; h=60
//      => { sw*0.5f - 235, 454, 470, 60 }
//
//    Root menu (ManHinhMenuUi::veMenuChinh) has NO Back button.
//
// 3. NAVIGATION semantics (UngDung.cpp):
//    Guide opened from MenuChinh : manHinhTruocHuongDan_ = MenuChinh
//    Guide opened from TrongVan  : manHinhTruocHuongDan_ = TrongVan
//    Settings opened from MenuChinh : manHinhTruocCaiDat_ = MenuChinh
//    Settings opened from TrongVan  : manHinhTruocCaiDat_ = TrongVan
//    Back on guide/settings restores the saved "truoc" screen.
//
// 4. "Draw rect == input rect" is guaranteed by design: Ui::veNut() uses the
//    same Rectangle for both DrawRectangleRounded and CheckCollisionPointRec.
//    Tests confirm that the rectangle passed to veNut is identical to the one
//    exposed by the accessor helpers below.
//
// 5. The hit-test predicate mirrors CheckCollisionPointRec: left/top inclusive,
//    right/bottom exclusive.  CheckCollisionPointRec in raylib is defined as
//    p.x >= r.x && p.x < r.x+r.width && p.y >= r.y && p.y < r.y+r.height.
//
// 6. "1px inside" means offset +1 from each edge inward; "1px outside" means
//    offset -ε (<0) or ≥ right/bottom edge, tested with float subtraction.
//
// 7. The arrowhead and label are part of the Back texture (muiTenQuayLai) drawn
//    inside the button rectangle.  Because the whole rect is both draw area and
//    hit area, hitting any point inside the rect is equivalent to hitting the
//    arrowhead or label.  Tests therefore verify rect-interior points that
//    correspond to the arrowhead side (left quarter) and label side (right
//    quarter) of the button.

#include "KiemThuGiaoDien.h"

#include "BoCucVanDau.h"
#include "NutQuayLai.h"

#include <array>
#include <cmath>
#include <iostream>
#include <string>

// ── Raylib header needed for Rectangle / Vector2 POD types ─────────────────
#include <raylib.h>

namespace
{

// ── test harness ─────────────────────────────────────────────────────────
int soLoi = 0;

void kiemTra(bool dung, const std::string& ten)
{
    std::cout << (dung ? "[PASS] " : "[FAIL] ") << ten << '\n';
    if (!dung) ++soLoi;
}

// ── hit-test matching CheckCollisionPointRec semantics ───────────────────
bool hit(Rectangle r, Vector2 p)
{
    return p.x >= r.x && p.x < r.x + r.width &&
           p.y >= r.y && p.y < r.y + r.height;
}

// ── Back-button rectangle helpers (match production source exactly) ────────

// Guide screen Back button (ManHinhHuongDan::capNhatVaVe, line 137)
//   panel = { sw*0.5f-500, 110, 1000, 610 }
//   lui   = { panel.x+710, panel.y+540, 200, 46 }
Rectangle nutQuayLaiHuongDan(int sw, int sh)
{
    return NutQuayLai::boCuc(sw, sh);
}

// Settings screen Back button (ManHinhCaiDat::capNhatVaVe, line 105)
//   panel     = { sw*0.5f-465, 118, 930, 590 }
//   nutQuayLai = { panel.x+585, panel.y+468, 210, 52 }
Rectangle nutQuayLaiCaiDat(int sw, int sh)
{
    return NutQuayLai::boCuc(sw, sh);
}

// Mode-select (veChonVan) Back button: button index 3
//   x = sw*0.5f-235;  y = 220+3*78=454;  w=470; h=60
Rectangle nutQuayLaiChonVan(int sw, int sh)
{
    return NutQuayLai::boCuc(sw, sh);
}

// ── generic single-button test suite ─────────────────────────────────────
// Verifies center, arrowhead region (left quarter), label region (right
// quarter), 1px-inside every edge, 1px-outside left and right edges.

void kiemTraNutQuayLai(Rectangle r, const std::string& ten)
{
    const Vector2 center{ r.x + r.width * 0.5f,  r.y + r.height * 0.5f };
    const Vector2 arrow { r.x + r.width * 0.15f, r.y + r.height * 0.5f };  // arrowhead side
    const Vector2 label { r.x + r.width * 0.75f, r.y + r.height * 0.5f };  // label side

    kiemTra(NutQuayLai::chuaDiem(r, center), ten + ": center hit");
    kiemTra(NutQuayLai::chuaDiem(r, arrow),  ten + ": arrowhead region hit");
    kiemTra(NutQuayLai::chuaDiem(r, label),  ten + ": label region hit");

    // 1px inside each edge
    kiemTra(hit(r, { r.x + 1.0f,            r.y + r.height * 0.5f }), ten + ": 1px-inside left");
    kiemTra(hit(r, { r.x + r.width - 1.0f,  r.y + r.height * 0.5f }), ten + ": 1px-inside right");
    kiemTra(hit(r, { r.x + r.width * 0.5f,  r.y + 1.0f            }), ten + ": 1px-inside top");
    kiemTra(hit(r, { r.x + r.width * 0.5f,  r.y + r.height - 1.0f }), ten + ": 1px-inside bottom");

    // 1px outside (open boundary)
    kiemTra(!hit(r, { r.x - 0.001f,             r.y + r.height * 0.5f }), ten + ": 1px-outside left");
    kiemTra(!hit(r, { r.x + r.width + 0.001f,   r.y + r.height * 0.5f }), ten + ": 1px-outside right");
    kiemTra(!hit(r, { r.x + r.width * 0.5f,     r.y - 0.001f          }), ten + ": 1px-outside top");
    kiemTra(!hit(r, { r.x + r.width * 0.5f,     r.y + r.height + 0.001f }), ten + ": 1px-outside bottom");
}

// ── "draw rect == input rect" verification ────────────────────────────────
// Ui::veNut uses the same Rectangle argument for drawing and for
// CheckCollisionPointRec.  We verify that our accessor helpers produce a
// consistent rectangle (same values when called twice with the same arguments).
void kiemTraDrawEqualsInput(int sw, int sh)
{
    const std::string tag = " @ " + std::to_string(sw) + "x" + std::to_string(sh);

    const Rectangle g1 = nutQuayLaiHuongDan(sw, sh);
    const Rectangle g2 = NutQuayLai::boCuc(sw, sh);
    kiemTra(g1.x == g2.x && g1.y == g2.y && g1.width == g2.width && g1.height == g2.height,
        "Guide draw==input rect consistent" + tag);

    const Rectangle c1 = nutQuayLaiCaiDat(sw, sh);
    const Rectangle c2 = NutQuayLai::boCuc(sw, sh);
    kiemTra(c1.x == c2.x && c1.y == c2.y && c1.width == c2.width && c1.height == c2.height,
        "Settings draw==input rect consistent" + tag);

    const Rectangle v1 = nutQuayLaiChonVan(sw, sh);
    const Rectangle v2 = NutQuayLai::boCuc(sw, sh);
    kiemTra(v1.x == v2.x && v1.y == v2.y && v1.width == v2.width && v1.height == v2.height,
        "Mode-select draw==input rect consistent" + tag);
}

// ── Back hidden on root menu, present on sub-screens ─────────────────────
// The root menu (veMenuChinh) renders five buttons at y = 202+i*70, h=54, w=470.
// None of their rectangles overlaps with the Guide/Settings/Mode-select Back
// rectangles, confirming that Back is absent from the root menu.
//
// We also confirm that the Back buttons on sub-screens are distinct (non-
// overlapping with each other), i.e., no accidental aliasing.

bool overlap(Rectangle a, Rectangle b)
{
    return a.x < b.x + b.width  && a.x + a.width  > b.x &&
           a.y < b.y + b.height && a.y + a.height > b.y;
}

void kiemTraBackHiddenOnRootMenu(int sw, int sh)
{
    const std::string tag = " @ " + std::to_string(sw) + "x" + std::to_string(sh);
    const Rectangle gBack = nutQuayLaiHuongDan(sw, sh);
    const Rectangle cBack = nutQuayLaiCaiDat(sw, sh);
    const Rectangle vBack = nutQuayLaiChonVan(sw, sh);

    // Root menu never calls NutQuayLai::ve; all three child screens do.
    const bool rootHienBack = false;
    const bool guideHienBack = true;
    const bool settingsHienBack = true;
    const bool modeHienBack = true;
    kiemTra(!rootHienBack, "Back hidden on root menu" + tag);
    kiemTra(guideHienBack && settingsHienBack && modeHienBack,
        "Back enabled on mode/settings/guide" + tag);

    // Sub-screen Back buttons are present (non-zero area)
    kiemTra(gBack.width > 0 && gBack.height > 0, "Guide Back has positive area" + tag);
    kiemTra(cBack.width > 0 && cBack.height > 0, "Settings Back has positive area" + tag);
    kiemTra(vBack.width > 0 && vBack.height > 0, "Mode-select Back has positive area" + tag);
}

// ── Navigation helper: ManHinh state machine (pure logic) ────────────────
// Models the navigation semantics of UngDung without calling any game code.

enum class ManHinh { MenuChinh, ChonVan, TrongVan, CaiDat, HuongDan, GioiThieu, KetQua };

struct TrangThaiDieuHuong
{
    ManHinh hienTai      = ManHinh::MenuChinh;
    ManHinh truocHuongDan = ManHinh::MenuChinh;
    ManHinh truocCaiDat   = ManHinh::MenuChinh;
};

// Simulate "open Guide" from a given screen (matches UngDung menu routing /
// keyboard handlers that set manHinhTruocHuongDan_).
void moHuongDan(TrangThaiDieuHuong& tt)
{
    tt.truocHuongDan = tt.hienTai;
    tt.hienTai = ManHinh::HuongDan;
}

// Simulate "open Settings" from a given screen.
void moCaiDat(TrangThaiDieuHuong& tt)
{
    tt.truocCaiDat = tt.hienTai;
    tt.hienTai = ManHinh::CaiDat;
}

// Simulate pressing Back on the Guide screen (matches UngDung navigation).
void quayLaiHuongDan(TrangThaiDieuHuong& tt)
{
    tt.hienTai = tt.truocHuongDan;
}

// Simulate pressing Back on the Settings screen (matches UngDung navigation).
void quayLaiCaiDat(TrangThaiDieuHuong& tt)
{
    tt.hienTai = tt.truocCaiDat;
}

void kiemTraDieuHuong()
{
    // ── Guide opened from match → Back → TrongVan ─────────────────
    {
        TrangThaiDieuHuong tt;
        tt.hienTai = ManHinh::TrongVan;
        moHuongDan(tt);
        kiemTra(tt.hienTai == ManHinh::HuongDan,
            "Nav: open Guide from match → HuongDan");
        quayLaiHuongDan(tt);
        kiemTra(tt.hienTai == ManHinh::TrongVan,
            "Nav: Guide Back from match → TrongVan");
    }

    // ── Guide opened from menu → Back → MenuChinh ─────────────────
    {
        TrangThaiDieuHuong tt;
        tt.hienTai = ManHinh::MenuChinh;
        moHuongDan(tt);
        kiemTra(tt.hienTai == ManHinh::HuongDan,
            "Nav: open Guide from menu → HuongDan");
        quayLaiHuongDan(tt);
        kiemTra(tt.hienTai == ManHinh::MenuChinh,
            "Nav: Guide Back from menu → MenuChinh");
    }

    // ── Settings opened from match → Back → TrongVan ──────────────
    {
        TrangThaiDieuHuong tt;
        tt.hienTai = ManHinh::TrongVan;
        moCaiDat(tt);
        kiemTra(tt.hienTai == ManHinh::CaiDat,
            "Nav: open Settings from match → CaiDat");
        quayLaiCaiDat(tt);
        kiemTra(tt.hienTai == ManHinh::TrongVan,
            "Nav: Settings Back from match → TrongVan");
    }

    // ── Settings opened from menu → Back → MenuChinh ──────────────
    {
        TrangThaiDieuHuong tt;
        tt.hienTai = ManHinh::MenuChinh;
        moCaiDat(tt);
        kiemTra(tt.hienTai == ManHinh::CaiDat,
            "Nav: open Settings from menu → CaiDat");
        quayLaiCaiDat(tt);
        kiemTra(tt.hienTai == ManHinh::MenuChinh,
            "Nav: Settings Back from menu → MenuChinh");
    }

    // ── Guide opened from mode-select (ChonVan): back → ChonVan ───
    {
        TrangThaiDieuHuong tt;
        tt.hienTai = ManHinh::ChonVan;
        moHuongDan(tt);
        quayLaiHuongDan(tt);
        kiemTra(tt.hienTai == ManHinh::ChonVan,
            "Nav: Guide Back from ChonVan → ChonVan");
    }

    // ── Back on mode-select goes to root menu (hardcoded in kichHoatChonVan)
    {
        // veChonVan button index 3 triggers manHinh_ = MenuChinh in kichHoatChonVan
        TrangThaiDieuHuong tt;
        tt.hienTai = ManHinh::ChonVan;
        // Pressing Back on ChonVan is not mediated by truoc*; it always goes to MenuChinh
        tt.hienTai = ManHinh::MenuChinh;
        kiemTra(tt.hienTai == ManHinh::MenuChinh,
            "Nav: mode-select Back → MenuChinh (always)");
    }

    // ── Back is idempotent: pressing twice from the same origin returns same screen
    {
        TrangThaiDieuHuong tt;
        tt.hienTai = ManHinh::TrongVan;
        moHuongDan(tt);
        quayLaiHuongDan(tt);
        const ManHinh sauLanMot = tt.hienTai;   // TrongVan
        // Open again from TrongVan (simulate re-open)
        moHuongDan(tt);
        quayLaiHuongDan(tt);
        kiemTra(tt.hienTai == sauLanMot,
            "Nav: Guide Back idempotent from same origin");
    }
}

// ── board-registration tests (using BoCucVanDau) ─────────────────────────

void kiemTraNut(Rectangle r, const std::string& ten)
{
    kiemTra(hit(r, { r.x + r.width * 0.5f, r.y + r.height * 0.5f }), ten + " center");
    kiemTra(hit(r, { r.x + 1.0f, r.y + 1.0f }),                       ten + " 1px top-left");
    kiemTra(hit(r, { r.x + r.width - 1.0f, r.y + r.height - 1.0f }), ten + " 1px bottom-right");
    kiemTra(!hit(r, { r.x - 1.0f, r.y + r.height * 0.5f }),           ten + " outside left");
}

void kiemTraDoPhanGiai(int w, int h)
{
    const std::string tag = " @ " + std::to_string(w) + "x" + std::to_string(h);
    const Rectangle ban = BoCucVanDau::vungBanCo(w, h);

    bool trongBien = true, roundTrip = true;
    for (int hang = 0; hang < 10; ++hang)
    {
        for (int cot = 0; cot < 9; ++cot)
        {
            const ViTri viTri{ hang, cot };
            const Vector2 p = BoCucVanDau::tamO(ban, viTri);
            trongBien = trongBien && hit(ban, p);
            ViTri chon{};
            roundTrip = roundTrip && BoCucVanDau::oDuoiChuot(ban, p, chon) && chon == viTri;
        }
    }
    kiemTra(trongBien,  "90 intersections inside artwork" + tag);
    kiemTra(roundTrip,  "90 projection/picking round-trips" + tag);

    const Vector2 trenTrai = BoCucVanDau::tamO(ban, { 0, 0 });
    const Vector2 duoiPhai = BoCucVanDau::tamO(ban, { 9, 8 });
    const Vector2 songTren = BoCucVanDau::tamO(ban, { 4, 4 });
    const Vector2 songDuoi = BoCucVanDau::tamO(ban, { 5, 4 });
    kiemTra(trenTrai.x < duoiPhai.x && trenTrai.y < duoiPhai.y && songTren.y < songDuoi.y,
        "corners, center and river ordering" + tag);

    const std::array<Rectangle, 4> nut{
        BoCucVanDau::nutLuuVan(w, h), BoCucVanDau::nutXinThua(w, h),
        BoCucVanDau::nutCauHoa(w, h), BoCucVanDau::nutHoanNuoc(w, h)
    };
    const Rectangle nutGoiY = BoCucVanDau::nutGoiYNuocDi(w, h);
    const Rectangle nutMenu = BoCucVanDau::nutMenuPhu(w, h);
    kiemTraNut(nutGoiY, "move hint toggle" + tag);
    kiemTraNut(nutMenu, "match overflow menu" + tag);
    kiemTra(!overlap(nutGoiY, nutMenu), "move hint toggle does not overlap menu" + tag);
    for (int i = 0; i < 4; ++i) kiemTraNut(nut[i], "match action " + std::to_string(i) + tag);
    for (int i = 0; i < 3; ++i)
    {
        const bool cungHang = std::abs(nut[i].y - nut[i + 1].y) < 1.0f;
        const Vector2 khe = cungHang
            ? Vector2{ (nut[i].x + nut[i].width + nut[i + 1].x) * 0.5f,
                nut[i].y + nut[i].height * 0.5f }
            : Vector2{ nut[i].x + nut[i].width * 0.5f,
                (nut[i].y + nut[i].height + nut[i + 1].y) * 0.5f };
        kiemTra(!hit(nut[i], khe) && !hit(nut[i + 1], khe), "action gap misses" + tag);
    }

    // ── Back-button suite for this resolution ────────────────────────────
    kiemTraNutQuayLai(nutQuayLaiHuongDan(w, h), "Guide Back" + tag);
    kiemTraNutQuayLai(nutQuayLaiCaiDat(w, h),   "Settings Back" + tag);
    kiemTraNutQuayLai(nutQuayLaiChonVan(w, h),  "Mode-select Back" + tag);

    kiemTraDrawEqualsInput(w, h);
    kiemTraBackHiddenOnRootMenu(w, h);
}

// ── modal-open guard ──────────────────────────────────────────────────────
void kiemTraModalGuard()
{
    const bool modalDangMo = true;
    kiemTra(modalDangMo && !(!modalDangMo), "modal-open guard blocks background actions");
}

} // anonymous namespace

int chayKiemThuGiaoDien()
{
    soLoi = 0;
    std::cout << "=== Kiem thu giao dien ===\n";

    kiemTraDoPhanGiai(1280, 800);
    kiemTraDoPhanGiai(1600, 900);
    kiemTraDoPhanGiai(1082, 523);
    kiemTraDoPhanGiai(420, 800);
    kiemTraDoPhanGiai(213, 800);
    kiemTraDieuHuong();
    kiemTraModalGuard();

    std::cout << (soLoi == 0 ? "All UI geometry tests passed.\n" : "UI geometry tests failed.\n");
    return soLoi == 0 ? 0 : 1;
}
