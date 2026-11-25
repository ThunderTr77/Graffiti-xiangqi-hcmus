#pragma once

#include "GameTypes.h"

#include <memory>
#include <string>
#include <vector>

class QuanCo;

class BanCo
{
public:
    static constexpr int SoHang = 10;
    static constexpr int SoCot = 9;

    BanCo();
    BanCo(const BanCo& other);
    BanCo& operator=(const BanCo& other);
    BanCo(BanCo&&) noexcept = default;
    BanCo& operator=(BanCo&&) noexcept = default;
    ~BanCo();

    void khoiTaoTieuChuan();
    void xoaTatCa();
    void themQuan(std::unique_ptr<QuanCo> quan);
    bool xoaQuanTai(int hang, int cot);

    bool trongBien(int hang, int cot) const;
    const QuanCo* quanTai(int hang, int cot) const;
    QuanCo* quanTai(int hang, int cot);
    int demQuanGiua(int hangDau, int cotDau, int hangCuoi, int cotCuoi) const;
    bool nuocDiHopLe(const QuanCo& quan, int hangDich, int cotDich) const;
    bool coTheDi(int hangDau, int cotDau, int hangDich, int cotDich);
    bool diChuyen(int hangDau, int cotDau, int hangDich, int cotDich, std::string& quanBiAn);
    bool dangBiChieu(Phe phe) const;
    std::vector<NuocDiCoBan> danhSachNuocDi(Phe phe);

    const std::vector<std::unique_ptr<QuanCo>>& cacQuan() const;

private:
    std::vector<std::unique_ptr<QuanCo>> quanCo_;
};
