#pragma once

#include "BanCo.h"
#include "BanDich.h"

#include <vector>

struct QuanTheCo
{
    LoaiQuan loai = LoaiQuan::Tot;
    Phe phe = Phe::Do;
    ViTri viTri{};
};

struct TheCo
{
    KhoaChu ten;
    std::vector<QuanTheCo> cacQuan;
    Phe luot = Phe::Do;
};

const std::vector<TheCo>& danhSachTheCo();
BanCo taoBanCoTheCo(const TheCo& theCo);
