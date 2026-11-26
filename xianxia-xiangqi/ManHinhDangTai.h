#pragma once

#include "BanDich.h"

#include <raylib.h>

class ManHinhDangTai
{
public:
    static void ve(Font fontTieuDe, Font fontNoiDung, const BanDich& d,
        const Texture2D* nen, float tienDo);
};
