#include "MayTinh.h"

#include "QuanCo.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <limits>
#include <random>
#include <string>
#include <vector>

namespace
{
int giaTri(LoaiQuan loai)
{
    switch (loai)
    {
    case LoaiQuan::Tuong: return 100000;
    case LoaiQuan::Xe: return 900;
    case LoaiQuan::Phao: return 450;
    case LoaiQuan::Ma: return 400;
    case LoaiQuan::Voi: return 220;
    case LoaiQuan::Si: return 220;
    case LoaiQuan::Tot: return 100;
    }
    return 0;
}

Phe doiThu(Phe phe) { return phe == Phe::Do ? Phe::Xanh : Phe::Do; }

bool coTuong(const BanCo& banCo, Phe phe)
{
    for (const auto& quan : banCo.cacQuan())
        if (quan->phe() == phe && quan->loai() == LoaiQuan::Tuong) return true;
    return false;
}

int danhGia(const BanCo& banCo, Phe phe)
{
    int diem = 0;
    for (const auto& quan : banCo.cacQuan())
    {
        int gia = giaTri(quan->loai());
        if (quan->loai() == LoaiQuan::Tot)
        {
            const bool quaSong = quan->phe() == Phe::Do ? quan->hang() <= 4 : quan->hang() >= 5;
            if (quaSong) gia += 35;
        }
        diem += quan->phe() == phe ? gia : -gia;
    }
    if (banCo.dangBiChieu(doiThu(phe))) diem += 45;
    if (banCo.dangBiChieu(phe)) diem -= 45;
    return diem;
}

int diemSapXep(const BanCo& banCo, const NuocDiCoBan& nuoc)
{
    int diem = 8 - std::abs(4 - nuoc.den.cot);
    if (const QuanCo* biAn = banCo.quanTai(nuoc.den.hang, nuoc.den.cot))
        diem += giaTri(biAn->loai()) * 10;
    return diem;
}

void sapXepNuoc(const BanCo& banCo, std::vector<NuocDiCoBan>& cacNuoc)
{
    std::stable_sort(cacNuoc.begin(), cacNuoc.end(), [&](const auto& a, const auto& b)
    {
        return diemSapXep(banCo, a) > diemSapXep(banCo, b);
    });
}

BanCo sauNuoc(const BanCo& banCo, const NuocDiCoBan& nuoc)
{
    BanCo ketQua = banCo;
    std::string biAn;
    ketQua.diChuyen(nuoc.tu.hang, nuoc.tu.cot, nuoc.den.hang, nuoc.den.cot, biAn);
    return ketQua;
}

int timKiem(BanCo banCo, Phe luot, Phe goc, int doSau, int alpha, int beta)
{
    if (!coTuong(banCo, goc)) return -1000000 - doSau;
    if (!coTuong(banCo, doiThu(goc))) return 1000000 + doSau;
    if (doSau <= 0) return danhGia(banCo, goc);

    auto cacNuoc = banCo.danhSachNuocDi(luot);
    if (cacNuoc.empty()) return luot == goc ? -900000 - doSau : 900000 + doSau;
    sapXepNuoc(banCo, cacNuoc);
    // Keep the deeper search comfortably interactive. Move ordering preserves
    // captures and central forcing moves before this beam is trimmed.
    if (cacNuoc.size() > 12) cacNuoc.resize(12);

    if (luot == goc)
    {
        int totNhat = std::numeric_limits<int>::min();
        for (const auto& nuoc : cacNuoc)
        {
            totNhat = std::max(totNhat, timKiem(sauNuoc(banCo, nuoc), doiThu(luot), goc,
                doSau - 1, alpha, beta));
            alpha = std::max(alpha, totNhat);
            if (beta <= alpha) break;
        }
        return totNhat;
    }

    int totNhat = std::numeric_limits<int>::max();
    for (const auto& nuoc : cacNuoc)
    {
        totNhat = std::min(totNhat, timKiem(sauNuoc(banCo, nuoc), doiThu(luot), goc,
            doSau - 1, alpha, beta));
        beta = std::min(beta, totNhat);
        if (beta <= alpha) break;
    }
    return totNhat;
}

std::optional<NuocDiCoBan> chon(BanCo banCo, Phe phe, int doSau, bool ngauNhien)
{
    auto cacNuoc = banCo.danhSachNuocDi(phe);
    if (cacNuoc.empty()) return std::nullopt;
    sapXepNuoc(banCo, cacNuoc);

    struct LuaChon { NuocDiCoBan nuoc; int diem; };
    std::vector<LuaChon> xepHang;
    xepHang.reserve(cacNuoc.size());
    for (const auto& nuoc : cacNuoc)
    {
        const int diem = timKiem(sauNuoc(banCo, nuoc), doiThu(phe), phe, doSau - 1,
            std::numeric_limits<int>::min() + 1, std::numeric_limits<int>::max());
        xepHang.push_back({ nuoc, diem });
    }
    std::stable_sort(xepHang.begin(), xepHang.end(), [](const auto& a, const auto& b)
    {
        return a.diem > b.diem;
    });

    if (!ngauNhien || xepHang.size() == 1) return xepHang.front().nuoc;
    const std::size_t gioiHan = std::min<std::size_t>(3, xepHang.size());
    static std::mt19937 boSinh(static_cast<unsigned int>(
        std::chrono::high_resolution_clock::now().time_since_epoch().count()));
    std::uniform_int_distribution<std::size_t> phanPhoi(0, gioiHan - 1);
    return xepHang[phanPhoi(boSinh)].nuoc;
}
}

std::optional<NuocDiCoBan> MayTinh::chonNuocDi(BanCo banCo, Phe phe, MucDoMay mucDo)
{
    switch (mucDo)
    {
    case MucDoMay::De: return chon(std::move(banCo), phe, 1, true);
    case MucDoMay::TrungBinh: return chon(std::move(banCo), phe, 2, false);
    case MucDoMay::Kho: return chon(std::move(banCo), phe, 3, false);
    }
    return chon(std::move(banCo), phe, 2, false);
}

std::optional<NuocDiCoBan> MayTinh::chonNuocDi(BanCo banCo, Phe phe)
{
    return chonNuocDi(std::move(banCo), phe, MucDoMay::TrungBinh);
}

std::optional<NuocDiCoBan> MayTinh::goiYNuoc(BanCo banCo, Phe phe)
{
    return chonNuocDi(std::move(banCo), phe, MucDoMay::Kho);
}
