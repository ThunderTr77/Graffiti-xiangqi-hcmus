#pragma once

#include "BanCo.h"

#include <optional>

class MayTinh
{
public:
    static std::optional<NuocDiCoBan> chonNuocDi(BanCo banCo, Phe phe, MucDoMay mucDo);
    static std::optional<NuocDiCoBan> chonNuocDi(BanCo banCo, Phe phe);
    static std::optional<NuocDiCoBan> goiYNuoc(BanCo banCo, Phe phe);
};
