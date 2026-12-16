#include "Si.h"
#include <cmath>
#include <iostream>

namespace
{
bool trongCung(Phe phe, int hang, int cot)
{
    if (cot < 3 || cot > 5) return false;
    return phe == Phe::Do ? hang >= 7 && hang <= 9 : hang >= 0 && hang <= 2;
}
}

bool Si::kiemTraNuocDi(const BanCo&, int hangDich, int cotDich) const
{
    return trongCung(phe(), hangDich, cotDich) &&
        std::abs(hangDich - hang()) == 1 && std::abs(cotDich - cot()) == 1;
}

void Si::ve() const { std::cout << kyHieuQuan(loai()); }
