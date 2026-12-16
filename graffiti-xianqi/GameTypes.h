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

enum class SkinBanCo { Graffiti, GoCoDien, DemNeon, GiayMuc, SoLuong };
enum class MucDoMay { De, TrungBinh, Kho };
enum class LoaiThongBao { Khong, ChonQuan, NuocKhongHopLe, AnQuan, Chieu, DeNghiHoa, TuChoiHoa,
    ChapNhanHoa, XinThua, HoanTac, LamLai, DaLuu, LoiLuu, HetGio };
struct ThongBaoVan {
    LoaiThongBao loai = LoaiThongBao::Khong;
    Phe phe = Phe::Do;              // the side that acted (for DeNghiHoa: the side offering the draw)
    LoaiQuan quan = LoaiQuan::Tot;  // the piece that moved or was selected
    LoaiQuan quanBiAn = LoaiQuan::Tot;
    ViTri viTri{};                  // where it happened (capture square, for effects)
    int theHe = 0;                  // increments on every new message, so the UI can detect new events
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
