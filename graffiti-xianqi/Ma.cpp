#include "Ma.h"
#include "BanCo.h"
#include <cmath>
#include <iostream>

bool Ma::kiemTraNuocDi(const BanCo& banCo, int hangDich, int cotDich) const
{
    const int dh = hangDich - hang();
    const int dc = cotDich - cot();
    const bool hinhChuL = (std::abs(dh) == 2 && std::abs(dc) == 1) ||
        (std::abs(dh) == 1 && std::abs(dc) == 2);
    if (!hinhChuL) return false;
    const int chanHang = std::abs(dh) == 2 ? hang() + dh / 2 : hang();
    const int chanCot = std::abs(dc) == 2 ? cot() + dc / 2 : cot();
    return banCo.quanTai(chanHang, chanCot) == nullptr;
}

void Ma::ve() const { std::cout << kyHieuQuan(loai()); }
