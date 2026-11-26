#pragma once

// KiemThuGiaoDien – deterministic C++17 UI geometry tests (no window, no GPU).
//
// Call chayKiemThuGiaoDien() from main() with the "--ui-test" flag.
// Returns 0 when every test passes, 1 on the first batch of failures so the
// exit-code can be used in CI.  All test assertions print:
//   [PASS] <name>
//   [FAIL] <name>
//
// Board-registration math is now delegated to BoCucVanDau (the match-layout
// class introduced in this revision).  UI-panel geometry for Back controls,
// Settings and Guide screens is replicated inline from the corresponding
// ManHinh* source files so no raylib window or GPU context is required.
//
// Tests added in this revision
// ────────────────────────────
// nutQuayLaiHuongDan   – Guide "Back" button rectangle
// nutQuayLaiCaiDat     – Settings "Back" button rectangle
// nutQuayLaiChonVan    – Mode-select "Back" button (index 3)
// Back hidden on root menu
// Back enabled on guide / settings / mode-select
// Draw rect == input rect for every Back control
// Navigation: Guide from match  → Back → TrongVan
// Navigation: Guide from menu   → Back → MenuChinh
// Navigation: Settings from match → Back → TrongVan
// Navigation: Settings from menu  → Back → MenuChinh

int chayKiemThuGiaoDien();
