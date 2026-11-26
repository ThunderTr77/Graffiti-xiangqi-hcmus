#pragma once

#include "BanDich.h"
#include "BoDieuKhienVan.h"
#include "CaiDatGame.h"

#include <raylib.h>

#include <filesystem>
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
    GioiThieu,
    ChonVanLuu,
    KetQua
};

enum class CheDoChay
{
    Choi,
    KiemThuLuat,
    KiemThuGiaoDien
};

enum class AnhKiemThu
{
    Khong,
    VanDau,
    Menu,
    KetQua,
    CaiDat,
    HuongDan,
    ChonVan,
    ChonVanLuu,
    GoiYNuocDi
};

struct TuyChonUngDung
{
    CheDoChay cheDo = CheDoChay::Choi;
    AnhKiemThu anhKiemThu = AnhKiemThu::Khong;
    bool tiengAnh = false;
    int trangHuongDan = 0;
    int rongCuaSo = 0;
    int caoCuaSo = 0;

    bool tuChupAnh() const { return anhKiemThu != AnhKiemThu::Khong; }
};

TuyChonUngDung phanTichTuyChon(int argc, char** argv);

class UngDung
{
public:
    explicit UngDung(TuyChonUngDung tuyChon = {});
    int chay();

private:
    void veManHinhDangTai(Font font, float tienDo) const;
    void chupAnhDangTai(Font font) const;
    std::filesystem::path duongDanAnhKiemThu(const char* tenTep) const;
    const char* tenAnhKiemThu() const;
    bool veGioiThieu(Font font, const Texture2D& nutQuayLai) const;

    struct KetQuaMay
    {
        int theHe = 0;
        std::optional<NuocDiCoBan> nuoc;
    };
    TuyChonUngDung tuyChon_;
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
