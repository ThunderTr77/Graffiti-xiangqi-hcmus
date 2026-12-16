#include "Phao.h"
#include "BanCo.h"
#include <iostream>

bool Phao::kiemTraNuocDi(const BanCo& banCo, int hangDich, int cotDich) const
{
    const bool thangHang = hang() == hangDich;
    const bool thangCot = cot() == cotDich;
    if (thangHang == thangCot) return false;
    const int soNgoi = banCo.demQuanGiua(hang(), cot(), hangDich, cotDich);
    return banCo.quanTai(hangDich, cotDich) == nullptr ? soNgoi == 0 : soNgoi == 1;
}

void Phao::ve() const { std::cout << kyHieuQuan(loai()); }
