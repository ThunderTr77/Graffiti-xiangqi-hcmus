#include "KiemThuLuat.h"

#include "BanCo.h"
#include "BoDieuKhienVan.h"
#include "CacQuanCo.h"
#include "CaiDatGame.h"
#include "MayTinh.h"
#include "QuanCo.h"

#include <cmath>
#include <filesystem>
#include <fstream>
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

    BanCo theVoi;
    theVoi.xoaTatCa();
    theVoi.themQuan(std::make_unique<Voi>(Phe::Do, 7, 2));
    theVoi.themQuan(std::make_unique<Tot>(Phe::Do, 6, 3));
    kiemTra(!theVoi.nuocDiHopLe(*theVoi.quanTai(7, 2), 5, 4), "Elephant eye can be blocked");

    BanCo theCung;
    theCung.xoaTatCa();
    theCung.themQuan(std::make_unique<Si>(Phe::Do, 9, 3));
    theCung.themQuan(std::make_unique<Tuong>(Phe::Do, 9, 4));
    kiemTra(theCung.nuocDiHopLe(*theCung.quanTai(9, 3), 8, 4) &&
        !theCung.nuocDiHopLe(*theCung.quanTai(9, 3), 8, 2),
        "Advisor moves diagonally and stays inside the palace");
    kiemTra(theCung.nuocDiHopLe(*theCung.quanTai(9, 4), 8, 4) &&
        !theCung.nuocDiHopLe(*theCung.quanTai(9, 4), 9, 6),
        "General moves orthogonally and stays inside the palace");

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

    BanCo phaoKhongNgoi;
    phaoKhongNgoi.xoaTatCa();
    phaoKhongNgoi.themQuan(std::make_unique<Phao>(Phe::Do, 7, 1));
    phaoKhongNgoi.themQuan(std::make_unique<Xe>(Phe::Xanh, 3, 1));
    kiemTra(!phaoKhongNgoi.nuocDiHopLe(*phaoKhongNgoi.quanTai(7, 1), 3, 1),
        "Cannon cannot capture without a screen");
    phaoKhongNgoi.themQuan(std::make_unique<Tot>(Phe::Do, 6, 1));
    phaoKhongNgoi.themQuan(std::make_unique<Tot>(Phe::Do, 5, 1));
    kiemTra(!phaoKhongNgoi.nuocDiHopLe(*phaoKhongNgoi.quanTai(7, 1), 3, 1),
        "Cannon cannot capture over two screens");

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
    BanCo totQuaSong;
    totQuaSong.xoaTatCa();
    totQuaSong.themQuan(std::make_unique<Tot>(Phe::Do, 4, 4));
    kiemTra(totQuaSong.nuocDiHopLe(*totQuaSong.quanTai(4, 4), 4, 5) &&
        !totQuaSong.nuocDiHopLe(*totQuaSong.quanTai(4, 4), 5, 4),
        "Soldier may move sideways after crossing but never backward");

    BoDieuKhienVan van;
    van.datConTro({ 6, 0 });
    van.xacNhan();
    const auto goiYTot = van.nuocDiHopLeDaChon();
    kiemTra(goiYTot.size() == 1 && goiYTot.front() == ViTri{ 5, 0 },
        "Selected piece hints use the shared legal move rules");
    van.datConTro({ 5, 0 });
    kiemTra(van.xacNhan(), "Controller performs one legal move through shared rules");
    kiemTra(van.luot() == Phe::Xanh && van.lichSu().size() == 1, "Legal move changes turn and records history");
    kiemTra(van.conTro() == ViTri{ 5, 0 }, "Cursor remains on destination");

    BoDieuKhienVan hoanTac;
    hoanTac.thucHienNuocDi({ 6, 0 }, { 5, 0 });
    hoanTac.thucHienNuocDi({ 3, 0 }, { 4, 0 });
    hoanTac.thucHienNuocDi({ 5, 0 }, { 4, 0 });
    kiemTra(hoanTac.banCo().cacQuan().size() == 31 && hoanTac.hoanNuoc() &&
        hoanTac.banCo().cacQuan().size() == 32 && hoanTac.banCo().quanTai(5, 0) != nullptr &&
        hoanTac.banCo().quanTai(4, 0) != nullptr && hoanTac.luot() == Phe::Do && hoanTac.lichSu().size() == 2,
        "Undo restores captured piece, board, turn, and history");

    BoDieuKhienVan hoanMay(CheDoChoi::DauMay, CauHinhCo::TieuChuan);
    hoanMay.thucHienNuocDi({ 6, 0 }, { 5, 0 });
    hoanMay.thucHienNuocDi({ 3, 0 }, { 4, 0 });
    kiemTra(hoanMay.hoanNuoc() && hoanMay.luot() == Phe::Do && hoanMay.lichSu().empty(),
        "Undo in computer mode restores the human turn before both plies");

    BoDieuKhienVan xinThua;
    xinThua.xinThua();
    kiemTra(xinThua.ketQua() == KetQuaVan::XanhThang && xinThua.thongBao() == "Resigned",
        "Resign awards the game to the opposing side");
    BoDieuKhienVan cauHoa;
    cauHoa.chapNhanHoa();
    kiemTra(cauHoa.ketQua() == KetQuaVan::Hoa && cauHoa.thongBao() == "Draw agreed",
        "Accepted draw ends the game as a draw");

    BoDieuKhienVan nuocSai;
    const float gioTruocNuocSai = nuocSai.thoiGianDo();
    kiemTra(!nuocSai.thucHienNuocDi({ 9, 0 }, { 5, 0 }) &&
        nuocSai.luot() == Phe::Do && nuocSai.lichSu().empty() &&
        nuocSai.thoiGianDo() == gioTruocNuocSai,
        "Invalid move preserves board turn history and clock");

    BoDieuKhienVan coChap(CheDoChoi::HaiNguoi, CauHinhCo::ChapXeDo);
    kiemTra(coChap.banCo().cacQuan().size() == 31 && coChap.banCo().quanTai(9, 0) == nullptr,
        "Handicap setup clearly removes the red left rook");

    BoDieuKhienVan dongHo;
    dongHo.capNhatDongHo(1.5f);
    kiemTra(std::abs(dongHo.thoiGianDo() - 298.5f) < 0.01f &&
        std::abs(dongHo.thoiGianXanh() - 300.0f) < 0.01f,
        "Only the active side clock decreases");
    dongHo.capNhatDongHo(400.0f);
    const float xanhSauHetGio = dongHo.thoiGianXanh();
    dongHo.capNhatDongHo(10.0f);
    kiemTra(dongHo.ketQua() == KetQuaVan::XanhThang &&
        dongHo.thoiGianXanh() == xanhSauHetGio,
        "Timeout ends the game and stops both clocks");

    BanCo banChoMay;
    const auto nuocMay = MayTinh::chonNuocDi(banChoMay, Phe::Do);
    kiemTra(nuocMay.has_value() && banChoMay.coTheDi(nuocMay->tu.hang, nuocMay->tu.cot,
        nuocMay->den.hang, nuocMay->den.cot), "Computer chooses a move from the shared legal move list");

    BoDieuKhienVan chieuHet;
    chieuHet.banCo().xoaTatCa();
    chieuHet.banCo().themQuan(std::make_unique<Tuong>(Phe::Do, 9, 4));
    chieuHet.banCo().themQuan(std::make_unique<Tuong>(Phe::Xanh, 0, 4));
    chieuHet.banCo().themQuan(std::make_unique<Xe>(Phe::Do, 1, 3));
    chieuHet.banCo().themQuan(std::make_unique<Xe>(Phe::Do, 1, 5));
    chieuHet.banCo().themQuan(std::make_unique<Xe>(Phe::Do, 2, 4));
    kiemTra(chieuHet.thucHienNuocDi({ 2, 4 }, { 1, 4 }) &&
        chieuHet.ketQua() == KetQuaVan::DoThang && chieuHet.thongBao() == "Checkmate",
        "Checkmate is distinct from an ordinary check");

    BoDieuKhienVan hetNuoc;
    hetNuoc.banCo().xoaTatCa();
    hetNuoc.banCo().themQuan(std::make_unique<Tuong>(Phe::Do, 9, 4));
    hetNuoc.banCo().themQuan(std::make_unique<Tuong>(Phe::Xanh, 0, 4));
    hetNuoc.banCo().themQuan(std::make_unique<Tot>(Phe::Do, 5, 4));
    hetNuoc.banCo().themQuan(std::make_unique<Tot>(Phe::Do, 6, 0));
    hetNuoc.banCo().themQuan(std::make_unique<Xe>(Phe::Do, 1, 3));
    hetNuoc.banCo().themQuan(std::make_unique<Xe>(Phe::Do, 1, 5));
    hetNuoc.banCo().themQuan(std::make_unique<Ma>(Phe::Do, 3, 3));
    kiemTra(hetNuoc.thucHienNuocDi({ 6, 0 }, { 5, 0 }) &&
        hetNuoc.ketQua() == KetQuaVan::DoThang && hetNuoc.thongBao() == "No legal moves",
        "Side with no legal move loses without being labeled checkmate");

    const std::filesystem::path tepLuu = std::filesystem::temp_directory_path() / "xianxia-xiangqi-test.save";
    BoDieuKhienVan truocKhiLuu(CheDoChoi::DauMay, CauHinhCo::TieuChuan);
    truocKhiLuu.datTenNguoiChoi("Trang", "Máy");
    truocKhiLuu.banCo().xoaTatCa();
    truocKhiLuu.banCo().themQuan(std::make_unique<Tuong>(Phe::Do, 9, 4));
    truocKhiLuu.banCo().themQuan(std::make_unique<Tuong>(Phe::Xanh, 0, 4));
    truocKhiLuu.banCo().themQuan(std::make_unique<Tot>(Phe::Do, 5, 4));
    truocKhiLuu.banCo().themQuan(std::make_unique<Xe>(Phe::Do, 5, 0));
    truocKhiLuu.banCo().themQuan(std::make_unique<Tot>(Phe::Xanh, 5, 3));
    kiemTra(truocKhiLuu.thucHienNuocDi({ 5, 0 }, { 5, 3 }) &&
        truocKhiLuu.lichSu().back().quanBiAn == "Soldier",
        "Save fixture contains a real capture");
    truocKhiLuu.capNhatDongHo(2.25f);
    std::string loiLuu;
    kiemTra(truocKhiLuu.luu(tepLuu.string(), loiLuu), "Game state saves to a real file");
    BoDieuKhienVan sauKhiTai;
    kiemTra(sauKhiTai.tai(tepLuu.string(), loiLuu) &&
        sauKhiTai.cheDo() == CheDoChoi::DauMay && sauKhiTai.luot() == Phe::Xanh &&
        sauKhiTai.lichSu().size() == 1 && sauKhiTai.banCo().quanTai(5, 3) != nullptr &&
        !sauKhiTai.lichSu().front().quanBiAn.empty() &&
        sauKhiTai.tenDo() == "Trang" && sauKhiTai.tenXanh() == "Máy" &&
        std::abs(sauKhiTai.thoiGianXanh() - 297.75f) < 0.01f,
        "Load restores board, turn, mode, clocks, names, and history");

    {
        std::ofstream hong(tepLuu, std::ios::trunc);
        hong << "not a save";
    }
    const std::size_t soQuanAnToan = sauKhiTai.banCo().cacQuan().size();
    const Phe luotAnToan = sauKhiTai.luot();
    kiemTra(!sauKhiTai.tai(tepLuu.string(), loiLuu) &&
        sauKhiTai.banCo().cacQuan().size() == soQuanAnToan && sauKhiTai.luot() == luotAnToan,
        "Corrupted save reports failure without changing the current game");
    std::error_code ec;
    std::filesystem::remove(tepLuu, ec);

    const std::filesystem::path tepCaiDat = std::filesystem::temp_directory_path() / "xianxia-xiangqi-settings-test.cfg";
    CaiDatGame caiDatGhi;
    caiDatGhi.ngonNgu = NgonNgu::English;
    caiDatGhi.amLuongNhac = 0.0f;
    caiDatGhi.amLuongHieuUng = 1.0f;
    caiDatGhi.batNhac = false;
    caiDatGhi.batHieuUng = true;
    CaiDatGame caiDatDoc;
    kiemTra(caiDatGhi.luu(tepCaiDat) && caiDatDoc.tai(tepCaiDat) &&
        caiDatDoc.ngonNgu == NgonNgu::English && caiDatDoc.amLuongNhac == 0.0f &&
        caiDatDoc.amLuongHieuUng == 1.0f && !caiDatDoc.batNhac && caiDatDoc.batHieuUng,
        "Settings persist language, 0/100 percent volumes, and channel toggles");
    std::filesystem::remove(tepCaiDat, ec);

    std::cout << (soLoi == 0 ? "All rule tests passed.\n" : "Rule tests failed.\n");
    return soLoi == 0 ? 0 : 1;
}
