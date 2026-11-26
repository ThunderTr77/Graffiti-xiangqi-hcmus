#include "TheCo.h"

#include "CacQuanCo.h"

#include <memory>

namespace
{
std::unique_ptr<QuanCo> taoQuan(const QuanTheCo& quan)
{
    const int h = quan.viTri.hang;
    const int c = quan.viTri.cot;
    switch (quan.loai)
    {
    case LoaiQuan::Xe: return std::make_unique<Xe>(quan.phe, h, c);
    case LoaiQuan::Voi: return std::make_unique<Voi>(quan.phe, h, c);
    case LoaiQuan::Ma: return std::make_unique<Ma>(quan.phe, h, c);
    case LoaiQuan::Phao: return std::make_unique<Phao>(quan.phe, h, c);
    case LoaiQuan::Tuong: return std::make_unique<Tuong>(quan.phe, h, c);
    case LoaiQuan::Si: return std::make_unique<Si>(quan.phe, h, c);
    case LoaiQuan::Tot: return std::make_unique<Tot>(quan.phe, h, c);
    }
    return nullptr;
}
}

const std::vector<TheCo>& danhSachTheCo()
{
    static const std::vector<TheCo> danhSach{
        { KhoaChu::TheCo, {
            { LoaiQuan::Tuong, Phe::Do, { 9, 4 } }, { LoaiQuan::Xe, Phe::Do, { 5, 4 } },
            { LoaiQuan::Tuong, Phe::Xanh, { 0, 4 } }, { LoaiQuan::Si, Phe::Xanh, { 0, 3 } },
            { LoaiQuan::Si, Phe::Xanh, { 0, 5 } } }, Phe::Do },
        { KhoaChu::TheCo, {
            { LoaiQuan::Tuong, Phe::Do, { 9, 4 } }, { LoaiQuan::Phao, Phe::Do, { 6, 4 } },
            { LoaiQuan::Ma, Phe::Do, { 4, 3 } }, { LoaiQuan::Tuong, Phe::Xanh, { 0, 4 } },
            { LoaiQuan::Si, Phe::Xanh, { 1, 4 } } }, Phe::Do },
        { KhoaChu::TheCo, {
            { LoaiQuan::Tuong, Phe::Do, { 9, 4 } }, { LoaiQuan::Tot, Phe::Do, { 4, 4 } },
            { LoaiQuan::Tot, Phe::Do, { 3, 2 } }, { LoaiQuan::Tuong, Phe::Xanh, { 0, 4 } },
            { LoaiQuan::Voi, Phe::Xanh, { 2, 2 } } }, Phe::Do }
    };
    return danhSach;
}

BanCo taoBanCoTheCo(const TheCo& theCo)
{
    BanCo ban;
    ban.xoaTatCa();
    for (const QuanTheCo& quan : theCo.cacQuan)
        ban.themQuan(taoQuan(quan));
    return ban;
}
