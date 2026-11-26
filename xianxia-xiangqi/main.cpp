#include "UngDung.h"
#include "KiemThuLuat.h"
#include "KiemThuGiaoDien.h"

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#define CloseWindow CloseWindowWin32
#define ShowCursor ShowCursorWin32
#include <windows.h>
#undef ShowCursor
#undef CloseWindow

#include <cstdio>

namespace
{
void ganBangDieuKhienKiemThu()
{
    if (!AttachConsole(ATTACH_PARENT_PROCESS)) return;
    FILE* tep = nullptr;
    freopen_s(&tep, "CONOUT$", "w", stdout);
    freopen_s(&tep, "CONOUT$", "w", stderr);
}
}

int main(int argc, char** argv)
{
    const TuyChonUngDung tuyChon = phanTichTuyChon(argc, argv);
    if (tuyChon.cheDo != CheDoChay::Choi) ganBangDieuKhienKiemThu();
    if (tuyChon.cheDo == CheDoChay::KiemThuLuat) return chayKiemThuLuat();
    if (tuyChon.cheDo == CheDoChay::KiemThuGiaoDien) return chayKiemThuGiaoDien();
    return UngDung{ tuyChon }.chay();
}
