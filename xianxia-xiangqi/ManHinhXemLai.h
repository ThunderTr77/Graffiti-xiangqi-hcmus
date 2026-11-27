#pragma once

#include "BanDich.h"
#include "TaiNguyenGame.h"
#include "TrinhXemLai.h"

#include <filesystem>
#include <memory>
#include <string>
#include <vector>

class ManHinhXemLai
{
public:
    explicit ManHinhXemLai(const TaiNguyenGame& taiNguyen);

    bool mo(const BoDieuKhienVan& van, bool tiengViet);
    bool mo(const std::filesystem::path& tep, bool tiengViet, std::string& loi);
    bool capNhatVaVe(Font fontTieuDe, Font fontNoiDung, Font fontQuan,
        const BanDich& dich, SkinBanCo skin, bool latBanCo);
    bool dangMo() const;
    int buocHienTai() const;

private:
    void taoDanhSachKyHieu(bool tiengViet);
    const TaiNguyenGame& taiNguyen_;
    std::unique_ptr<TrinhXemLai> trinh_;
    std::vector<std::string> kyHieu_;
};
