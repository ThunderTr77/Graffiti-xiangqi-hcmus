#include "CacQuanCo.h"

#include "BanCo.h"

#include <cmath>
#include <iostream>

namespace
{
bool trongCung(Phe phe, int hang, int cot)
{
    if (cot < 3 || cot > 5)
    {
        return false;
    }
    return phe == Phe::Do ? (hang >= 7 && hang <= 9) : (hang >= 0 && hang <= 2);
}

void veKyHieu(LoaiQuan loai)
{
    std::cout << kyHieuQuan(loai);
}
}

bool Xe::kiemTraNuocDi(const BanCo& banCo, int hangDich, int cotDich) const
{
    const bool thangHang = hang() == hangDich;
    const bool thangCot = cot() == cotDich;
    return thangHang != thangCot && banCo.demQuanGiua(hang(), cot(), hangDich, cotDich) == 0;
}

void Xe::ve() const { veKyHieu(loai()); }

bool Voi::kiemTraNuocDi(const BanCo& banCo, int hangDich, int cotDich) const
{
    const int dh = hangDich - hang();
    const int dc = cotDich - cot();
    if (std::abs(dh) != 2 || std::abs(dc) != 2)
    {
        return false;
    }
    if (phe() == Phe::Do && hangDich < 5)
    {
        return false;
    }
    if (phe() == Phe::Xanh && hangDich > 4)
    {
        return false;
    }
    return banCo.quanTai(hang() + dh / 2, cot() + dc / 2) == nullptr;
}

void Voi::ve() const { veKyHieu(loai()); }

bool Ma::kiemTraNuocDi(const BanCo& banCo, int hangDich, int cotDich) const
{
    const int dh = hangDich - hang();
    const int dc = cotDich - cot();
    const bool hinhChuL = (std::abs(dh) == 2 && std::abs(dc) == 1) ||
        (std::abs(dh) == 1 && std::abs(dc) == 2);
    if (!hinhChuL)
    {
        return false;
    }

    const int chanHang = std::abs(dh) == 2 ? hang() + dh / 2 : hang();
    const int chanCot = std::abs(dc) == 2 ? cot() + dc / 2 : cot();
    return banCo.quanTai(chanHang, chanCot) == nullptr;
}

void Ma::ve() const { veKyHieu(loai()); }

bool Phao::kiemTraNuocDi(const BanCo& banCo, int hangDich, int cotDich) const
{
    const bool thangHang = hang() == hangDich;
    const bool thangCot = cot() == cotDich;
    if (thangHang == thangCot)
    {
        return false;
    }

    const int soNgoi = banCo.demQuanGiua(hang(), cot(), hangDich, cotDich);
    return banCo.quanTai(hangDich, cotDich) == nullptr ? soNgoi == 0 : soNgoi == 1;
}

void Phao::ve() const { veKyHieu(loai()); }

bool Tuong::kiemTraNuocDi(const BanCo& banCo, int hangDich, int cotDich) const
{
    const QuanCo* dich = banCo.quanTai(hangDich, cotDich);
    if (dich != nullptr && dich->loai() == LoaiQuan::Tuong && dich->phe() != phe() &&
        cot() == cotDich && banCo.demQuanGiua(hang(), cot(), hangDich, cotDich) == 0)
    {
        return true;
    }

    return trongCung(phe(), hangDich, cotDich) &&
        std::abs(hangDich - hang()) + std::abs(cotDich - cot()) == 1;
}

void Tuong::ve() const { veKyHieu(loai()); }

bool Si::kiemTraNuocDi(const BanCo&, int hangDich, int cotDich) const
{
    return trongCung(phe(), hangDich, cotDich) &&
        std::abs(hangDich - hang()) == 1 && std::abs(cotDich - cot()) == 1;
}

void Si::ve() const { veKyHieu(loai()); }

bool Tot::kiemTraNuocDi(const BanCo&, int hangDich, int cotDich) const
{
    const int huongTien = phe() == Phe::Do ? -1 : 1;
    const int dh = hangDich - hang();
    const int dc = cotDich - cot();
    if (dh == huongTien && dc == 0)
    {
        return true;
    }

    const bool daQuaSong = phe() == Phe::Do ? hang() <= 4 : hang() >= 5;
    return daQuaSong && dh == 0 && std::abs(dc) == 1;
}

void Tot::ve() const { veKyHieu(loai()); }
