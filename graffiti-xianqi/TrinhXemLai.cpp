#include "TrinhXemLai.h"

#include "CacQuanCo.h"
#include "QuanCo.h"

#include <algorithm>
#include <memory>

namespace
{
std::unique_ptr<QuanCo> taoQuan(LoaiQuan loai, Phe phe, ViTri viTri)
{
    switch (loai)
    {
    case LoaiQuan::Xe: return std::make_unique<Xe>(phe, viTri.hang, viTri.cot);
    case LoaiQuan::Voi: return std::make_unique<Voi>(phe, viTri.hang, viTri.cot);
    case LoaiQuan::Ma: return std::make_unique<Ma>(phe, viTri.hang, viTri.cot);
    case LoaiQuan::Phao: return std::make_unique<Phao>(phe, viTri.hang, viTri.cot);
    case LoaiQuan::Tuong: return std::make_unique<Tuong>(phe, viTri.hang, viTri.cot);
    case LoaiQuan::Si: return std::make_unique<Si>(phe, viTri.hang, viTri.cot);
    case LoaiQuan::Tot: return std::make_unique<Tot>(phe, viTri.hang, viTri.cot);
    }
    return nullptr;
}

std::unique_ptr<QuanCo> taoQuanBiAn(const NuocDi& nuoc)
{
    for (int i = static_cast<int>(LoaiQuan::Xe); i <= static_cast<int>(LoaiQuan::Tot); ++i)
    {
        const auto loai = static_cast<LoaiQuan>(i);
        if (nuoc.quanBiAn == tenLoaiQuan(loai))
            return taoQuan(loai, nuoc.phe == Phe::Do ? Phe::Xanh : Phe::Do, nuoc.den);
    }
    return nullptr;
}

bool cungBanCo(const BanCo& a, const BanCo& b)
{
    if (a.cacQuan().size() != b.cacQuan().size()) return false;
    for (const auto& quan : a.cacQuan())
    {
        const QuanCo* doiChieu = b.quanTai(quan->hang(), quan->cot());
        if (!doiChieu || doiChieu->phe() != quan->phe() || doiChieu->loai() != quan->loai())
            return false;
    }
    return true;
}
}

TrinhXemLai::TrinhXemLai(const BoDieuKhienVan& van)
{
    taoTuVan(van);
}

TrinhXemLai::TrinhXemLai(const std::filesystem::path& tep, std::string& loi)
{
    BoDieuKhienVan van;
    if (!van.tai(tep, loi)) return;
    taoTuVan(van);
}

void TrinhXemLai::taoTuVan(const BoDieuKhienVan& van)
{
    cacBan_.clear();
    cacNuoc_.clear();
    BanCo banDau = van.banCo();
    for (auto it = van.lichSu().rbegin(); it != van.lichSu().rend(); ++it)
    {
        const NuocDi& nuoc = *it;
        const QuanCo* quan = banDau.quanTai(nuoc.den.hang, nuoc.den.cot);
        if (!quan || quan->loai() != nuoc.loaiQuan || quan->phe() != nuoc.phe ||
            banDau.quanTai(nuoc.tu.hang, nuoc.tu.cot) != nullptr)
            return;

        auto biAn = nuoc.quanBiAn.empty() ? nullptr : taoQuanBiAn(nuoc);
        if (!nuoc.quanBiAn.empty() && !biAn) return;
        banDau.xoaQuanTai(nuoc.den.hang, nuoc.den.cot);
        banDau.themQuan(taoQuan(nuoc.loaiQuan, nuoc.phe, nuoc.tu));
        if (biAn) banDau.themQuan(std::move(biAn));
    }

    BoDieuKhienVan phatLai;
    phatLai.batDauTheCo(banDau,
        van.lichSu().empty() ? van.luot() : van.lichSu().front().phe);
    cacBan_.push_back(phatLai.banCo());
    for (const NuocDi& nuoc : van.lichSu())
    {
        const NuocDiCoBan coBan{ nuoc.tu, nuoc.den };
        if (!phatLai.thucHienNuocDi(coBan.tu, coBan.den))
        {
            cacBan_.clear();
            cacNuoc_.clear();
            hopLe_ = false;
            return;
        }
        cacNuoc_.push_back(coBan);
        cacBan_.push_back(phatLai.banCo());
    }
    if (!cungBanCo(phatLai.banCo(), van.banCo()))
    {
        cacBan_.clear();
        cacNuoc_.clear();
        return;
    }
    buoc_ = static_cast<int>(cacNuoc_.size());
    hopLe_ = true;
}

int TrinhXemLai::soBuoc() const { return static_cast<int>(cacNuoc_.size()); }

void TrinhXemLai::denBuoc(int buoc)
{
    buoc_ = std::clamp(buoc, 0, soBuoc());
}

const BanCo& TrinhXemLai::banCo() const
{
    static const BanCo banTrong;
    return cacBan_.empty() ? banTrong : cacBan_[static_cast<std::size_t>(buoc_)];
}

std::optional<NuocDiCoBan> TrinhXemLai::nuocCuoi() const
{
    if (buoc_ <= 0 || buoc_ > soBuoc()) return std::nullopt;
    return cacNuoc_[static_cast<std::size_t>(buoc_ - 1)];
}

int TrinhXemLai::buocHienTai() const { return buoc_; }
bool TrinhXemLai::hopLe() const { return hopLe_; }
