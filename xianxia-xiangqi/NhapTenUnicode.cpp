#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <imm.h>
#include "NhapTenUnicode.h"
#include <algorithm>
#include <vector>
#pragma comment(lib, "normaliz.lib")
#pragma comment(lib, "imm32.lib")

namespace
{
HWND oNhap = nullptr;
WNDPROC xuLyCu = nullptr;
HFONT phongChu = nullptr;
std::string* tenDangSua = nullptr;
bool dangSua = false;
std::size_t gioiHanKyTu = 36;
KetThucNhapUnicode ketThuc = KetThucNhapUnicode::Khong;

std::wstring sangUnicode(const std::string& text)
{
    const int n = MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), nullptr, 0);
    std::wstring out(n, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), out.data(), n);
    return out;
}

void dongBo()
{
    if (!oNhap || !tenDangSua) return;
    std::wstring text(GetWindowTextLengthW(oNhap) + 1, L'\0');
    text.resize(GetWindowTextW(oNhap, text.data(), static_cast<int>(text.size())));
    const int n = NormalizeString(NormalizationC, text.data(), static_cast<int>(text.size()), nullptr, 0);
    if (n > 0)
    {
        std::wstring chuan(n, L'\0');
        const int daGhi = NormalizeString(NormalizationC, text.data(), static_cast<int>(text.size()), chuan.data(), n);
        if (daGhi > 0) { chuan.resize(daGhi); text = std::move(chuan); }
    }
    // Limit visible characters, keeping UTF-16 surrogate pairs together.
    std::size_t cuoi = 0;
    std::size_t soKyTu = 0;
    while (cuoi < text.size() && soKyTu < gioiHanKyTu)
    {
        const wchar_t c = text[cuoi++];
        if (c >= 0xd800 && c <= 0xdbff && cuoi < text.size() &&
            text[cuoi] >= 0xdc00 && text[cuoi] <= 0xdfff) ++cuoi;
        ++soKyTu;
    }
    text.resize(cuoi);
    const int bytes = WideCharToMultiByte(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), nullptr, 0, nullptr, nullptr);
    tenDangSua->resize(bytes);
    if (bytes) WideCharToMultiByte(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), tenDangSua->data(), bytes, nullptr, nullptr);
}

LRESULT CALLBACK xuLyNhap(HWND hwnd, UINT msg, WPARAM key, LPARAM data)
{
    if (msg == WM_KEYDOWN && (key == VK_RETURN || key == VK_ESCAPE))
    {
        const HIMC ime = ImmGetContext(hwnd);
        const bool dangGhepChu = ime && ImmGetCompositionStringW(ime, GCS_COMPSTR, nullptr, 0) > 0;
        if (ime) ImmReleaseContext(hwnd, ime);
        if (dangGhepChu) return CallWindowProcW(xuLyCu, hwnd, msg, key, data);
        dongBo();
        ketThuc = key == VK_RETURN ? KetThucNhapUnicode::XacNhan : KetThucNhapUnicode::Huy;
        dangSua = false;
        ShowWindow(hwnd, SW_HIDE);
        SetFocus(GetParent(hwnd));
        return 0;
    }
    if (msg == WM_KEYDOWN && key == 'A' && (GetKeyState(VK_CONTROL) & 0x8000))
    {
        SendMessageW(hwnd, EM_SETSEL, 0, -1);
        return 0;
    }
    if (msg == WM_CHAR && (key == VK_RETURN || key == VK_ESCAPE || key == 1)) return 0;
    if (msg == WM_KILLFOCUS) { dongBo(); dangSua = false; ShowWindow(hwnd, SW_HIDE); }
    return CallWindowProcW(xuLyCu, hwnd, msg, key, data);
}
}

void dongNhapTenUnicode()
{
    dongBo();
    if (oNhap) DestroyWindow(oNhap);
    if (phongChu) DeleteObject(phongChu);
    oNhap = nullptr;
    phongChu = nullptr;
    tenDangSua = nullptr;
    dangSua = false;
}

void moNhapTenUnicode(void* cuaSo, std::string& ten, int x, int y, int rong, int cao,
    std::size_t toiDaKyTu)
{
    dongNhapTenUnicode();
    ketThuc = KetThucNhapUnicode::Khong;
    gioiHanKyTu = toiDaKyTu;
    const HWND cha = static_cast<HWND>(cuaSo);
    SetWindowLongPtrW(cha, GWL_STYLE, GetWindowLongPtrW(cha, GWL_STYLE) | WS_CLIPCHILDREN);
    const auto text = sangUnicode(ten);
    oNhap = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", text.c_str(),
        WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL,
        x, y, rong, cao, cha, nullptr, GetModuleHandleW(nullptr), nullptr);
    if (!oNhap) return;
    tenDangSua = &ten;
    phongChu = CreateFontW(-std::min(24, cao - 4), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
        DEFAULT_PITCH, L"Segoe UI");
    SendMessageW(oNhap, WM_SETFONT, reinterpret_cast<WPARAM>(phongChu), TRUE);
    SendMessageW(oNhap, EM_SETLIMITTEXT, toiDaKyTu * 3, 0); // Allow combining marks during IME composition.
    xuLyCu = reinterpret_cast<WNDPROC>(SetWindowLongPtrW(oNhap, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(xuLyNhap)));
    dangSua = true;
    SetFocus(oNhap);
    SendMessageW(oNhap, EM_SETSEL, 0, -1);
}

bool capNhatNhapTenUnicode(int x, int y, int rong, int cao)
{
    if (!dangSua) { dongNhapTenUnicode(); return false; }
    dongBo();
    MoveWindow(oNhap, x, y, rong, cao, FALSE);
    RedrawWindow(oNhap, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW);
    return true;
}

KetThucNhapUnicode layKetThucNhapUnicode()
{
    const auto ketQua = ketThuc;
    ketThuc = KetThucNhapUnicode::Khong;
    return ketQua;
}
