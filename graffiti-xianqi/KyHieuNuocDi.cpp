#include "KyHieuNuocDi.h"

#include "QuanCo.h"

#include <array>
#include <cstdlib>

namespace
{
int soCot(Phe phe, int cot)
{
    return phe == Phe::Do ? 9 - cot : cot + 1;
}

const char* tenQuanViet(LoaiQuan loai)
{
    switch (loai)
    {
    case LoaiQuan::Xe: return "Xe";
    case LoaiQuan::Voi: return "Tượng";
    case LoaiQuan::Ma: return "Mã";
    case LoaiQuan::Phao: return "Pháo";
    case LoaiQuan::Tuong: return "Tướng";
    case LoaiQuan::Si: return "Sĩ";
    case LoaiQuan::Tot: return "Tốt";
    }
    return "Quân";
}

bool dungCotDich(LoaiQuan loai)
{
    return loai == LoaiQuan::Ma || loai == LoaiQuan::Voi || loai == LoaiQuan::Si;
}

enum class ViTriTrungCot { Khong, Truoc, Sau };

ViTriTrungCot viTriTrungCot(const BanCo& banCo, const QuanCo& quan)
{
    const QuanCo* quanConLai = nullptr;
    for (const auto& ungVien : banCo.cacQuan())
    {
        if (ungVien.get() == &quan || ungVien->phe() != quan.phe() ||
            ungVien->loai() != quan.loai() || ungVien->cot() != quan.cot()) continue;
        if (quanConLai) return ViTriTrungCot::Khong;
        quanConLai = ungVien.get();
    }
    if (!quanConLai) return ViTriTrungCot::Khong;
    const bool oTruoc = quan.phe() == Phe::Do ? quan.hang() < quanConLai->hang() :
        quan.hang() > quanConLai->hang();
    return oTruoc ? ViTriTrungCot::Truoc : ViTriTrungCot::Sau;
}
}

std::string kyHieuNuoc(const BanCo& truocNuoc, const NuocDiCoBan& nuoc, bool tiengViet)
{
    const QuanCo* quan = truocNuoc.quanTai(nuoc.tu.hang, nuoc.tu.cot);
    if (!quan || !truocNuoc.trongBien(nuoc.den.hang, nuoc.den.cot)) return {};

    const Phe phe = quan->phe();
    const int cotDau = soCot(phe, nuoc.tu.cot);
    const int cotDich = soCot(phe, nuoc.den.cot);
    const ViTriTrungCot viTri = viTriTrungCot(truocNuoc, *quan);
    if (tiengViet)
    {
        std::string ketQua = std::string(tenQuanViet(quan->loai())) + " ";
        if (viTri == ViTriTrungCot::Truoc) ketQua += u8"trước ";
        else if (viTri == ViTriTrungCot::Sau) ketQua += "sau ";
        else ketQua += std::to_string(cotDau) + " ";
        if (nuoc.tu.hang == nuoc.den.hang)
            return ketQua + "bình " + std::to_string(cotDich);

        const bool tien = phe == Phe::Do ? nuoc.den.hang < nuoc.tu.hang : nuoc.den.hang > nuoc.tu.hang;
        ketQua += tien ? "tiến " : "thoái ";
        return ketQua + std::to_string(dungCotDich(quan->loai()) ? cotDich :
            std::abs(nuoc.den.hang - nuoc.tu.hang));
    }

    std::string ketQua = std::string(kyHieuQuan(quan->loai()));
    if (viTri == ViTriTrungCot::Truoc) ketQua += "+";
    else if (viTri == ViTriTrungCot::Sau) ketQua += "-";
    else ketQua += std::to_string(cotDau);
    if (nuoc.tu.hang == nuoc.den.hang) return ketQua + "=" + std::to_string(cotDich);
    const bool tien = phe == Phe::Do ? nuoc.den.hang < nuoc.tu.hang : nuoc.den.hang > nuoc.tu.hang;
    ketQua += tien ? "+" : "-";
    return ketQua + std::to_string(dungCotDich(quan->loai()) ? cotDich :
        std::abs(nuoc.den.hang - nuoc.tu.hang));
}
