#include "Tot.h"
#include <cmath>
#include <iostream>

bool Tot::kiemTraNuocDi(const BanCo&, int hangDich, int cotDich) const
{
    const int huongTien = phe() == Phe::Do ? -1 : 1;
    const int dh = hangDich - hang();
    const int dc = cotDich - cot();
    if (dh == huongTien && dc == 0) return true;
    const bool daQuaSong = phe() == Phe::Do ? hang() <= 4 : hang() >= 5;
    return daQuaSong && dh == 0 && std::abs(dc) == 1;
}

void Tot::ve() const { std::cout << kyHieuQuan(loai()); }
