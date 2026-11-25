#pragma once

#include "BanCo.h"

#include <optional>

class MayTinh
{
public:
    static std::optional<NuocDiCoBan> chonNuocDi(BanCo banCo, Phe phe);
};
