#pragma once

#include "BanCo.h"

#include <optional>
#include <string>
#include <vector>

enum class CheDoChoi
{
    HaiNguoi,
    DauMay
};

enum class CauHinhCo
{
    TieuChuan,
    ChapXeDo
};

enum class KetQuaVan
{
    DangChoi,
    DoThang,
    XanhThang
};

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
    BoDieuKhienVan(CheDoChoi cheDo = CheDoChoi::HaiNguoi,
        CauHinhCo cauHinh = CauHinhCo::TieuChuan);

    void batDauMoi(CheDoChoi cheDo, CauHinhCo cauHinh);

    const BanCo& banCo() const;
    BanCo& banCo();
    Phe luot() const;
    ViTri conTro() const;
    const std::optional<ViTri>& dangChon() const;
    const std::vector<NuocDi>& lichSu() const;
    const std::string& thongBao() const;
    CheDoChoi cheDo() const;
    CauHinhCo cauHinh() const;
    KetQuaVan ketQua() const;
    float thoiGianDo() const;
    float thoiGianXanh() const;
    bool daKetThuc() const;
    bool denLuotMay() const;

    void diChuyenConTro(int deltaHang, int deltaCot);
    void datConTro(ViTri viTri);
    bool xacNhan();
    void boChon();
    void capNhatDongHo(float deltaGiay);
    bool thucHienNuocDi(ViTri tu, ViTri den);
    bool luu(const std::string& duongDan, std::string& loi) const;
    bool tai(const std::string& duongDan, std::string& loi);

private:
    void capNhatSauNuocDi(Phe pheVuaDi);

    BanCo banCo_;
    CheDoChoi cheDo_ = CheDoChoi::HaiNguoi;
    CauHinhCo cauHinh_ = CauHinhCo::TieuChuan;
    KetQuaVan ketQua_ = KetQuaVan::DangChoi;
    Phe luot_ = Phe::Do;
    ViTri conTro_{ 9, 0 };
    std::optional<ViTri> dangChon_;
    std::vector<NuocDi> lichSu_;
    std::string thongBao_ = "Red to move";
    float thoiGianDo_ = 300.0f;
    float thoiGianXanh_ = 300.0f;
};
