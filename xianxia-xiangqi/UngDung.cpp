#include "UngDung.h"

#include "AmThanhGame.h"
#include "BoCucVanDau.h"
#include "DuongDanTaiNguyen.h"
#include "HopThoai.h"
#include "LuuTruGame.h"
#include "ManHinhCaiDat.h"
#include "ManHinhDangTai.h"
#include "ManHinhGioiThieu.h"
#include "ManHinhHuongDan.h"
#include "ManHinhKetQua.h"
#include "ManHinhMenu.h"
#include "ManHinhVanDau.h"
#include "MayTinh.h"
#include "QuanCo.h"
#include "TaiNguyenGame.h"
#include "UiDungChung.h"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <ctime>
#include <cstring>
#include <filesystem>
#include <future>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace
{
std::string tenVanMacDinh(const BoDieuKhienVan& van)
{
    const std::time_t luc = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
    std::tm gio{};
    localtime_s(&gio, &luc);
    std::ostringstream ten;
    ten << van.tenDo() << " vs " << van.tenXanh() << ' ' << std::put_time(&gio, "%d-%m %H:%M");
    return ten.str();
}

std::string noiDungDeNghiHoa(const BanDich& d, const std::string& tenNguoiDeNghi)
{
    char vanBan[256]{};
    std::snprintf(vanBan, sizeof(vanBan), d.lay(KhoaChu::DeNghiHoaTu), tenNguoiDeNghi.c_str());
    return vanBan;
}
}

TuyChonUngDung phanTichTuyChon(int argc, char** argv)
{
    TuyChonUngDung kq;
    if (argc <= 1) return kq;
    const char* lenh = argv[1];
    if (std::strcmp(lenh, "--test") == 0) kq.cheDo = CheDoChay::KiemThuLuat;
    else if (std::strcmp(lenh, "--ui-test") == 0) kq.cheDo = CheDoChay::KiemThuGiaoDien;
    else if (std::strcmp(lenh, "--visual-test") == 0) kq.anhKiemThu = AnhKiemThu::VanDau;
    else if (std::strcmp(lenh, "--visual-test-en") == 0) { kq.anhKiemThu = AnhKiemThu::VanDau; kq.tiengAnh = true; }
    else if (std::strcmp(lenh, "--narrow-visual-test") == 0) { kq.anhKiemThu = AnhKiemThu::VanDau; kq.rongCuaSo = 420; kq.caoCuaSo = 800; }
    else if (std::strcmp(lenh, "--mode-narrow-test") == 0) { kq.anhKiemThu = AnhKiemThu::ChonVan; kq.rongCuaSo = 420; kq.caoCuaSo = 800; }
    else if (std::strcmp(lenh, "--save-browser-test") == 0) kq.anhKiemThu = AnhKiemThu::ChonVanLuu;
    else if (std::strcmp(lenh, "--moves-test") == 0) kq.anhKiemThu = AnhKiemThu::GoiYNuocDi;
    else if (std::strcmp(lenh, "--menu-test") == 0) kq.anhKiemThu = AnhKiemThu::Menu;
    else if (std::strcmp(lenh, "--menu-ultranarrow-test") == 0) { kq.anhKiemThu = AnhKiemThu::Menu; kq.rongCuaSo = 213; kq.caoCuaSo = 800; }
    else if (std::strcmp(lenh, "--menu-test-en") == 0) { kq.anhKiemThu = AnhKiemThu::Menu; kq.tiengAnh = true; }
    else if (std::strcmp(lenh, "--result-test") == 0) kq.anhKiemThu = AnhKiemThu::KetQua;
    else if (std::strcmp(lenh, "--result-test-en") == 0) { kq.anhKiemThu = AnhKiemThu::KetQua; kq.tiengAnh = true; }
    else if (std::strcmp(lenh, "--settings-test") == 0) kq.anhKiemThu = AnhKiemThu::CaiDat;
    else if (std::strcmp(lenh, "--settings-test-en") == 0) { kq.anhKiemThu = AnhKiemThu::CaiDat; kq.tiengAnh = true; }
    else if (std::strcmp(lenh, "--guide-test") == 0) kq.anhKiemThu = AnhKiemThu::HuongDan;
    else if (std::strcmp(lenh, "--guide-test-en") == 0) { kq.anhKiemThu = AnhKiemThu::HuongDan; kq.tiengAnh = true; }
    else if (std::strcmp(lenh, "--guide-compact-test") == 0) { kq.anhKiemThu = AnhKiemThu::HuongDan; kq.rongCuaSo = 1082; kq.caoCuaSo = 523; }
    else if (std::strcmp(lenh, "--guide-pieces-test") == 0) { kq.anhKiemThu = AnhKiemThu::HuongDan; kq.trangHuongDan = 1; }
    else if (std::strcmp(lenh, "--guide-end-test") == 0) { kq.anhKiemThu = AnhKiemThu::HuongDan; kq.trangHuongDan = 2; }
    else if (std::strcmp(lenh, "--guide-controls-test") == 0) { kq.anhKiemThu = AnhKiemThu::HuongDan; kq.trangHuongDan = 3; }
    return kq;
}

UngDung::UngDung(TuyChonUngDung tuyChon) : tuyChon_(tuyChon) {}

std::filesystem::path UngDung::duongDanAnhKiemThu(const char* tenTep) const
{
    std::filesystem::path thuMuc = DuongDanTaiNguyen::layThuMucTaiNguyen() /
        "work" / "shots" / "c1" / "m3";
    std::error_code loi;
    std::filesystem::create_directories(thuMuc, loi);
    const std::filesystem::path tep = thuMuc / tenTep;
    const auto tuongDoi = std::filesystem::relative(tep, std::filesystem::current_path(), loi);
    return loi ? tep.filename() : tuongDoi;
}

void UngDung::chupAnhDangTai(Font fontTieuDe, Font fontNoiDung, const Texture2D* nen, float tienDo) const
{
    for (int i = 0; i < 3; ++i)
    {
        BeginDrawing();
        ClearBackground(BLACK);
        ManHinhDangTai::ve(fontTieuDe, fontNoiDung, banDich_, nen, tienDo);
        EndDrawing();
    }
    const std::string tep = duongDanAnhKiemThu("loading-smoke-vi.png").string();
    TakeScreenshot(tep.c_str());
}

const char* UngDung::tenAnhKiemThu() const
{
    switch (tuyChon_.anhKiemThu)
    {
    case AnhKiemThu::ChonVan: return "mode-narrow-smoke-vi.png";
    case AnhKiemThu::ChonVanLuu: return "save-browser-smoke-vi.png";
    case AnhKiemThu::GoiYNuocDi: return "moves-smoke-vi.png";
    case AnhKiemThu::HuongDan:
        if (tuyChon_.rongCuaSo > 0) return "guide-compact-smoke-vi.png";
        if (tuyChon_.trangHuongDan == 1) return "guide-pieces-smoke-vi.png";
        if (tuyChon_.trangHuongDan == 2) return "guide-end-smoke-vi.png";
        if (tuyChon_.trangHuongDan == 3) return "guide-controls-smoke-vi.png";
        return tuyChon_.tiengAnh ? "guide-smoke-en.png" : "guide-smoke-vi.png";
    case AnhKiemThu::CaiDat: return tuyChon_.tiengAnh ? "settings-smoke-en.png" : "settings-smoke-vi.png";
    case AnhKiemThu::KetQua: return tuyChon_.tiengAnh ? "result-smoke-en.png" : "result-smoke-vi.png";
    case AnhKiemThu::Menu:
        return tuyChon_.rongCuaSo > 0 ? "menu-ultranarrow-smoke-vi.png" :
            (tuyChon_.tiengAnh ? "menu-smoke-en.png" : "menu-smoke-vi.png");
    case AnhKiemThu::VanDau:
        if (tuyChon_.rongCuaSo > 0) return "board-narrow-smoke-vi.png";
        return tuyChon_.tiengAnh ? "board-smoke-en.png" : "board-smoke-vi.png";
    case AnhKiemThu::Khong: break;
    }
    return "screenshot.png";
}

int UngDung::chay()
{
    const bool tuChupAnhKiemThu = tuyChon_.tuChupAnh();
    const bool kiemThuTiengAnh = tuyChon_.tiengAnh;
    const bool kiemThuMenu = tuyChon_.anhKiemThu == AnhKiemThu::Menu;
    const bool kiemThuKetQua = tuyChon_.anhKiemThu == AnhKiemThu::KetQua;
    const bool kiemThuCaiDat = tuyChon_.anhKiemThu == AnhKiemThu::CaiDat;
    const bool kiemThuHuongDan = tuyChon_.anhKiemThu == AnhKiemThu::HuongDan;
    const bool kiemThuChonVan = tuyChon_.anhKiemThu == AnhKiemThu::ChonVan;
    const bool kiemThuChonVanLuu = tuyChon_.anhKiemThu == AnhKiemThu::ChonVanLuu;
    const bool kiemThuGoiY = tuyChon_.anhKiemThu == AnhKiemThu::GoiYNuocDi;
    const int trangHuongDanKiemThu = tuyChon_.trangHuongDan;
    const int rongKiemThu = tuyChon_.rongCuaSo;
    const int caoKiemThu = tuyChon_.caoCuaSo;

    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_WINDOW_RESIZABLE);
    InitWindow(1280, 800, u8"Cờ Tướng");
    const int rongMucTieu = rongKiemThu > 0 ? rongKiemThu : 1280;
    const int caoMucTieu = caoKiemThu > 0 ? caoKiemThu : 800;
    // GLFW can briefly reuse the last test window size on Windows. Force the
    // requested dimensions so the loading frame is never drawn with stale bounds.
    SetWindowSize(rongMucTieu, caoMucTieu);
    SetExitKey(KEY_Q);
    SetTargetFPS(60);

    caiDat_.tai(LuuTruGame::tepCaiDat());
    if (tuChupAnhKiemThu)
    {
        caiDat_.ngonNgu = kiemThuTiengAnh ? NgonNgu::English : NgonNgu::TiengViet;
        caiDat_.amLuongNhac = 0.62f;
        caiDat_.amLuongHieuUng = 0.78f;
    }
    banDich_.datNgonNgu(caiDat_.ngonNgu);
    if (tenDoChon_.empty())
        tenDoChon_ = caiDat_.ngonNgu == NgonNgu::TiengViet ? "NGƯỜI CHƠI ĐỎ" : "RED PLAYER";
    if (tenXanhChon_.empty())
        tenXanhChon_ = caiDat_.ngonNgu == NgonNgu::TiengViet ? "NGƯỜI CHƠI XANH" : "TEAL PLAYER";
    if (tuChupAnhKiemThu && kiemThuChonVan)
    {
        manHinh_ = ManHinh::ChonVan;
    }
    else if (tuChupAnhKiemThu && kiemThuChonVanLuu)
    {
        manHinh_ = ManHinh::ChonVanLuu;
    }
    else if (tuChupAnhKiemThu && kiemThuHuongDan)
    {
        manHinhTruocHuongDan_ = ManHinh::MenuChinh;
        manHinh_ = ManHinh::HuongDan;
    }
    else if (tuChupAnhKiemThu && kiemThuCaiDat)
    {
        manHinhTruocCaiDat_ = ManHinh::MenuChinh;
        manHinh_ = ManHinh::CaiDat;
    }
    else if (tuChupAnhKiemThu && kiemThuKetQua)
    {
        van_.batDauMoi(CheDoChoi::HaiNguoi, CauHinhCo::TieuChuan);
        van_.capNhatDongHo(301.0f);
        manHinh_ = ManHinh::KetQua;
    }
    else if (tuChupAnhKiemThu && !kiemThuMenu && !kiemThuChonVan && !kiemThuChonVanLuu)
    {
        van_.batDauMoi(CheDoChoi::HaiNguoi, CauHinhCo::TieuChuan);
        van_.thucHienNuocDi({ 6, 0 }, { 5, 0 });
        van_.thucHienNuocDi({ 3, 0 }, { 4, 0 });
        van_.thucHienNuocDi({ 5, 0 }, { 4, 0 });
        std::string loiKiemThu;
        if (van_.luu(LuuTruGame::tepLuuTuongThichCu().string(), loiKiemThu))
            van_.tai(LuuTruGame::tepLuuTuongThichCu().string(), loiKiemThu);
        soNuocDaPhat_ = van_.lichSu().size();
        if (kiemThuGoiY)
        {
            van_.datConTro({ 3, 2 });
            van_.xacNhan();
        }
        manHinh_ = ManHinh::TrongVan;
    }

    TaiNguyenGame taiNguyen;
    taiNguyen.taiPhongChu();
    const Font fontTieuDe = taiNguyen.fontTieuDe();
    const Font font = taiNguyen.fontNoiDung();
    const Font fontQuan = taiNguyen.fontQuanCo();
    auto veDangTai = [this, fontTieuDe, font](const Texture2D* nen, float tienDo)
    {
        BeginDrawing();
        ClearBackground(BLACK);
        ManHinhDangTai::ve(fontTieuDe, font, banDich_, nen, tienDo);
        EndDrawing();
    };
    veDangTai(nullptr, 0.0f);
    const double batDauDangTai = GetTime();
    bool boQuaDangTai = false;
    const bool coThuMucTaiNguyen = taiNguyen.batDauTai();
    bool daChupDangTai = false;
    while (coThuMucTaiNguyen && !taiNguyen.daTaiXong())
    {
        taiNguyen.taiBuocTiepTheo();
        if (GetKeyPressed() != 0 || IsMouseButtonPressed(MOUSE_BUTTON_LEFT) ||
            IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) boQuaDangTai = true;
        const Texture2D& canhTai = taiNguyen.canhMenu();
        const Texture2D* nenTai = canhTai.id != 0 ? &canhTai : nullptr;
        veDangTai(nenTai, taiNguyen.tienDoTai());
        if (tuChupAnhKiemThu && kiemThuMenu && !daChupDangTai && nenTai)
        {
            chupAnhDangTai(fontTieuDe, font, nenTai, taiNguyen.tienDoTai());
            daChupDangTai = true;
        }
    }
    while (coThuMucTaiNguyen && !boQuaDangTai && !WindowShouldClose() &&
        GetTime() - batDauDangTai < 1.2)
    {
        const Texture2D& canhTai = taiNguyen.canhMenu();
        veDangTai(canhTai.id != 0 ? &canhTai : nullptr, 1.0f);
        if (GetKeyPressed() != 0 || IsMouseButtonPressed(MOUSE_BUTTON_LEFT) ||
            IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) boQuaDangTai = true;
    }
    const bool coTaiNguyen = taiNguyen.sanSang();
    if (!coThuMucTaiNguyen) veDangTai(nullptr, 0.0f);
    ManHinhMenuUi menuUi(taiNguyen);
    ManHinhGioiThieu gioiThieuUi(taiNguyen);
    ManHinhVanDau vanDauUi(taiNguyen);
    vanDauUi.datSkinBanCo(caiDat_.skin, caiDat_.latBanCo);
    ManHinhKetQua ketQuaUi(taiNguyen);
    ManHinhCaiDat caiDatUi(taiNguyen);
    ManHinhHuongDan huongDanUi(taiNguyen);
    caiDatUi.dongBo(caiDat_);
    huongDanUi.mo();
    if (tuChupAnhKiemThu && kiemThuHuongDan) huongDanUi.datTrang(trangHuongDanKiemThu);
    if (tuChupAnhKiemThu && !kiemThuMenu && !kiemThuChonVan && !kiemThuChonVanLuu && !kiemThuKetQua &&
        !kiemThuCaiDat && !kiemThuHuongDan && !vanDauUi.tuKiemTraPicking())
    {
        TraceLog(LOG_ERROR, "Board picking self-check failed at a corner or river intersection.");
        taiNguyen.giaiPhong();
        CloseWindow();
        return 3;
    }
    AmThanhGame amThanh;
    amThanh.khoiTao();
    amThanh.datAmLuongNhac(caiDat_.amLuongNhac, caiDat_.batNhac);
    amThanh.datAmLuongHieuUng(caiDat_.amLuongHieuUng, caiDat_.batHieuUng);
    if (tuChupAnhKiemThu && kiemThuGoiY)
    {
        const Vector2 diem = BoCucVanDau::tamO(
            BoCucVanDau::vungBanCo(GetScreenWidth(), GetScreenHeight()), { 3, 2 });
        SetMousePosition(static_cast<int>(diem.x), static_cast<int>(diem.y));
    }

    auto thongBaoTam = [this](const char* text)
    {
        thongBaoUi_ = text;
        hetHanThongBao_ = GetTime() + 3.5;
    };
    auto apDungCaiDat = [this, &amThanh, &vanDauUi]()
    {
        banDich_.datNgonNgu(caiDat_.ngonNgu);
        amThanh.datAmLuongNhac(caiDat_.amLuongNhac, caiDat_.batNhac);
        amThanh.datAmLuongHieuUng(caiDat_.amLuongHieuUng, caiDat_.batHieuUng);
        vanDauUi.datSkinBanCo(caiDat_.skin, caiDat_.latBanCo);
    };

    std::vector<ThongTinVanLuu> mucVanLuu;
    int mucVanLuuChon = 0;
    bool coVanLuu = !LuuTruGame::docDanhSachVanLuu().empty();
    auto lamMoiDanhSachLuu = [&mucVanLuu, &mucVanLuuChon, &coVanLuu]()
    {
        mucVanLuu = LuuTruGame::docDanhSachVanLuu();
        coVanLuu = !mucVanLuu.empty();
        mucVanLuuChon = std::clamp(mucVanLuuChon, 0, std::max(0, static_cast<int>(mucVanLuu.size()) - 1));
    };
    auto taiVan = [this, &thongBaoTam](const std::filesystem::path& tep)
    {
        std::string loi;
        if (van_.tai(tep.string(), loi))
        {
            ++theHeVan_;
            soNuocDaPhat_ = van_.lichSu().size();
            manHinh_ = van_.daKetThuc() ? ManHinh::KetQua : ManHinh::TrongVan;
            hienLichSu_ = false;
        }
        else thongBaoTam(banDich_.lay(KhoaChu::KhongTheTai));
    };
    enum class LoaiHopThoai { Khong, XacNhanThoatVan, NhapTenLuu, DeNghiHoa };
    LoaiHopThoai loaiHopThoai = LoaiHopThoai::Khong;
    int mucHopThoai = 0;
    std::string tenVanDangNhap;
    bool dangChonTenVanMacDinh = false;
    std::string noiDungHopThoai;
    bool thoatSauKhiLuu = false;
    int theHeThongBaoDaXuLy = van_.thongBaoVan().theHe;
    bool daPhatAmKetQua = false;

    auto luuVanVoiTen = [this, &thongBaoTam, &coVanLuu](const std::string& tenVan)
    {
        std::string loi;
        const std::filesystem::path tep = LuuTruGame::taoTepVanLuuMoi();
        const bool daLuu = van_.luu(tep.string(), tenVan, loi);
        if (daLuu) coVanLuu = true;
        thongBaoTam(banDich_.lay(daLuu ? KhoaChu::DaLuu : KhoaChu::LoiLuu));
        return daLuu;
    };
    auto moNhapTenLuu = [this, &loaiHopThoai, &tenVanDangNhap,
        &dangChonTenVanMacDinh, &thoatSauKhiLuu](bool thoatSau)
    {
        tenVanDangNhap = tenVanMacDinh(van_);
        dangChonTenVanMacDinh = true;
        thoatSauKhiLuu = thoatSau;
        loaiHopThoai = LoaiHopThoai::NhapTenLuu;
    };
    auto kichHoatMenu = [this, &lamMoiDanhSachLuu]()
    {
        switch (static_cast<MucMenuChinh>(mucChon_))
        {
        case MucMenuChinh::VanMoi: manHinh_ = ManHinh::ChonVan; mucChon_ = 0; break;
        case MucMenuChinh::TaiVan: lamMoiDanhSachLuu(); manHinh_ = ManHinh::ChonVanLuu; mucChon_ = 0; break;
        case MucMenuChinh::HuongDan: manHinhTruocHuongDan_ = ManHinh::MenuChinh; manHinh_ = ManHinh::HuongDan; mucChon_ = 0; break;
        case MucMenuChinh::CaiDat: manHinhTruocCaiDat_ = ManHinh::MenuChinh; manHinh_ = ManHinh::CaiDat; mucChon_ = 0; break;
        case MucMenuChinh::GioiThieu: manHinh_ = ManHinh::GioiThieu; mucChon_ = 0; break;
        case MucMenuChinh::Thoat: thoat_ = true; break;
        case MucMenuChinh::SoLuong: break;
        }
    };
    auto kichHoatChonVan = [this, &daPhatAmKetQua, &theHeThongBaoDaXuLy]()
    {
        if (mucChon_ == 0)
            cheDoChon_ = cheDoChon_ == CheDoChoi::HaiNguoi ? CheDoChoi::DauMay : CheDoChoi::HaiNguoi;
        else if (mucChon_ == 1)
            cauHinhChon_ = cauHinhChon_ == CauHinhCo::TieuChuan ? CauHinhCo::ChapXeDo : CauHinhCo::TieuChuan;
        else if (mucChon_ == 2)
        {
            van_.batDauMoi(cheDoChon_, cauHinhChon_);
            van_.datThoiGianMoiBen(caiDat_.giayMoiBen);
            van_.datTenNguoiChoi(tenDoChon_, cheDoChon_ == CheDoChoi::DauMay ?
                (banDich_.ngonNgu() == NgonNgu::TiengViet ? "MÁY" : "COMPUTER") : tenXanhChon_);
            ++theHeVan_;
            theHeThongBaoDaXuLy = van_.thongBaoVan().theHe;
            daPhatAmKetQua = false;
            soNuocDaPhat_ = 0;
            hienLichSu_ = false;
            manHinh_ = ManHinh::TrongVan;
        }
        else { manHinh_ = ManHinh::MenuChinh; mucChon_ = 0; }
    };
    auto choiLai = [this, &daPhatAmKetQua, &theHeThongBaoDaXuLy]()
    {
        const CheDoChoi cheDo = van_.cheDo();
        const CauHinhCo cauHinh = van_.cauHinh();
        const std::string tenDo = van_.tenDo();
        const std::string tenXanh = van_.tenXanh();
        if (cheDo == CheDoChoi::TheCo)
        {
            manHinh_ = ManHinh::MenuChinh;
            return;
        }
        van_.batDauMoi(cheDo, cauHinh);
        van_.datThoiGianMoiBen(caiDat_.giayMoiBen);
        van_.datTenNguoiChoi(tenDo, tenXanh);
        ++theHeVan_;
        theHeThongBaoDaXuLy = van_.thongBaoVan().theHe;
        daPhatAmKetQua = false;
        soNuocDaPhat_ = 0;
        hienLichSu_ = false;
        manHinh_ = ManHinh::TrongVan;
    };

    if (tuChupAnhKiemThu && kiemThuChonVanLuu) lamMoiDanhSachLuu();

    int soKhungHinh = 0;
    while (!thoat_ && !WindowShouldClose())
    {
        amThanh.capNhat();
        bool daPhatBamNut = false;
        auto phatBamNut = [&amThanh, &daPhatBamNut]()
        {
            if (daPhatBamNut) return;
            amThanh.phatBamNut();
            daPhatBamNut = true;
        };
        if (loaiHopThoai == LoaiHopThoai::NhapTenLuu &&
            (IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL)) && IsKeyPressed(KEY_A))
        {
            tenVanDangNhap.clear();
            dangChonTenVanMacDinh = false;
        }
        if (loaiHopThoai == LoaiHopThoai::NhapTenLuu && IsKeyPressed(KEY_DELETE))
        {
            tenVanDangNhap.clear();
            dangChonTenVanMacDinh = false;
        }
        if (loaiHopThoai == LoaiHopThoai::NhapTenLuu && dangChonTenVanMacDinh)
        {
            const int codepointDau = GetCharPressed();
            if (codepointDau >= 32)
            {
                tenVanDangNhap.clear();
                int codepoint = codepointDau;
                while (codepoint > 0)
                {
                    if (codepoint >= 32 && GetCodepointCount(tenVanDangNhap.c_str()) < 32)
                    {
                        int soByte = 0;
                        const char* utf8 = CodepointToUTF8(codepoint, &soByte);
                        if (utf8 && soByte > 0) tenVanDangNhap.append(utf8, soByte);
                    }
                    codepoint = GetCharPressed();
                }
                dangChonTenVanMacDinh = false;
            }
            else if (IsKeyPressed(KEY_BACKSPACE))
            {
                tenVanDangNhap.clear();
                dangChonTenVanMacDinh = false;
            }
        }
        if (loaiHopThoai != LoaiHopThoai::Khong)
        {
            // The dialog owns keyboard input until it resolves during drawing.
        }
        else if (manHinh_ == ManHinh::MenuChinh)
        {
            const int soMuc = static_cast<int>(MucMenuChinh::SoLuong);
            if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) mucChon_ = (mucChon_ + soMuc - 1) % soMuc;
            if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) mucChon_ = (mucChon_ + 1) % soMuc;
            if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) { phatBamNut(); kichHoatMenu(); }
        }
        else if (manHinh_ == ManHinh::ChonVanLuu)
        {
            if (!mucVanLuu.empty())
            {
                if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W))
                    mucVanLuuChon = (mucVanLuuChon + static_cast<int>(mucVanLuu.size()) - 1) % static_cast<int>(mucVanLuu.size());
                if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S))
                    mucVanLuuChon = (mucVanLuuChon + 1) % static_cast<int>(mucVanLuu.size());
                if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER))
                { phatBamNut(); taiVan(mucVanLuu[mucVanLuuChon].tep); }
            }
            if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_BACKSPACE))
            { phatBamNut(); manHinh_ = ManHinh::MenuChinh; mucChon_ = 1; }
        }
        else if (manHinh_ == ManHinh::ChonVan)
        {
            if (oNhapTen_ < 0)
            {
                if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) mucChon_ = (mucChon_ + 3) % 4;
                if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) mucChon_ = (mucChon_ + 1) % 4;
                if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) { phatBamNut(); kichHoatChonVan(); }
                if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_BACKSPACE))
                { phatBamNut(); manHinh_ = ManHinh::MenuChinh; mucChon_ = 0; }
            }
        }
        else if (manHinh_ == ManHinh::TrongVan)
        {
            van_.capNhatDongHo(GetFrameTime());
            if (IsKeyPressed(KEY_F2))
            { phatBamNut(); manHinhTruocCaiDat_ = ManHinh::TrongVan; manHinh_ = ManHinh::CaiDat; caiDatUi.dongBo(caiDat_); mucChon_ = 0; }
            if (IsKeyPressed(KEY_F1))
            { phatBamNut(); manHinhTruocHuongDan_ = ManHinh::TrongVan; manHinh_ = ManHinh::HuongDan; huongDanUi.mo(); mucChon_ = 0; }
            if (IsKeyPressed(KEY_F5))
            { phatBamNut(); moNhapTenLuu(false); }
            if (IsKeyPressed(KEY_H)) { phatBamNut(); hienLichSu_ = !hienLichSu_; }
            if (!vanDauUi.dangMoModal() && IsKeyPressed(KEY_R)) { phatBamNut(); vanDauUi.moXacNhanXinThua(); }
            if (!vanDauUi.dangMoModal() && IsKeyPressed(KEY_O)) { phatBamNut(); vanDauUi.moXacNhanCauHoa(); }
            if (!vanDauUi.dangMoModal() && IsKeyPressed(KEY_U))
            {
                phatBamNut();
                ++theHeVan_;
                if (van_.hoanNuoc()) { soNuocDaPhat_ = van_.lichSu().size(); thongBaoTam(banDich_.lay(KhoaChu::DaHoan)); }
                else thongBaoTam(banDich_.lay(KhoaChu::KhongTheHoan));
            }
            if (!vanDauUi.dangMoModal() && IsKeyPressed(KEY_Y))
            {
                phatBamNut();
                ++theHeVan_;
                if (van_.lamLai()) soNuocDaPhat_ = van_.lichSu().size();
            }
            if (!vanDauUi.dangMoModal() && IsKeyPressed(KEY_G) && !van_.denLuotMay())
            {
                phatBamNut();
                if (const auto goiY = MayTinh::goiYNuoc(van_.banCo(), van_.luot()))
                {
                    van_.datConTro(goiY->tu);
                    van_.xacNhan();
                    van_.datConTro(goiY->den);
                }
            }

            if (!van_.denLuotMay() && !vanDauUi.dangMoModal())
            {
                if (IsKeyPressed(KEY_W)) van_.diChuyenConTro(-1, 0);
                if (IsKeyPressed(KEY_S)) van_.diChuyenConTro(1, 0);
                if (IsKeyPressed(KEY_A)) van_.diChuyenConTro(0, -1);
                if (IsKeyPressed(KEY_D)) van_.diChuyenConTro(0, 1);
                if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) van_.xacNhan();
                if (IsKeyPressed(KEY_ESCAPE))
                {
                    phatBamNut();
                    if (van_.dangChon()) van_.boChon();
                    else
                    {
                        loaiHopThoai = LoaiHopThoai::XacNhanThoatVan;
                        mucHopThoai = 2;
                    }
                }
                ViTri oChuot{};
                if (vanDauUi.oDuoiChuot(GetMousePosition(), oChuot) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
                {
                    van_.datConTro(oChuot);
                    van_.xacNhan();
                }
            }

            if (van_.denLuotMay() && !mayDangTinh_)
            {
                BanCo banSao = van_.banCo();
                const Phe pheMay = van_.luot();
                const int theHe = theHeVan_;
                const MucDoMay mucDo = caiDat_.mucDoMay;
                nuocMay_ = std::async(std::launch::async, [ban = std::move(banSao), pheMay, theHe, mucDo]() mutable
                    { return KetQuaMay{ theHe, MayTinh::chonNuocDi(std::move(ban), pheMay, mucDo) }; });
                mayDangTinh_ = true;
            }
            if (mayDangTinh_ && nuocMay_.wait_for(std::chrono::seconds(0)) == std::future_status::ready)
            {
                const auto ketQuaMay = nuocMay_.get();
                mayDangTinh_ = false;
                if (ketQuaMay.theHe == theHeVan_ && ketQuaMay.nuoc)
                    van_.thucHienNuocDi(ketQuaMay.nuoc->tu, ketQuaMay.nuoc->den);
            }
            if (van_.lichSu().size() > soNuocDaPhat_)
            {
                if (van_.thongBaoVan().loai == LoaiThongBao::AnQuan) amThanh.phatAnQuan();
                else if (van_.thongBaoVan().loai == LoaiThongBao::Chieu) amThanh.phatChieu();
                else amThanh.phatDatQuan();
                soNuocDaPhat_ = van_.lichSu().size();
            }
            if (van_.thongBaoVan().theHe != theHeThongBaoDaXuLy)
                theHeThongBaoDaXuLy = van_.thongBaoVan().theHe;
            if (van_.daKetThuc())
            {
                if (!daPhatAmKetQua)
                {
                    if (van_.ketQua() == KetQuaVan::Hoa) amThanh.phatHoa();
                    else amThanh.phatThang();
                    daPhatAmKetQua = true;
                }
                manHinh_ = ManHinh::KetQua;
                mucChon_ = 0;
            }
        }
        else if (manHinh_ == ManHinh::KetQua)
        {
            if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W) || IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) mucChon_ = 1 - mucChon_;
            if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER))
            {
                phatBamNut();
                if (mucChon_ == 0) choiLai();
                else manHinh_ = ManHinh::MenuChinh;
                mucChon_ = 0;
            }
        }

        BeginDrawing();
        ClearBackground(Color{ 18, 18, 21, 255 });

        if (manHinh_ == ManHinh::TrongVan || manHinh_ == ManHinh::KetQua)
        {
            if (coTaiNguyen)
            {
                const bool dangMoLopPhuTruoc = vanDauUi.dangMoModal();
                const bool bamGoiYNuocDi = !dangMoLopPhuTruoc &&
                    IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
                    CheckCollisionPointRec(GetMousePosition(),
                        BoCucVanDau::nutGoiYNuocDi(GetScreenWidth(), GetScreenHeight()));
                const auto tuongTac = vanDauUi.ve(van_, font, fontQuan, banDich_, hienLichSu_);
                if (tuongTac.luuVan || tuongTac.doiLichSu || tuongTac.moHuongDan ||
                    tuongTac.moCaiDat || tuongTac.hoanNuoc || tuongTac.xinThua ||
                    tuongTac.chapNhanHoa || tuongTac.veMenu || bamGoiYNuocDi ||
                    dangMoLopPhuTruoc != vanDauUi.dangMoModal()) phatBamNut();
                const bool khoaBoiHopThoai = loaiHopThoai != LoaiHopThoai::Khong;
                if (!khoaBoiHopThoai && manHinh_ == ManHinh::TrongVan && tuongTac.luuVan)
                    moNhapTenLuu(false);
                if (!khoaBoiHopThoai && manHinh_ == ManHinh::TrongVan && tuongTac.doiLichSu) hienLichSu_ = !hienLichSu_;
                if (!khoaBoiHopThoai && manHinh_ == ManHinh::TrongVan && tuongTac.moHuongDan)
                { manHinhTruocHuongDan_ = ManHinh::TrongVan; manHinh_ = ManHinh::HuongDan; huongDanUi.mo(); }
                if (!khoaBoiHopThoai && manHinh_ == ManHinh::TrongVan && tuongTac.moCaiDat)
                { manHinhTruocCaiDat_ = ManHinh::TrongVan; manHinh_ = ManHinh::CaiDat; caiDatUi.dongBo(caiDat_); }
                if (!khoaBoiHopThoai && manHinh_ == ManHinh::TrongVan && tuongTac.veMenu)
                {
                    mucHopThoai = 2;
                    loaiHopThoai = LoaiHopThoai::XacNhanThoatVan;
                }
                if (!khoaBoiHopThoai && manHinh_ == ManHinh::TrongVan && tuongTac.hoanNuoc)
                {
                    ++theHeVan_;
                    if (van_.hoanNuoc()) { soNuocDaPhat_ = van_.lichSu().size(); thongBaoTam(banDich_.lay(KhoaChu::DaHoan)); }
                    else thongBaoTam(banDich_.lay(KhoaChu::KhongTheHoan));
                }
                if (!khoaBoiHopThoai && manHinh_ == ManHinh::TrongVan && tuongTac.xinThua)
                { ++theHeVan_; van_.xinThua(); }
                if (!khoaBoiHopThoai && manHinh_ == ManHinh::TrongVan && tuongTac.chapNhanHoa)
                {
                    ++theHeVan_;
                    const Phe pheDeNghi = van_.luot();
                    van_.deNghiHoa(pheDeNghi);
                    if (van_.cheDo() == CheDoChoi::DauMay)
                    {
                        van_.tuChoiHoa();
                        thongBaoTam(banDich_.lay(KhoaChu::TuChoi));
                    }
                    else
                    {
                        const std::string& tenDeNghi = pheDeNghi == Phe::Do ? van_.tenDo() : van_.tenXanh();
                        const std::string& tenNguoiKhac = pheDeNghi == Phe::Do ? van_.tenXanh() : van_.tenDo();
                        noiDungHopThoai = tenNguoiKhac + ": " + noiDungDeNghiHoa(banDich_, tenDeNghi);
                        mucHopThoai = 1;
                        loaiHopThoai = LoaiHopThoai::DeNghiHoa;
                    }
                }
            }
            else Ui::veChu(font, "MISSING LOCAL ASSET PACK", 390, 350, 34, RED);
        }

        if (coTaiNguyen && manHinh_ == ManHinh::MenuChinh)
        {
            if (const auto bam = menuUi.veMenuChinh(fontTieuDe, font, banDich_, mucChon_, coVanLuu))
            { phatBamNut(); mucChon_ = *bam; kichHoatMenu(); }
        }
        else if (coTaiNguyen && manHinh_ == ManHinh::ChonVanLuu)
        {
            if (const auto bam = menuUi.veChonVanLuu(fontTieuDe, font, banDich_, mucVanLuu, mucVanLuuChon))
            {
                phatBamNut();
                if (*bam < 0) { manHinh_ = ManHinh::MenuChinh; mucChon_ = 1; }
                else { mucVanLuuChon = *bam; taiVan(mucVanLuu[mucVanLuuChon].tep); }
            }
        }
        else if (coTaiNguyen && manHinh_ == ManHinh::ChonVan)
        {
            if (const auto bam = menuUi.veChonVan(fontTieuDe, font, banDich_, mucChon_, cheDoChon_, cauHinhChon_,
                tenDoChon_, tenXanhChon_, oNhapTen_))
            { phatBamNut(); oNhapTen_ = -1; mucChon_ = *bam; kichHoatChonVan(); }
        }
        else if (coTaiNguyen && manHinh_ == ManHinh::CaiDat)
        {
            const auto tt = caiDatUi.capNhatVaVe(font, banDich_, caiDat_);
            if (tt.daThayDoi && (!IsMouseButtonDown(MOUSE_BUTTON_LEFT) ||
                IsMouseButtonPressed(MOUSE_BUTTON_LEFT))) phatBamNut();
            if (tt.daThayDoi)
            {
                apDungCaiDat();
                if (!tuChupAnhKiemThu) caiDat_.luu(LuuTruGame::tepCaiDat());
            }
            if (tt.xemTruocHieuUng) amThanh.phatXemTruoc();
            if (tt.apDung) { phatBamNut(); caiDat_.luu(LuuTruGame::tepCaiDat()); thongBaoTam(banDich_.lay(KhoaChu::ApDung)); }
            if (tt.quayLai) { phatBamNut(); caiDat_.luu(LuuTruGame::tepCaiDat()); manHinh_ = manHinhTruocCaiDat_; }
        }
        else if (coTaiNguyen && manHinh_ == ManHinh::HuongDan)
        {
            if (huongDanUi.capNhatVaVe(font, banDich_).quayLai)
            { phatBamNut(); manHinh_ = manHinhTruocHuongDan_; }
        }
        else if (coTaiNguyen && manHinh_ == ManHinh::GioiThieu)
        {
            if (gioiThieuUi.ve(fontTieuDe, font, banDich_))
            { phatBamNut(); manHinh_ = ManHinh::MenuChinh; mucChon_ = 0; }
        }

        if (manHinh_ == ManHinh::KetQua)
        {
            if (const auto bam = ketQuaUi.ve(van_, font, banDich_, mucChon_))
            {
                phatBamNut();
                if (*bam == 0) choiLai();
                else manHinh_ = ManHinh::MenuChinh;
                mucChon_ = 0;
            }
        }

        if (loaiHopThoai == LoaiHopThoai::XacNhanThoatVan)
        {
            const std::vector<KhoaChu> nut{ KhoaChu::LuuVaThoat, KhoaChu::ThoatKhongLuu, KhoaChu::Huy };
            if (const auto chon = HopThoai::veXacNhan(fontTieuDe, font, banDich_,
                KhoaChu::XacNhanThoatVan, banDich_.lay(KhoaChu::XacNhanThoatVan), nut, mucHopThoai))
            {
                phatBamNut();
                if (*chon == 0) moNhapTenLuu(true);
                else if (*chon == 1)
                {
                    ++theHeVan_;
                    loaiHopThoai = LoaiHopThoai::Khong;
                    manHinh_ = ManHinh::MenuChinh;
                    mucChon_ = 0;
                }
                else loaiHopThoai = LoaiHopThoai::Khong;
            }
        }
        else if (loaiHopThoai == LoaiHopThoai::NhapTenLuu)
        {
            if (const auto xong = HopThoai::veNhapTen(fontTieuDe, font, banDich_,
                KhoaChu::DatTenVanLuu, tenVanDangNhap))
            {
                phatBamNut();
                const bool canThoat = thoatSauKhiLuu;
                const bool daLuu = *xong && luuVanVoiTen(tenVanDangNhap);
                loaiHopThoai = LoaiHopThoai::Khong;
                thoatSauKhiLuu = false;
                if (canThoat && daLuu)
                {
                    ++theHeVan_;
                    manHinh_ = ManHinh::MenuChinh;
                    mucChon_ = 0;
                }
            }
        }
        else if (loaiHopThoai == LoaiHopThoai::DeNghiHoa)
        {
            const std::vector<KhoaChu> nut{ KhoaChu::ChapNhan, KhoaChu::TuChoi };
            if (const auto chon = HopThoai::veXacNhan(fontTieuDe, font, banDich_,
                KhoaChu::DeNghiHoa, noiDungHopThoai, nut, mucHopThoai))
            {
                phatBamNut();
                if (*chon == 0) van_.chapNhanHoa();
                else van_.tuChoiHoa();
                loaiHopThoai = LoaiHopThoai::Khong;
            }
        }

        if (!thongBaoUi_.empty() && GetTime() < hetHanThongBao_)
        {
            const float co = 21;
            const float rong = Ui::rongChu(font, thongBaoUi_.c_str(), co) + 42;
            const Rectangle toast{ (GetScreenWidth() - rong) * 0.5f, GetScreenHeight() - 105.0f, rong, 48 };
            DrawRectangleRounded(toast, 0.2f, 8, Color{ 20, 20, 24, 245 });
            Ui::veChu(font, thongBaoUi_.c_str(), toast.x + 21, toast.y + 12, co, RAYWHITE);
        }
        else if (GetTime() >= hetHanThongBao_) thongBaoUi_.clear();

        EndDrawing();

        ++soKhungHinh;
        if (tuChupAnhKiemThu && soKhungHinh >= 3)
        {
            const std::string tepAnh = duongDanAnhKiemThu(tenAnhKiemThu()).string();
            TakeScreenshot(tepAnh.c_str());
            break;
        }
    }

    if (mayDangTinh_ && nuocMay_.valid()) nuocMay_.wait();
    amThanh.dong();
    taiNguyen.giaiPhong();
    CloseWindow();
    return 0;
}
