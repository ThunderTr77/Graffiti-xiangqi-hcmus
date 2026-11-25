#pragma once
#include "BanDich.h"
#include "BoDieuKhienVan.h"
#include <raylib.h>
#include <optional>

class ManHinhKetQua
{
public:
    std::optional<int> ve(const BoDieuKhienVan& van, Font font, const BanDich& banDich, int mucChon) const;
};
