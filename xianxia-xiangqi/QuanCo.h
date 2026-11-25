#pragma once

#include "GameTypes.h"

class BanCo;

class QuanCo
{
public:
    QuanCo(Phe phe, int hang, int cot);
    virtual ~QuanCo() = default;

    virtual bool kiemTraNuocDi(const BanCo& banCo, int hangDich, int cotDich) const = 0;
    virtual void ve() const = 0;
    virtual LoaiQuan loai() const = 0;

    int hang() const;
    int cot() const;
    Phe phe() const;
    ViTri viTri() const;
    void capNhatViTri(int hang, int cot);

private:
    ViTri viTri_;
    Phe phe_;
};
