#pragma once
#include "BanDich.h"
#include "BoDieuKhienVan.h"
#include "HieuUng.h"
#include "TaiNguyenGame.h"
#include <raylib.h>
#include <optional>

class ManHinhKetQua
{
public:
    ManHinhKetQua() = default;
    explicit ManHinhKetQua(const TaiNguyenGame& taiNguyen);
    void datTaiNguyen(const TaiNguyenGame& taiNguyen);
    std::optional<int> ve(const BoDieuKhienVan& van, Font font, const BanDich& banDich, int mucChon) const;

private:
    const TaiNguyenGame* taiNguyen_ = nullptr;
    mutable HieuUng hieuUng_;
    mutable int theHeKetQua_ = -1;
};
