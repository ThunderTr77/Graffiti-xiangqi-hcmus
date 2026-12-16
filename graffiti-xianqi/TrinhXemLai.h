#pragma once

#include "BoDieuKhienVan.h"

#include <filesystem>
#include <optional>
#include <string>
#include <vector>

class TrinhXemLai
{
public:
    explicit TrinhXemLai(const BoDieuKhienVan& van);
    TrinhXemLai(const std::filesystem::path& tep, std::string& loi);

    int soBuoc() const;
    void denBuoc(int buoc);
    const BanCo& banCo() const;
    std::optional<NuocDiCoBan> nuocCuoi() const;
    int buocHienTai() const;
    bool hopLe() const;

private:
    void taoTuVan(const BoDieuKhienVan& van);

    std::vector<BanCo> cacBan_;
    std::vector<NuocDiCoBan> cacNuoc_;
    int buoc_ = 0;
    bool hopLe_ = false;
};
