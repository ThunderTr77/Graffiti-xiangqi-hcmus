#pragma once

#include "BanCo.h"

#include <optional>
#include <string>
#include <vector>

struct NuocDi
{
    LoaiQuan loaiQuan = LoaiQuan::Tot;
    Phe phe = Phe::Do;
    ViTri tu;
    ViTri den;
    std::string quanBiAn;
};

class BoDieuKhienVan
{
public:
    BoDieuKhienVan();

    const BanCo& banCo() const;
    BanCo& banCo();
    Phe luot() const;
    ViTri conTro() const;
    const std::optional<ViTri>& dangChon() const;
    const std::vector<NuocDi>& lichSu() const;
    const std::string& thongBao() const;

    void diChuyenConTro(int deltaHang, int deltaCot);
    void datConTro(ViTri viTri);
    bool xacNhan();
    void boChon();

private:
    BanCo banCo_;
    Phe luot_ = Phe::Do;
    ViTri conTro_{ 9, 0 };
    std::optional<ViTri> dangChon_;
    std::vector<NuocDi> lichSu_;
    std::string thongBao_ = "Red to move";
};
