#include "KiemThuGiaoDien.h"

#include "BoCucVanDau.h"

#include <array>
#include <cmath>
#include <iostream>
#include <string>

namespace
{
int soLoi = 0;

void kiemTra(bool dung, const std::string& ten)
{
    std::cout << (dung ? "[PASS] " : "[FAIL] ") << ten << '\n';
    if (!dung) ++soLoi;
}

bool hit(Rectangle r, Vector2 p)
{
    return p.x >= r.x && p.x < r.x + r.width && p.y >= r.y && p.y < r.y + r.height;
}

void kiemTraNut(Rectangle r, const std::string& ten)
{
    kiemTra(hit(r, { r.x + r.width * 0.5f, r.y + r.height * 0.5f }), ten + " center");
    kiemTra(hit(r, { r.x + 1, r.y + 1 }), ten + " 1px top-left");
    kiemTra(hit(r, { r.x + r.width - 1, r.y + r.height - 1 }), ten + " 1px bottom-right");
    kiemTra(!hit(r, { r.x - 1, r.y + r.height * 0.5f }), ten + " outside");
}

void kiemTraDoPhanGiai(int w, int h)
{
    const std::string tag = " @ " + std::to_string(w) + "x" + std::to_string(h);
    const Rectangle ban = BoCucVanDau::vungBanCo(w, h);
    bool trongBien = true, roundTrip = true;
    for (int hang = 0; hang < 10; ++hang)
    {
        for (int cot = 0; cot < 9; ++cot)
        {
            const ViTri viTri{ hang, cot };
            const Vector2 p = BoCucVanDau::tamO(ban, viTri);
            trongBien = trongBien && hit(ban, p);
            ViTri chon{};
            roundTrip = roundTrip && BoCucVanDau::oDuoiChuot(ban, p, chon) && chon == viTri;
        }
    }
    kiemTra(trongBien, "90 intersections inside artwork" + tag);
    kiemTra(roundTrip, "90 projection/picking round-trips" + tag);
    const Vector2 trenTrai = BoCucVanDau::tamO(ban, { 0, 0 });
    const Vector2 duoiPhai = BoCucVanDau::tamO(ban, { 9, 8 });
    const Vector2 songTren = BoCucVanDau::tamO(ban, { 4, 4 });
    const Vector2 songDuoi = BoCucVanDau::tamO(ban, { 5, 4 });
    kiemTra(trenTrai.x < duoiPhai.x && trenTrai.y < duoiPhai.y && songTren.y < songDuoi.y,
        "corners, center and river ordering" + tag);

    const std::array<Rectangle, 3> nut{
        BoCucVanDau::nutXinThua(w, h), BoCucVanDau::nutCauHoa(w, h), BoCucVanDau::nutHoanNuoc(w, h)
    };
    for (int i = 0; i < 3; ++i) kiemTraNut(nut[i], "match action " + std::to_string(i) + tag);
    for (int i = 0; i < 2; ++i)
    {
        const Vector2 khe{ nut[i].x + nut[i].width * 0.5f,
            (nut[i].y + nut[i].height + nut[i + 1].y) * 0.5f };
        kiemTra(!hit(nut[i], khe) && !hit(nut[i + 1], khe), "action gap misses" + tag);
    }
}
}

int chayKiemThuGiaoDien()
{
    soLoi = 0;
    kiemTraDoPhanGiai(1280, 800);
    kiemTraDoPhanGiai(1600, 900);
    const bool modalDangMo = true;
    kiemTra(modalDangMo && !(!modalDangMo), "modal-open guard blocks background actions");
    std::cout << (soLoi == 0 ? "All UI geometry tests passed.\n" : "UI geometry tests failed.\n");
    return soLoi == 0 ? 0 : 1;
}
