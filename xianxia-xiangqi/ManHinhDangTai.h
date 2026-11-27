#pragma once

#include "BanDich.h"

#include <raylib.h>

class ManHinhDangTai
{
public:
    static void datLogo(const Texture2D* logo);
    static void datNenHero(const Texture2D* nenHero);
    static void datNenHeroDoc(const Texture2D* nenHeroDoc);
    static void ve(Font fontTieuDe, Font fontNoiDung, const BanDich& d,
        const Texture2D* nen, float tienDo);
};
