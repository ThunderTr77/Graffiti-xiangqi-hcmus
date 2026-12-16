#include "GameTypes.h"

const char* tenPhe(Phe phe)
{
    return phe == Phe::Do ? "Red" : "Teal";
}

const char* tenLoaiQuan(LoaiQuan loai)
{
    switch (loai)
    {
    case LoaiQuan::Xe: return "Rook";
    case LoaiQuan::Voi: return "Elephant";
    case LoaiQuan::Ma: return "Horse";
    case LoaiQuan::Phao: return "Cannon";
    case LoaiQuan::Tuong: return "General";
    case LoaiQuan::Si: return "Advisor";
    case LoaiQuan::Tot: return "Soldier";
    }
    return "Piece";
}

const char* kyHieuQuan(LoaiQuan loai)
{
    switch (loai)
    {
    case LoaiQuan::Xe: return "R";
    case LoaiQuan::Voi: return "E";
    case LoaiQuan::Ma: return "H";
    case LoaiQuan::Phao: return "C";
    case LoaiQuan::Tuong: return "G";
    case LoaiQuan::Si: return "A";
    case LoaiQuan::Tot: return "S";
    }
    return "?";
}
