#include "MayTinh.h"

#include "QuanCo.h"

#include <cmath>
#include <limits>
#include <string>

namespace
{
int giaTri(LoaiQuan loai)
{
    switch (loai)
    {
    case LoaiQuan::Tuong: return 10000;
    case LoaiQuan::Xe: return 900;
    case LoaiQuan::Phao: return 450;
    case LoaiQuan::Ma: return 400;
    case LoaiQuan::Voi: return 220;
    case LoaiQuan::Si: return 220;
    case LoaiQuan::Tot: return 100;
    }
    return 0;
}
}

std::optional<NuocDiCoBan> MayTinh::chonNuocDi(BanCo banCo, Phe phe)
{
    const auto cacNuoc = banCo.danhSachNuocDi(phe);
    if (cacNuoc.empty())
    {
        return std::nullopt;
    }

    int diemTotNhat = std::numeric_limits<int>::min();
    NuocDiCoBan totNhat = cacNuoc.front();
    for (const NuocDiCoBan& nuoc : cacNuoc)
    {
        int diem = 0;
        if (const QuanCo* biAn = banCo.quanTai(nuoc.den.hang, nuoc.den.cot))
        {
            diem += giaTri(biAn->loai()) * 10;
        }
        diem += 8 - std::abs(4 - nuoc.den.cot);

        BanCo sauNuocDi = banCo;
        std::string quanBiAn;
        sauNuocDi.diChuyen(nuoc.tu.hang, nuoc.tu.cot, nuoc.den.hang, nuoc.den.cot, quanBiAn);
        const Phe doiThu = phe == Phe::Do ? Phe::Xanh : Phe::Do;
        if (sauNuocDi.dangBiChieu(doiThu))
        {
            diem += 300;
        }

        if (diem > diemTotNhat)
        {
            diemTotNhat = diem;
            totNhat = nuoc;
        }
    }
    return totNhat;
}
