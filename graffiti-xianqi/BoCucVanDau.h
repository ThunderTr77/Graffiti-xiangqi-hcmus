#pragma once

#include "GameTypes.h"

#include <raylib.h>

class BoCucVanDau
{
public:
    static void datLichSu(bool hien);
    static Rectangle vungLichSu(int w, int h);
    static Rectangle vungBanCo(int rongManHinh, int caoManHinh);
    static Rectangle banTapTrung(int w, int h);
    static Rectangle bangTapTrung(int w, int h, bool tren);
    static Rectangle nutCaiDatTapTrung(int w, int h);
    static Vector2 tamO(Rectangle banCo, ViTri viTri);
    static bool oDuoiChuot(Rectangle banCo, Vector2 chuot, ViTri& ketQua);

    static Rectangle bangNguoiChoiDo(int rongManHinh, int caoManHinh);
    static Rectangle bangNguoiChoiXanh(int rongManHinh, int caoManHinh);
    static Rectangle nutXinThua(int rongManHinh, int caoManHinh);
    static Rectangle nutCauHoa(int rongManHinh, int caoManHinh);
    static Rectangle nutHoanNuoc(int rongManHinh, int caoManHinh);
    static Rectangle nutLamLai(int rongManHinh, int caoManHinh);
    static Rectangle nutLuuVan(int rongManHinh, int caoManHinh);
    static Rectangle nutMenuPhu(int rongManHinh, int caoManHinh);
    static Rectangle nutGoiYNuocDi(int rongManHinh, int caoManHinh);
    static Rectangle nutVeMenu(int rongManHinh, int caoManHinh);

    static Rectangle nguonNguoiChoiDo();
    static Rectangle nguonNguoiChoiXanh();
    static Rectangle nguonNutXinThua();
    static Rectangle nguonNutCauHoa();
    static Rectangle nguonNutHoanNuoc();
};
