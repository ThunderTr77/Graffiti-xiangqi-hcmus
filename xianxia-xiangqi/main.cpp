#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#define CloseWindow Win32CloseWindow
#define ShowCursor Win32ShowCursor
#define Rectangle Win32Rectangle
#include <windows.h>
#undef CloseWindow
#undef ShowCursor
#undef Rectangle
#undef DrawText
#undef DrawTextEx
#undef LoadImage
#include "UngDung.h"
#include <exception>

int main(int argc, char** argv)
{
    try
    {
        return UngDung{ phanTichTuyChon(argc, argv) }.chay();
    }
    catch (const std::exception&)
    {
        MessageBoxW(nullptr,
            L"Không thể khởi động game. Hãy build lại solution và giữ nguyên thư mục asset, vendor bên cạnh EXE.",
            L"Cờ Tướng", MB_OK | MB_ICONERROR);
        return 1;
    }
}
