#include "BanCo.h"

#include "CacQuanCo.h"
#include "QuanCo.h"

#include <algorithm>
#include <cstdlib>

namespace
{
std::unique_ptr<QuanCo> saoChepQuan(const QuanCo& quan)
{
    switch (quan.loai())
    {
    case LoaiQuan::Xe: return std::make_unique<Xe>(quan.phe(), quan.hang(), quan.cot());
    case LoaiQuan::Voi: return std::make_unique<Voi>(quan.phe(), quan.hang(), quan.cot());
    case LoaiQuan::Ma: return std::make_unique<Ma>(quan.phe(), quan.hang(), quan.cot());
    case LoaiQuan::Phao: return std::make_unique<Phao>(quan.phe(), quan.hang(), quan.cot());
    case LoaiQuan::Tuong: return std::make_unique<Tuong>(quan.phe(), quan.hang(), quan.cot());
    case LoaiQuan::Si: return std::make_unique<Si>(quan.phe(), quan.hang(), quan.cot());
    case LoaiQuan::Tot: return std::make_unique<Tot>(quan.phe(), quan.hang(), quan.cot());
    }
    return nullptr;
}
}

BanCo::BanCo()
{
    khoiTaoTieuChuan();
}

BanCo::BanCo(const BanCo& other)
{
    for (const auto& quan : other.quanCo_)
    {
        quanCo_.push_back(saoChepQuan(*quan));
    }
}

BanCo& BanCo::operator=(const BanCo& other)
{
    if (this != &other)
    {
        BanCo banSao(other);
        quanCo_.swap(banSao.quanCo_);
    }
    return *this;
}

BanCo::~BanCo() = default;

void BanCo::khoiTaoTieuChuan()
{
    xoaTatCa();

    const auto themHangChinh = [this](Phe phe, int hang)
    {
        themQuan(std::make_unique<Xe>(phe, hang, 0));
        themQuan(std::make_unique<Ma>(phe, hang, 1));
        themQuan(std::make_unique<Voi>(phe, hang, 2));
        themQuan(std::make_unique<Si>(phe, hang, 3));
        themQuan(std::make_unique<Tuong>(phe, hang, 4));
        themQuan(std::make_unique<Si>(phe, hang, 5));
        themQuan(std::make_unique<Voi>(phe, hang, 6));
        themQuan(std::make_unique<Ma>(phe, hang, 7));
        themQuan(std::make_unique<Xe>(phe, hang, 8));
    };

    themHangChinh(Phe::Xanh, 0);
    themQuan(std::make_unique<Phao>(Phe::Xanh, 2, 1));
    themQuan(std::make_unique<Phao>(Phe::Xanh, 2, 7));
    for (int cot = 0; cot < SoCot; cot += 2)
    {
        themQuan(std::make_unique<Tot>(Phe::Xanh, 3, cot));
    }

    themHangChinh(Phe::Do, 9);
    themQuan(std::make_unique<Phao>(Phe::Do, 7, 1));
    themQuan(std::make_unique<Phao>(Phe::Do, 7, 7));
    for (int cot = 0; cot < SoCot; cot += 2)
    {
        themQuan(std::make_unique<Tot>(Phe::Do, 6, cot));
    }
}

void BanCo::xoaTatCa()
{
    quanCo_.clear();
}

void BanCo::themQuan(std::unique_ptr<QuanCo> quan)
{
    if (quan && trongBien(quan->hang(), quan->cot()) && quanTai(quan->hang(), quan->cot()) == nullptr)
    {
        quanCo_.push_back(std::move(quan));
    }
}

bool BanCo::xoaQuanTai(int hang, int cot)
{
    const auto it = std::find_if(quanCo_.begin(), quanCo_.end(), [hang, cot](const auto& quan)
    {
        return quan->hang() == hang && quan->cot() == cot;
    });
    if (it == quanCo_.end())
    {
        return false;
    }
    quanCo_.erase(it);
    return true;
}

bool BanCo::trongBien(int hang, int cot) const
{
    return hang >= 0 && hang < SoHang && cot >= 0 && cot < SoCot;
}

const QuanCo* BanCo::quanTai(int hang, int cot) const
{
    const auto it = std::find_if(quanCo_.begin(), quanCo_.end(), [hang, cot](const auto& quan)
    {
        return quan->hang() == hang && quan->cot() == cot;
    });
    return it == quanCo_.end() ? nullptr : it->get();
}

QuanCo* BanCo::quanTai(int hang, int cot)
{
    return const_cast<QuanCo*>(static_cast<const BanCo&>(*this).quanTai(hang, cot));
}

int BanCo::demQuanGiua(int hangDau, int cotDau, int hangCuoi, int cotCuoi) const
{
    if (hangDau != hangCuoi && cotDau != cotCuoi)
    {
        return -1;
    }

    const int buocHang = (hangCuoi > hangDau) - (hangCuoi < hangDau);
    const int buocCot = (cotCuoi > cotDau) - (cotCuoi < cotDau);
    int soQuan = 0;
    int hang = hangDau + buocHang;
    int cot = cotDau + buocCot;
    while (hang != hangCuoi || cot != cotCuoi)
    {
        if (quanTai(hang, cot) != nullptr)
        {
            ++soQuan;
        }
        hang += buocHang;
        cot += buocCot;
    }
    return soQuan;
}

bool BanCo::nuocDiHopLe(const QuanCo& quan, int hangDich, int cotDich) const
{
    if (!trongBien(hangDich, cotDich) || (quan.hang() == hangDich && quan.cot() == cotDich))
    {
        return false;
    }
    const QuanCo* dich = quanTai(hangDich, cotDich);
    if (dich != nullptr && dich->phe() == quan.phe())
    {
        return false;
    }
    return quan.kiemTraNuocDi(*this, hangDich, cotDich);
}

bool BanCo::coTheDi(int hangDau, int cotDau, int hangDich, int cotDich)
{
    QuanCo* quan = quanTai(hangDau, cotDau);
    if (quan == nullptr || !nuocDiHopLe(*quan, hangDich, cotDich))
    {
        return false;
    }

    const ViTri viTriCu = quan->viTri();
    const Phe pheDi = quan->phe();
    auto itBiAn = std::find_if(quanCo_.begin(), quanCo_.end(), [hangDich, cotDich](const auto& q)
    {
        return q->hang() == hangDich && q->cot() == cotDich;
    });
    const std::size_t viTriBiAn = static_cast<std::size_t>(std::distance(quanCo_.begin(), itBiAn));
    std::unique_ptr<QuanCo> tamGiu;
    if (itBiAn != quanCo_.end())
    {
        tamGiu = std::move(*itBiAn);
        quanCo_.erase(itBiAn);
    }

    quan->capNhatViTri(hangDich, cotDich);
    const bool tuChieu = dangBiChieu(pheDi);
    quan->capNhatViTri(viTriCu.hang, viTriCu.cot);
    if (tamGiu)
    {
        quanCo_.insert(quanCo_.begin() + static_cast<std::ptrdiff_t>(viTriBiAn), std::move(tamGiu));
    }
    if (tuChieu)
    {
        return false;
    }

    return true;
}

bool BanCo::diChuyen(int hangDau, int cotDau, int hangDich, int cotDich, std::string& quanBiAn)
{
    if (!coTheDi(hangDau, cotDau, hangDich, cotDich))
    {
        return false;
    }

    QuanCo* quan = quanTai(hangDau, cotDau);
    auto itBiAn = std::find_if(quanCo_.begin(), quanCo_.end(), [hangDich, cotDich](const auto& q)
    {
        return q->hang() == hangDich && q->cot() == cotDich;
    });

    quanBiAn.clear();
    if (itBiAn != quanCo_.end())
    {
        quanBiAn = tenLoaiQuan((*itBiAn)->loai());
        quanCo_.erase(itBiAn);
    }
    quan->capNhatViTri(hangDich, cotDich);
    return true;
}

bool BanCo::dangBiChieu(Phe phe) const
{
    const QuanCo* tuong = nullptr;
    for (const auto& quan : quanCo_)
    {
        if (quan->phe() == phe && quan->loai() == LoaiQuan::Tuong)
        {
            tuong = quan.get();
            break;
        }
    }
    if (tuong == nullptr)
    {
        return false;
    }

    for (const auto& quan : quanCo_)
    {
        if (quan->phe() != phe && quan->kiemTraNuocDi(*this, tuong->hang(), tuong->cot()))
        {
            return true;
        }
    }
    return false;
}

const std::vector<std::unique_ptr<QuanCo>>& BanCo::cacQuan() const
{
    return quanCo_;
}

std::vector<NuocDiCoBan> BanCo::danhSachNuocDi(Phe phe)
{
    std::vector<ViTri> viTriQuan;
    for (const auto& quan : quanCo_)
    {
        if (quan->phe() == phe)
        {
            viTriQuan.push_back(quan->viTri());
        }
    }

    std::vector<NuocDiCoBan> ketQua;
    for (const ViTri tu : viTriQuan)
    {
        for (int hang = 0; hang < SoHang; ++hang)
        {
            for (int cot = 0; cot < SoCot; ++cot)
            {
                if (coTheDi(tu.hang, tu.cot, hang, cot))
                {
                    ketQua.push_back({ tu, { hang, cot } });
                }
            }
        }
    }
    return ketQua;
}
