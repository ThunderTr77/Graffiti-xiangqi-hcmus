#include "Xe.h"
#include "BanCo.h"
#include <iostream>

bool Xe::kiemTraNuocDi(const BanCo& banCo, int hangDich, int cotDich) const
{
    const bool thangHang = hang() == hangDich;
    const bool thangCot = cot() == cotDich;
    return thangHang != thangCot && banCo.demQuanGiua(hang(), cot(), hangDich, cotDich) == 0;
}

void Xe::ve() const { std::cout << kyHieuQuan(loai()); }
