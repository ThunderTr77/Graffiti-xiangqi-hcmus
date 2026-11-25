#pragma once

#include "BanDich.h"
#include "BoDieuKhienVan.h"

#include <raylib.h>

#include <future>
#include <optional>
#include <string>

enum class ManHinh
{
    MenuChinh,
    ChonVan,
    TrongVan,
    CaiDat,
    KetQua
};

class Game3D
{
public:
    int chay(bool tuChupAnhKiemThu = false, bool kiemThuTiengAnh = false,
        bool kiemThuMenu = false, bool kiemThuKetQua = false);

private:
    BoDieuKhienVan van_;
    BanDich banDich_;
    ManHinh manHinh_ = ManHinh::MenuChinh;
    ManHinh manHinhTruocCaiDat_ = ManHinh::MenuChinh;
    CheDoChoi cheDoChon_ = CheDoChoi::HaiNguoi;
    CauHinhCo cauHinhChon_ = CauHinhCo::TieuChuan;
    std::future<std::optional<NuocDiCoBan>> nuocMay_;
    bool mayDangTinh_ = false;
    bool hienLichSu_ = false;
    bool thoat_ = false;
    int mucChon_ = 0;
    std::size_t soNuocDaPhat_ = 0;
    std::string thongBaoUi_;
    double hetHanThongBao_ = 0.0;
};
