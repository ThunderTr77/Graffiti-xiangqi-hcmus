#pragma once
#include "QuanCo.h"

class Tot final : public QuanCo
{
public:
    using QuanCo::QuanCo;
    bool kiemTraNuocDi(const BanCo& banCo, int hangDich, int cotDich) const override;
    void ve() const override;
    LoaiQuan loai() const override { return LoaiQuan::Tot; }
};
