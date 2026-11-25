#pragma once

#include "QuanCo.h"

class Xe final : public QuanCo
{
public:
    using QuanCo::QuanCo;
    bool kiemTraNuocDi(const BanCo& banCo, int hangDich, int cotDich) const override;
    void ve() const override;
    LoaiQuan loai() const override { return LoaiQuan::Xe; }
};

class Voi final : public QuanCo
{
public:
    using QuanCo::QuanCo;
    bool kiemTraNuocDi(const BanCo& banCo, int hangDich, int cotDich) const override;
    void ve() const override;
    LoaiQuan loai() const override { return LoaiQuan::Voi; }
};

class Ma final : public QuanCo
{
public:
    using QuanCo::QuanCo;
    bool kiemTraNuocDi(const BanCo& banCo, int hangDich, int cotDich) const override;
    void ve() const override;
    LoaiQuan loai() const override { return LoaiQuan::Ma; }
};

class Phao final : public QuanCo
{
public:
    using QuanCo::QuanCo;
    bool kiemTraNuocDi(const BanCo& banCo, int hangDich, int cotDich) const override;
    void ve() const override;
    LoaiQuan loai() const override { return LoaiQuan::Phao; }
};

class Tuong final : public QuanCo
{
public:
    using QuanCo::QuanCo;
    bool kiemTraNuocDi(const BanCo& banCo, int hangDich, int cotDich) const override;
    void ve() const override;
    LoaiQuan loai() const override { return LoaiQuan::Tuong; }
};

class Si final : public QuanCo
{
public:
    using QuanCo::QuanCo;
    bool kiemTraNuocDi(const BanCo& banCo, int hangDich, int cotDich) const override;
    void ve() const override;
    LoaiQuan loai() const override { return LoaiQuan::Si; }
};

class Tot final : public QuanCo
{
public:
    using QuanCo::QuanCo;
    bool kiemTraNuocDi(const BanCo& banCo, int hangDich, int cotDich) const override;
    void ve() const override;
    LoaiQuan loai() const override { return LoaiQuan::Tot; }
};
