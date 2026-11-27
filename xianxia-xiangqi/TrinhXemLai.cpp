#include "TrinhXemLai.h"

#include "QuanCo.h"

#include <algorithm>

TrinhXemLai::TrinhXemLai(const BoDieuKhienVan& van)
{
    taoTuVan(van);
}

TrinhXemLai::TrinhXemLai(const std::filesystem::path& tep, std::string& loi)
{
    BoDieuKhienVan van;
    if (!van.tai(tep.string(), loi)) return;
    taoTuVan(van);
}

void TrinhXemLai::taoTuVan(const BoDieuKhienVan& van)
{
    const CauHinhCo cauHinhPhatLai = van.cauHinh() == CauHinhCo::TieuChuan
        ? CauHinhCo::TieuChuan : maHoaCauHinhChap(van.cauHinhChap());
    BoDieuKhienVan phatLai(van.cheDo(), cauHinhPhatLai);
    cacBan_.clear();
    cacNuoc_.clear();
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
