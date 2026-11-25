#include "KiemThuLuat.h"

#include "BanCo.h"
#include "BoDieuKhienVan.h"
#include "CacQuanCo.h"
#include "QuanCo.h"

#include <iostream>
#include <memory>
#include <string>

namespace
{
int soLoi = 0;

void kiemTra(bool dieuKien, const char* ten)
{
    if (dieuKien)
    {
        std::cout << "[PASS] " << ten << '\n';
    }
    else
    {
        ++soLoi;
        std::cerr << "[FAIL] " << ten << '\n';
    }
}
}

int chayKiemThuLuat()
{
    BanCo ban;
    kiemTra(ban.cacQuan().size() == 32, "Standard setup has 32 pieces");
    kiemTra(ban.quanTai(9, 0) != nullptr && ban.quanTai(9, 0)->loai() == LoaiQuan::Xe,
        "Regression cursor origin contains a rook");

    int xeDo = 0;
    int voiDo = 0;
    for (const auto& quan : ban.cacQuan())
    {
        if (quan->phe() == Phe::Do && quan->loai() == LoaiQuan::Xe) ++xeDo;
        if (quan->phe() == Phe::Do && quan->loai() == LoaiQuan::Voi) ++voiDo;
    }
    kiemTra(xeDo == 2 && voiDo == 2, "Regression setup keeps two red rooks and elephants");
    kiemTra(!ban.nuocDiHopLe(*ban.quanTai(9, 0), 5, 0), "Rook is blocked in initial setup");
    kiemTra(!ban.nuocDiHopLe(*ban.quanTai(9, 1), 8, 3), "Horse leg is blocked");
    kiemTra(!ban.nuocDiHopLe(*ban.quanTai(9, 2), 4, 7), "Elephant cannot cross the river");

    BanCo theMaDoc;
    theMaDoc.xoaTatCa();
    theMaDoc.themQuan(std::make_unique<Ma>(Phe::Do, 7, 1));
    kiemTra(theMaDoc.nuocDiHopLe(*theMaDoc.quanTai(7, 1), 5, 2),
        "Horse moves when its vertical leg is clear (Antigravity case 1)");
    theMaDoc.themQuan(std::make_unique<Tot>(Phe::Do, 6, 1));
    kiemTra(!theMaDoc.nuocDiHopLe(*theMaDoc.quanTai(7, 1), 5, 2),
        "Horse is blocked on its vertical leg (Antigravity case 2)");

    BanCo theMaNgang;
    theMaNgang.xoaTatCa();
    theMaNgang.themQuan(std::make_unique<Ma>(Phe::Do, 4, 4));
    theMaNgang.themQuan(std::make_unique<Tot>(Phe::Do, 4, 5));
    kiemTra(!theMaNgang.nuocDiHopLe(*theMaNgang.quanTai(4, 4), 3, 6),
        "Horse is blocked on its horizontal leg (Antigravity case 3)");

    BanCo thePhao;
    thePhao.xoaTatCa();
    thePhao.themQuan(std::make_unique<Phao>(Phe::Do, 7, 1));
    thePhao.themQuan(std::make_unique<Tot>(Phe::Do, 5, 1));
    thePhao.themQuan(std::make_unique<Xe>(Phe::Xanh, 3, 1));
    kiemTra(thePhao.nuocDiHopLe(*thePhao.quanTai(7, 1), 3, 1), "Cannon captures over exactly one screen");

    BanCo theDoiMat;
    theDoiMat.xoaTatCa();
    theDoiMat.themQuan(std::make_unique<Tuong>(Phe::Do, 9, 4));
    theDoiMat.themQuan(std::make_unique<Tuong>(Phe::Xanh, 0, 4));
    theDoiMat.themQuan(std::make_unique<Xe>(Phe::Do, 5, 4));
    std::string biAn;
    kiemTra(!theDoiMat.diChuyen(5, 4, 5, 5, biAn), "Move cannot expose facing generals");

    BanCo theTot;
    theTot.xoaTatCa();
    theTot.themQuan(std::make_unique<Tot>(Phe::Do, 6, 0));
    kiemTra(theTot.nuocDiHopLe(*theTot.quanTai(6, 0), 5, 0), "Soldier advances before crossing");
    kiemTra(!theTot.nuocDiHopLe(*theTot.quanTai(6, 0), 6, 1), "Soldier cannot move sideways before crossing");

    BoDieuKhienVan van;
    van.datConTro({ 6, 0 });
    van.xacNhan();
    van.datConTro({ 5, 0 });
    kiemTra(van.xacNhan(), "Controller performs one legal move through shared rules");
    kiemTra(van.luot() == Phe::Xanh && van.lichSu().size() == 1, "Legal move changes turn and records history");
    kiemTra(van.conTro() == ViTri{ 5, 0 }, "Cursor remains on destination");

    std::cout << (soLoi == 0 ? "All rule tests passed.\n" : "Rule tests failed.\n");
    return soLoi == 0 ? 0 : 1;
}
