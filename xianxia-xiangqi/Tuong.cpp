#include "Tuong.h"
#include "BanCo.h"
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

bool Tuong::kiemTraNuocDi(const BanCo& banCo, int hangDich, int cotDich) const
{
    const QuanCo* dich = banCo.quanTai(hangDich, cotDich);
    if (dich && dich->loai() == LoaiQuan::Tuong && dich->phe() != phe() && cot() == cotDich &&
        banCo.demQuanGiua(hang(), cot(), hangDich, cotDich) == 0) return true;
    return trongCung(phe(), hangDich, cotDich) &&
        std::abs(hangDich - hang()) + std::abs(cotDich - cot()) == 1;
}

void Tuong::ve() const { std::cout << kyHieuQuan(loai()); }
