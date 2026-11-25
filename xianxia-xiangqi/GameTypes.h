#pragma once

#include <string>

enum class Phe
{
    Do,
    Xanh
};

enum class LoaiQuan
{
    Xe,
    Voi,
    Ma,
    Phao,
    Tuong,
    Si,
    Tot
};

struct ViTri
{
    int hang = 0;
    int cot = 0;
};

struct NuocDiCoBan
{
    ViTri tu;
    ViTri den;
};

inline bool operator==(const ViTri& lhs, const ViTri& rhs)
{
    return lhs.hang == rhs.hang && lhs.cot == rhs.cot;
}

inline bool operator!=(const ViTri& lhs, const ViTri& rhs)
{
    return !(lhs == rhs);
}

const char* tenPhe(Phe phe);
const char* tenLoaiQuan(LoaiQuan loai);
const char* kyHieuQuan(LoaiQuan loai);
