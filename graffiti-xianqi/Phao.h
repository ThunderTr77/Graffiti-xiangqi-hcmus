#pragma once
#include "QuanCo.h"

class Phao final : public QuanCo
{
public:
    using QuanCo::QuanCo;
    bool kiemTraNuocDi(const BanCo& banCo, int hangDich, int cotDich) const override;
    void ve() const override;
    LoaiQuan loai() const override { return LoaiQuan::Phao; }
};
