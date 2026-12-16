#pragma once
#include <string>
#include <cstddef>

// Native Windows EDIT handles IME composition, selection and Unicode clipboard input.
enum class KetThucNhapUnicode { Khong, XacNhan, Huy };
void moNhapTenUnicode(void* cuaSo, std::string& ten, int x, int y, int rong, int cao,
    std::size_t toiDaKyTu = 36);
KetThucNhapUnicode layKetThucNhapUnicode();
bool capNhatNhapTenUnicode(int x, int y, int rong, int cao);
void dongNhapTenUnicode();
