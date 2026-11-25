#include "Voi.h"
#include "BanCo.h"
#include <cmath>
#include <iostream>

bool Voi::kiemTraNuocDi(const BanCo& banCo, int hangDich, int cotDich) const
{
    const int dh = hangDich - hang();
    const int dc = cotDich - cot();
    if (std::abs(dh) != 2 || std::abs(dc) != 2) return false;
    if (phe() == Phe::Do && hangDich < 5) return false;
    if (phe() == Phe::Xanh && hangDich > 4) return false;
    return banCo.quanTai(hang() + dh / 2, cot() + dc / 2) == nullptr;
}

void Voi::ve() const { std::cout << kyHieuQuan(loai()); }
