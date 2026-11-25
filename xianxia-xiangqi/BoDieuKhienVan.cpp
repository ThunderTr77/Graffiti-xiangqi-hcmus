#include "BoDieuKhienVan.h"

#include "QuanCo.h"

#include <algorithm>

BoDieuKhienVan::BoDieuKhienVan() = default;

const BanCo& BoDieuKhienVan::banCo() const { return banCo_; }
BanCo& BoDieuKhienVan::banCo() { return banCo_; }
Phe BoDieuKhienVan::luot() const { return luot_; }
ViTri BoDieuKhienVan::conTro() const { return conTro_; }
const std::optional<ViTri>& BoDieuKhienVan::dangChon() const { return dangChon_; }
const std::vector<NuocDi>& BoDieuKhienVan::lichSu() const { return lichSu_; }
const std::string& BoDieuKhienVan::thongBao() const { return thongBao_; }

void BoDieuKhienVan::diChuyenConTro(int deltaHang, int deltaCot)
{
    conTro_.hang = std::clamp(conTro_.hang + deltaHang, 0, BanCo::SoHang - 1);
    conTro_.cot = std::clamp(conTro_.cot + deltaCot, 0, BanCo::SoCot - 1);
}

void BoDieuKhienVan::datConTro(ViTri viTri)
{
    if (banCo_.trongBien(viTri.hang, viTri.cot))
    {
        conTro_ = viTri;
    }
}

bool BoDieuKhienVan::xacNhan()
{
    QuanCo* taiConTro = banCo_.quanTai(conTro_.hang, conTro_.cot);
    if (!dangChon_)
    {
        if (taiConTro != nullptr && taiConTro->phe() == luot_)
        {
            dangChon_ = conTro_;
            thongBao_ = std::string(tenLoaiQuan(taiConTro->loai())) + " selected";
        }
        return false;
    }

    if (taiConTro != nullptr && taiConTro->phe() == luot_)
    {
        dangChon_ = conTro_;
        thongBao_ = std::string(tenLoaiQuan(taiConTro->loai())) + " selected";
        return false;
    }

    QuanCo* dangDi = banCo_.quanTai(dangChon_->hang, dangChon_->cot);
    if (dangDi == nullptr)
    {
        boChon();
        return false;
    }

    const NuocDi nuocDi{ dangDi->loai(), dangDi->phe(), *dangChon_, conTro_, {} };
    std::string quanBiAn;
    if (!banCo_.diChuyen(dangChon_->hang, dangChon_->cot, conTro_.hang, conTro_.cot, quanBiAn))
    {
        thongBao_ = "Invalid move";
        return false;
    }

    NuocDi daDi = nuocDi;
    daDi.quanBiAn = std::move(quanBiAn);
    lichSu_.push_back(std::move(daDi));
    dangChon_.reset();
    luot_ = luot_ == Phe::Do ? Phe::Xanh : Phe::Do;
    thongBao_ = std::string(tenPhe(luot_)) + " to move";
    return true;
}

void BoDieuKhienVan::boChon()
{
    dangChon_.reset();
    thongBao_ = std::string(tenPhe(luot_)) + " to move";
}
