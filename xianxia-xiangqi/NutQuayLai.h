#pragma once

#include "BanDich.h"

#include <raylib.h>

class NutQuayLai
{
public:
    static Rectangle boCuc(int rongManHinh, int caoManHinh);
    static bool chuaDiem(Rectangle khung, Vector2 diem);
    static bool ve(const Texture2D& texture, Font font, const BanDich& banDich);
};
