#pragma once

#include "BoDieuKhienVan.h"

#include <future>
#include <optional>

class Game3D
{
public:
    int chay(bool tuChupAnhKiemThu = false);

private:
    BoDieuKhienVan van_;
    std::future<std::optional<NuocDiCoBan>> nuocMay_;
    bool mayDangTinh_ = false;
};
