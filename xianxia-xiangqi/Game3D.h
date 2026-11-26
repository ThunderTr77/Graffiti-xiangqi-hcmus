#pragma once

#include "BanDich.h"
#include "BoDieuKhienVan.h"
#include "CaiDatGame.h"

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
    HuongDan,
    ChonVanLuu,
    KetQua
};

class Game3D
{
public:
    int chay(bool tuChupAnhKiemThu = false, bool kiemThuTiengAnh = false,
        bool kiemThuMenu = false, bool kiemThuKetQua = false, bool kiemThuCaiDat = false,
        bool kiemThuHuongDan = false, int trangHuongDanKiemThu = 0,
        int rongKiemThu = 0, int caoKiemThu = 0, bool kiemThuChonVan = false,
        bool kiemThuChonVanLuu = false, bool kiemThuGoiY = false);

private:
    struct KetQuaMay
    {
        int theHe = 0;
        std::optional<NuocDiCoBan> nuoc;
    };
    BoDieuKhienVan van_;
    BanDich banDich_;
    CaiDatGame caiDat_;
    ManHinh manHinh_ = ManHinh::MenuChinh;
    ManHinh manHinhTruocCaiDat_ = ManHinh::MenuChinh;
    ManHinh manHinhTruocHuongDan_ = ManHinh::MenuChinh;
    CheDoChoi cheDoChon_ = CheDoChoi::HaiNguoi;
    CauHinhCo cauHinhChon_ = CauHinhCo::TieuChuan;
    std::string tenDoChon_;
    std::string tenXanhChon_;
    int oNhapTen_ = -1;
    std::future<KetQuaMay> nuocMay_;
    int theHeVan_ = 0;
    bool mayDangTinh_ = false;
    bool hienLichSu_ = false;
    bool thoat_ = false;
    int mucChon_ = 0;
    std::size_t soNuocDaPhat_ = 0;
    std::string thongBaoUi_;
    double hetHanThongBao_ = 0.0;
};
