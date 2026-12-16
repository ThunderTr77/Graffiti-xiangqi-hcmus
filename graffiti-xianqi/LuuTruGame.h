#pragma once

#include "BoDieuKhienVan.h"

#include <filesystem>
#include <string>
#include <vector>

struct ThongTinVanLuu
{
    std::filesystem::path tep;
    std::string ten;
    std::string ngayLuu;
    KetQuaVan ketQua = KetQuaVan::DangChoi;
    CheDoChoi cheDo = CheDoChoi::HaiNguoi;
    std::string tenDo;
    std::string tenXanh;
    int soNuoc = 0;
    bool hopLe = true;
};

class LuuTruGame
{
public:
    static std::filesystem::path thuMucDuLieu();
    static std::filesystem::path tepLuuTuongThichCu();
    static std::filesystem::path thuMucVanLuu();
    static std::filesystem::path tepCaiDat();
    static std::vector<std::filesystem::path> lietKeVanLuu();
    static std::vector<ThongTinVanLuu> docDanhSachVanLuu();
    static std::filesystem::path taoTepVanLuuMoi();
};
