#include "QuanCo.h"

QuanCo::QuanCo(Phe phe, int hang, int cot)
    : viTri_{ hang, cot }, phe_(phe)
{
}

int QuanCo::hang() const
{
    return viTri_.hang;
}

int QuanCo::cot() const
{
    return viTri_.cot;
}

Phe QuanCo::phe() const
{
    return phe_;
}

ViTri QuanCo::viTri() const
{
    return viTri_;
}

void QuanCo::capNhatViTri(int hang, int cot)
{
    viTri_ = { hang, cot };
}
