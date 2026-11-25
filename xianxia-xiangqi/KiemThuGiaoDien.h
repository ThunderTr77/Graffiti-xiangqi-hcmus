#pragma once

// KiemThuGiaoDien – deterministic C++17 UI geometry tests (no window, no GPU).
//
// Call chayKiemThuGiaoDien() from main() (guarded by #ifdef KIEM_THU or similar).
// Returns 0 when every test passes, 1 on the first batch of failures so the
// exit-code can be used in CI.  All test assertions print:
//   [PASS] <name>
//   [FAIL] <name>
//
// The function is self-contained: it recreates the board-registration math
// from BanCoRenderer inline so there is no raylib window or GPU context
// required.  When a forthcoming match-layout class exposes equivalent
// accessors (tamO, vungBanCo, oDuoiChuot) you can redirect these helpers to
// call that class instead of replicating the formulas here.

int chayKiemThuGiaoDien();
