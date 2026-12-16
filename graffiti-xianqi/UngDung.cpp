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
#include "NhapTenUnicode.h"
#include "ManHinhVanDau.h"
#include "ManHinhXemLai.h"
#include "MayTinh.h"
#include "QuanCo.h"
#include "TaiNguyenGame.h"
#include "UiDungChung.h"

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <ctime>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <future>
#include <iomanip>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

namespace
{
std::filesystem::path thuMucAnhKiemThuTuyChon;
enum class HopThoaiKiemThu { Khong, Thoat, Hoa, LuuTen, MenuPhu, LichSu };
enum class KetQuaKiemThu { ThangChap, ThuaMay, Hoa };
HopThoaiKiemThu hopThoaiKiemThu = HopThoaiKiemThu::Khong;
KetQuaKiemThu ketQuaKiemThu = KetQuaKiemThu::ThangChap;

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

std::uint64_t dauTrangThaiVan(const BoDieuKhienVan& van)
{
    std::uint64_t hash = 1469598103934665603ull;
    const auto tron = [&hash](std::uint64_t giaTri)
    {
        hash ^= giaTri;
        hash *= 1099511628211ull;
    };
    tron(static_cast<std::uint64_t>(van.cheDo()));
    tron(static_cast<std::uint64_t>(van.cauHinh()));
    tron(static_cast<std::uint64_t>(van.cauHinhChap().phe));
    tron(static_cast<std::uint64_t>(van.cauHinhChap().matNa));
    tron(static_cast<std::uint64_t>(van.luot()));
    tron(static_cast<std::uint64_t>(van.ketQua()));
    for (const auto& quan : van.banCo().cacQuan())
    {
        tron(static_cast<std::uint64_t>(quan->loai()));
        tron(static_cast<std::uint64_t>(quan->phe()));
        tron(static_cast<std::uint64_t>(quan->hang()));
        tron(static_cast<std::uint64_t>(quan->cot()));
    }
    for (const NuocDi& nuoc : van.lichSu())
    {
        tron(static_cast<std::uint64_t>(nuoc.loaiQuan));
        tron(static_cast<std::uint64_t>(nuoc.phe));
        tron(static_cast<std::uint64_t>(nuoc.tu.hang));
        tron(static_cast<std::uint64_t>(nuoc.tu.cot));
        tron(static_cast<std::uint64_t>(nuoc.den.hang));
        tron(static_cast<std::uint64_t>(nuoc.den.cot));
        for (const unsigned char kyTu : nuoc.quanBiAn) tron(kyTu);
    }
    return hash;
}
}

TuyChonUngDung phanTichTuyChon(int argc, char** argv)
{
    TuyChonUngDung kq;
    for (int i = 1; i < argc; ++i)
    {
        const char* lenh = argv[i];
        if (std::strcmp(lenh, "--shot-dir") == 0 && i + 1 < argc)
        {
            thuMucAnhKiemThuTuyChon = argv[++i];
            continue;
        }
        if (std::strcmp(lenh, "--test") == 0) kq.cheDo = CheDoChay::KiemThuLuat;
        else if (std::strcmp(lenh, "--ui-test") == 0) kq.cheDo = CheDoChay::KiemThuGiaoDien;
        else if (std::strcmp(lenh, "--style-test") == 0) kq.cheDo = CheDoChay::KiemThuPhongCach;
        else if (std::strcmp(lenh, "--visual-test") == 0) kq.anhKiemThu = AnhKiemThu::VanDau;
        else if (std::strcmp(lenh, "--focus-test") == 0) { kq.anhKiemThu = AnhKiemThu::VanDau; kq.tapTrungKiemThu = true; }
        else if (std::strcmp(lenh, "--focus-narrow-test") == 0) { kq.anhKiemThu = AnhKiemThu::VanDau; kq.tapTrungKiemThu = true; kq.rongCuaSo = 420; kq.caoCuaSo = 800; }
        else if (std::strcmp(lenh, "--visual-test-en") == 0) { kq.anhKiemThu = AnhKiemThu::VanDau; kq.tiengAnh = true; }
        else if (std::strcmp(lenh, "--narrow-visual-test") == 0) { kq.anhKiemThu = AnhKiemThu::VanDau; kq.rongCuaSo = 420; kq.caoCuaSo = 800; }
        else if (std::strcmp(lenh, "--mode-handicap-test") == 0) { kq.anhKiemThu = AnhKiemThu::ChonVan; kq.coChapKiemThu = true; }
        else if (std::strcmp(lenh, "--mode-narrow-test") == 0) { kq.anhKiemThu = AnhKiemThu::ChonVan; kq.coChapKiemThu = true; kq.rongCuaSo = 420; kq.caoCuaSo = 800; }
        else if (std::strcmp(lenh, "--save-browser-test") == 0) kq.anhKiemThu = AnhKiemThu::ChonVanLuu;
        else if (std::strcmp(lenh, "--save-browser-narrow-test") == 0) { kq.anhKiemThu = AnhKiemThu::ChonVanLuu; kq.rongCuaSo = 420; kq.caoCuaSo = 800; }
        else if (std::strcmp(lenh, "--moves-test") == 0) kq.anhKiemThu = AnhKiemThu::GoiYNuocDi;
        else if (std::strcmp(lenh, "--menu-test") == 0) kq.anhKiemThu = AnhKiemThu::Menu;
        else if (std::strcmp(lenh, "--menu-ultranarrow-test") == 0) { kq.anhKiemThu = AnhKiemThu::Menu; kq.rongCuaSo = 213; kq.caoCuaSo = 800; }
        else if (std::strcmp(lenh, "--menu-test-en") == 0) { kq.anhKiemThu = AnhKiemThu::Menu; kq.tiengAnh = true; }
        else if (std::strcmp(lenh, "--result-test") == 0) { kq.anhKiemThu = AnhKiemThu::KetQua; ketQuaKiemThu = KetQuaKiemThu::ThangChap; }
        else if (std::strcmp(lenh, "--result-narrow-test") == 0) { kq.anhKiemThu = AnhKiemThu::KetQua; kq.rongCuaSo = 420; kq.caoCuaSo = 800; ketQuaKiemThu = KetQuaKiemThu::ThuaMay; }
        else if (std::strcmp(lenh, "--result-draw-test") == 0) { kq.anhKiemThu = AnhKiemThu::KetQua; ketQuaKiemThu = KetQuaKiemThu::Hoa; }
        else if (std::strcmp(lenh, "--result-test-en") == 0) { kq.anhKiemThu = AnhKiemThu::KetQua; kq.tiengAnh = true; }
        else if (std::strcmp(lenh, "--history-test") == 0) { kq.anhKiemThu = AnhKiemThu::VanDau; hopThoaiKiemThu = HopThoaiKiemThu::LichSu; }
        else if (std::strcmp(lenh, "--match-menu-test") == 0) { kq.anhKiemThu = AnhKiemThu::VanDau; hopThoaiKiemThu = HopThoaiKiemThu::MenuPhu; }
        else if (std::strcmp(lenh, "--dialog-exit-test") == 0) { kq.anhKiemThu = AnhKiemThu::VanDau; hopThoaiKiemThu = HopThoaiKiemThu::Thoat; }
        else if (std::strcmp(lenh, "--dialog-exit-narrow-test") == 0) { kq.anhKiemThu = AnhKiemThu::VanDau; kq.rongCuaSo = 420; kq.caoCuaSo = 800; hopThoaiKiemThu = HopThoaiKiemThu::Thoat; }
        else if (std::strcmp(lenh, "--dialog-draw-test") == 0) { kq.anhKiemThu = AnhKiemThu::VanDau; hopThoaiKiemThu = HopThoaiKiemThu::Hoa; }
        else if (std::strcmp(lenh, "--dialog-draw-narrow-test") == 0) { kq.anhKiemThu = AnhKiemThu::VanDau; kq.rongCuaSo = 420; kq.caoCuaSo = 800; hopThoaiKiemThu = HopThoaiKiemThu::Hoa; }
        else if (std::strcmp(lenh, "--dialog-save-test") == 0) { kq.anhKiemThu = AnhKiemThu::VanDau; hopThoaiKiemThu = HopThoaiKiemThu::LuuTen; }
        else if (std::strcmp(lenh, "--dialog-save-narrow-test") == 0) { kq.anhKiemThu = AnhKiemThu::VanDau; kq.rongCuaSo = 420; kq.caoCuaSo = 800; hopThoaiKiemThu = HopThoaiKiemThu::LuuTen; }
        else if (std::strcmp(lenh, "--settings-test") == 0) kq.anhKiemThu = AnhKiemThu::CaiDat;
        else if (std::strcmp(lenh, "--settings-test-en") == 0) { kq.anhKiemThu = AnhKiemThu::CaiDat; kq.tiengAnh = true; }
        else if (std::strcmp(lenh, "--guide-test") == 0) kq.anhKiemThu = AnhKiemThu::HuongDan;
        else if (std::strcmp(lenh, "--guide-test-en") == 0) { kq.anhKiemThu = AnhKiemThu::HuongDan; kq.tiengAnh = true; }
        else if (std::strcmp(lenh, "--guide-compact-test") == 0) { kq.anhKiemThu = AnhKiemThu::HuongDan; kq.rongCuaSo = 1082; kq.caoCuaSo = 523; }
        else if (std::strcmp(lenh, "--guide-pieces-test") == 0) { kq.anhKiemThu = AnhKiemThu::HuongDan; kq.trangHuongDan = 1; }
        else if (std::strcmp(lenh, "--guide-end-test") == 0) { kq.anhKiemThu = AnhKiemThu::HuongDan; kq.trangHuongDan = 2; }
        else if (std::strcmp(lenh, "--guide-controls-test") == 0) { kq.anhKiemThu = AnhKiemThu::HuongDan; kq.trangHuongDan = 3; }
    }
    return kq;
}

UngDung::UngDung(TuyChonUngDung tuyChon) : tuyChon_(tuyChon) {}

std::filesystem::path UngDung::duongDanAnhKiemThu(const char* tenTep) const
{
    std::filesystem::path thuMuc = thuMucAnhKiemThuTuyChon.empty()
        ? DuongDanTaiNguyen::layThuMucTaiNguyen() / "work" / "shots" / "c1" / "m5"
        : thuMucAnhKiemThuTuyChon;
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
    const bool hep = tuyChon_.rongCuaSo > 0;
    if (hopThoaiKiemThu == HopThoaiKiemThu::LichSu) return "match-history.png";
    if (hopThoaiKiemThu == HopThoaiKiemThu::MenuPhu) return "match-menu.png";
    if (hopThoaiKiemThu == HopThoaiKiemThu::Thoat)
        return hep ? "dialog-exit-420x800.png" : "dialog-exit-1280x800.png";
    if (hopThoaiKiemThu == HopThoaiKiemThu::Hoa)
        return hep ? "dialog-draw-420x800.png" : "dialog-draw-1280x800.png";
    if (hopThoaiKiemThu == HopThoaiKiemThu::LuuTen)
        return hep ? "dialog-save-420x800.png" : "dialog-save-1280x800.png";
    switch (tuyChon_.anhKiemThu)
    {
    case AnhKiemThu::ChonVan:
        return tuyChon_.rongCuaSo > 0 ? "mode-handicap-420x800.png" : "mode-handicap-1280x800.png";
    case AnhKiemThu::ChonVanLuu: return hep ? "save-browser-420x800.png" : "save-browser-1280x800.png";
    case AnhKiemThu::GoiYNuocDi: return "moves-smoke-vi.png";
    case AnhKiemThu::HuongDan:
        if (tuyChon_.rongCuaSo > 0) return "guide-compact-smoke-vi.png";
        if (tuyChon_.trangHuongDan == 1) return "guide-pieces-smoke-vi.png";
        if (tuyChon_.trangHuongDan == 2) return "guide-end-smoke-vi.png";
        if (tuyChon_.trangHuongDan == 3) return "guide-controls-smoke-vi.png";
        return tuyChon_.tiengAnh ? "guide-smoke-en.png" : "guide-smoke-vi.png";
    case AnhKiemThu::CaiDat: return tuyChon_.tiengAnh ? "settings-smoke-en.png" : "settings-smoke-vi.png";
    case AnhKiemThu::KetQua:
        if (hep) return "result-ai-loss-420x800.png";
        if (ketQuaKiemThu == KetQuaKiemThu::Hoa) return "result-draw-1280x800.png";
        return tuyChon_.tiengAnh ? "result-smoke-en.png" : "result-handicap-win-1280x800.png";
    case AnhKiemThu::Menu:
        return tuyChon_.rongCuaSo > 0 ? "menu-ultranarrow-smoke-vi.png" :
            (tuyChon_.tiengAnh ? "menu-smoke-en.png" : "menu-smoke-vi.png");
    case AnhKiemThu::VanDau:
        if (tuyChon_.tapTrungKiemThu) return hep ? "focus-420x800.png" : "focus-1280x800.png";
        if (tuyChon_.rongCuaSo > 0) return "board-narrow-smoke-vi.png";
        return tuyChon_.tiengAnh ? "board-smoke-en.png" : "board-smoke-vi.png";
    case AnhKiemThu::Khong: break;
    }
    return "screenshot.png";
}

int UngDung::chay()
{
    if (tuyChon_.cheDo != CheDoChay::Choi)
    {
        TraceLog(LOG_ERROR, "Legacy test command is unavailable. Use the visual smoke-test options.");
        return 2;
    }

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
    SetExitKey(KEY_NULL);
    SetTargetFPS(60);

    // Present a first frame before decoding the icon or loading any fonts.
    BeginDrawing();
    ClearBackground(Color{ 20, 20, 20, 255 });
    DrawText("Loading...", 30, 30, 24, RAYWHITE);
    EndDrawing();

    const std::filesystem::path logoPath = DuongDanTaiNguyen::layThuMucTaiNguyen() / "asset" / "game" / "branding" / "logo-emblem.png";
    if (std::filesystem::exists(logoPath))
    {
        std::ifstream tepLogo(logoPath, std::ios::binary | std::ios::ate);
        const std::streamoff kichThuoc = tepLogo ? static_cast<std::streamoff>(tepLogo.tellg()) : 0;
        std::vector<unsigned char> duLieu;
        if (kichThuoc > 0 && kichThuoc <= std::numeric_limits<int>::max())
        {
            duLieu.resize(static_cast<std::size_t>(kichThuoc));
            tepLogo.seekg(0);
            if (!tepLogo.read(reinterpret_cast<char*>(duLieu.data()), kichThuoc)) duLieu.clear();
        }
        Image logoImg = duLieu.empty() ? Image{} : LoadImageFromMemory(".png", duLieu.data(), static_cast<int>(duLieu.size()));
        if (logoImg.data != nullptr)
        {
            ImageResize(&logoImg, 64, 64);
            SetWindowIcon(logoImg);
            UnloadImage(logoImg);
        }
    }

    caiDat_.tai(LuuTruGame::tepCaiDat());
    if (tuChupAnhKiemThu)
    {
        caiDat_.ngonNgu = kiemThuTiengAnh ? NgonNgu::English : NgonNgu::TiengViet;
        caiDat_.amLuongNhac = 0.62f;
        caiDat_.amLuongHieuUng = 0.78f;
        caiDat_.tapTrung = tuyChon_.tapTrungKiemThu;
    }
    banDich_.datNgonNgu(caiDat_.ngonNgu);
    if (tenDoChon_.empty())
        tenDoChon_ = caiDat_.ngonNgu == NgonNgu::TiengViet ? "NGƯỜI CHƠI ĐỎ" : "RED PLAYER";
    if (tenXanhChon_.empty())
        tenXanhChon_ = caiDat_.ngonNgu == NgonNgu::TiengViet ? "NGƯỜI CHƠI XANH" : "TEAL PLAYER";
    if (tuChupAnhKiemThu && kiemThuChonVan)
    {
        if (tuyChon_.coChapKiemThu)
            cauHinhChon_ = maHoaCauHinhChap({ Phe::Xanh, QuanChap::XeTrai | QuanChap::MaPhai });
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
        if (ketQuaKiemThu == KetQuaKiemThu::Hoa)
        {
            van_.batDauMoi(CheDoChoi::HaiNguoi, CauHinhCo::TieuChuan);
            van_.deNghiHoa(Phe::Do);
            van_.chapNhanHoa();
        }
        else if (ketQuaKiemThu == KetQuaKiemThu::ThuaMay)
        {
            van_.batDauMoi(CheDoChoi::DauMay,
                maHoaCauHinhChap({ Phe::Do, QuanChap::XeTrai | QuanChap::MaPhai }));
            van_.capNhatDongHo(301.0f);
        }
        else
        {
            van_.batDauMoi(CheDoChoi::HaiNguoi,
                maHoaCauHinhChap({ Phe::Xanh, QuanChap::XeTrai | QuanChap::MaPhai }));
            van_.thucHienNuocDi({ 6, 0 }, { 5, 0 });
            van_.capNhatDongHo(301.0f);
        }
        manHinh_ = ManHinh::KetQua;
    }
    else if (tuChupAnhKiemThu && !kiemThuMenu && !kiemThuChonVan && !kiemThuChonVanLuu)
    {
        van_.batDauMoi(CheDoChoi::HaiNguoi, CauHinhCo::TieuChuan);
        van_.thucHienNuocDi({ 6, 0 }, { 5, 0 });
        van_.thucHienNuocDi({ 3, 0 }, { 4, 0 });
        van_.thucHienNuocDi({ 5, 0 }, { 4, 0 });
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
    while (coThuMucTaiNguyen && !taiNguyen.daTaiXong() && !WindowShouldClose())
    {
        taiNguyen.taiBuocTiepTheo();
        if (GetKeyPressed() != 0 || IsMouseButtonPressed(MOUSE_BUTTON_LEFT) ||
            IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) boQuaDangTai = true;
        const Texture2D& canhTai = taiNguyen.nenGiaoDien();
        const Texture2D* nenTai = canhTai.id != 0 ? &canhTai : nullptr;
        veDangTai(nenTai, taiNguyen.tienDoTai());
        if (tuChupAnhKiemThu && kiemThuMenu && !daChupDangTai && nenTai &&
            taiNguyen.tienDoTai() >= 0.5f)
        {
            chupAnhDangTai(fontTieuDe, font, nenTai, taiNguyen.tienDoTai());
            daChupDangTai = true;
        }
    }
    if (WindowShouldClose())
    {
        taiNguyen.giaiPhong();
        CloseWindow();
        return 0;
    }
    while (coThuMucTaiNguyen && !boQuaDangTai && !WindowShouldClose() &&
        GetTime() - batDauDangTai < 1.2)
    {
        const Texture2D& canhTai = taiNguyen.nenGiaoDien();
        veDangTai(canhTai.id != 0 ? &canhTai : nullptr, 1.0f);
        if (GetKeyPressed() != 0 || IsMouseButtonPressed(MOUSE_BUTTON_LEFT) ||
            IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) boQuaDangTai = true;
    }
    const bool coTaiNguyen = taiNguyen.sanSang();
    if (!coThuMucTaiNguyen) veDangTai(nullptr, 0.0f);
    ManHinhMenuUi menuUi(taiNguyen);
    menuUi.datSkinBanCo(caiDat_.skin);
    ManHinhGioiThieu gioiThieuUi(taiNguyen);
    ManHinhVanDau vanDauUi(taiNguyen);
    vanDauUi.datSkinBanCo(caiDat_.skin, caiDat_.latBanCo);
    vanDauUi.datTapTrung(caiDat_.tapTrung);
    ManHinhKetQua ketQuaUi(taiNguyen);
    ManHinhCaiDat caiDatUi(taiNguyen);
    ManHinhHuongDan huongDanUi(taiNguyen);
    ManHinhXemLai xemLaiUi(taiNguyen);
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
    auto veNutBangKeo = [&taiNguyen](Font font, Rectangle khung, const char* text)
    {
        const bool hover = CheckCollisionPointRec(GetMousePosition(), khung);
        Ui::veBangKeo(taiNguyen.bangKeoConcept(), khung,
            hover ? Color{ 255, 244, 174, 255 } : WHITE, -1.0f);
        const float co = Ui::coChuVuaKhung(font, text, 20.0f, khung.width - 24.0f, 12.0f);
        Ui::veChuVien(font, text,
            khung.x + (khung.width - Ui::rongChu(font, text, co)) * 0.5f,
            khung.y + (khung.height - co) * 0.43f, co, Color{ 24, 24, 26, 255 },
            Color{ 248, 242, 218, 130 }, 1.0f);
        return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    };
    auto apDungCaiDat = [this, &amThanh, &menuUi, &vanDauUi]()
    {
        banDich_.datNgonNgu(caiDat_.ngonNgu);
        amThanh.datAmLuongNhac(caiDat_.amLuongNhac, caiDat_.batNhac);
        amThanh.datAmLuongHieuUng(caiDat_.amLuongHieuUng, caiDat_.batHieuUng);
        menuUi.datSkinBanCo(caiDat_.skin);
        vanDauUi.datSkinBanCo(caiDat_.skin, caiDat_.latBanCo);
        vanDauUi.datTapTrung(caiDat_.tapTrung);
    };

    std::vector<ThongTinVanLuu> mucVanLuu;
    int mucVanLuuChon = 0;
    std::uint64_t dauVanDaLuu = dauTrangThaiVan(van_);
    bool coVanLuu = !LuuTruGame::docDanhSachVanLuu().empty();
    auto lamMoiDanhSachLuu = [&mucVanLuu, &mucVanLuuChon, &coVanLuu]()
    {
        mucVanLuu = LuuTruGame::docDanhSachVanLuu();
        coVanLuu = !mucVanLuu.empty();
        mucVanLuuChon = std::clamp(mucVanLuuChon, 0, std::max(0, static_cast<int>(mucVanLuu.size()) - 1));
    };
    auto taiVan = [this, &thongBaoTam, &dauVanDaLuu, &xemLaiUi, &amThanh](const std::filesystem::path& tep)
    {
        std::string loi;
        if (van_.tai(tep, loi))
        {
            amThanh.dungKetQua();
            ++theHeVan_;
            soNuocDaPhat_ = van_.lichSu().size();
            dauVanDaLuu = dauTrangThaiVan(van_);
            if (van_.daKetThuc())
            {
                if (xemLaiUi.mo(tep, banDich_.ngonNgu() == NgonNgu::TiengViet, loi))
                {
                    manHinhTruocXemLai_ = ManHinh::ChonVanLuu;
                    manHinh_ = ManHinh::XemLai;
                }
                else
                {
                    manHinh_ = ManHinh::KetQua;
                }
            }
            else
            {
                manHinh_ = ManHinh::TrongVan;
            }
            hienLichSu_ = false;
            char thongBao[256]{};
            std::snprintf(thongBao, sizeof(thongBao), banDich_.lay(KhoaChu::DaTaiVan), van_.tenVan().c_str());
            thongBaoTam(thongBao);
        }
        else thongBaoTam(banDich_.lay(KhoaChu::LoiTai));
    };
    auto moXemLaiTep = [this, &xemLaiUi, &thongBaoTam, &amThanh](const std::filesystem::path& tep)
    {
        std::string loi;
        if (xemLaiUi.mo(tep, banDich_.ngonNgu() == NgonNgu::TiengViet, loi))
        {
            amThanh.dungKetQua();
            manHinhTruocXemLai_ = ManHinh::ChonVanLuu;
            manHinh_ = ManHinh::XemLai;
        }
        else thongBaoTam(banDich_.lay(KhoaChu::KhongTheTai));
    };
    auto moXemLaiKetQua = [this, &xemLaiUi, &amThanh]()
    {
        if (!xemLaiUi.mo(van_, banDich_.ngonNgu() == NgonNgu::TiengViet)) return;
        amThanh.dungKetQua();
        manHinhTruocXemLai_ = ManHinh::KetQua;
        manHinh_ = ManHinh::XemLai;
    };
    enum class LoaiHopThoai { Khong, XacNhanThoatVan, NhapTenLuu, DeNghiHoa, ChonKetQua };
    LoaiHopThoai loaiHopThoai = LoaiHopThoai::Khong;
    int mucHopThoai = 0;
    std::string tenVanDangNhap;
    bool dangChonTenVanMacDinh = false;
    std::string noiDungHopThoai;
    bool thoatSauKhiLuu = false;
    int theHeThongBaoDaXuLy = van_.thongBaoVan().theHe;
    bool daPhatAmKetQua = false;
    BoDieuKhienVan vanXemTruoc;
    ManHinh manHinhTruocXemTruoc = ManHinh::MenuChinh;
    bool dangXemTruocKetQua = false;
    auto dongXemTruocKetQua = [this, &amThanh, &dangXemTruocKetQua,
        &manHinhTruocXemTruoc]()
    {
        amThanh.dungKetQua();
        dangXemTruocKetQua = false;
        manHinh_ = manHinhTruocXemTruoc;
    };

    auto luuVanVoiTen = [this, &thongBaoTam, &coVanLuu, &dauVanDaLuu](const std::string& tenVan)
    {
        std::string loi;
        const std::filesystem::path tep = LuuTruGame::taoTepVanLuuMoi();
        const bool daLuu = van_.luu(tep, tenVan, loi);
        if (daLuu)
        {
            coVanLuu = true;
            dauVanDaLuu = dauTrangThaiVan(van_);
        }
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
    if (tuChupAnhKiemThu)
    {
        if (hopThoaiKiemThu == HopThoaiKiemThu::Thoat)
        {
            mucHopThoai = 2;
            loaiHopThoai = LoaiHopThoai::XacNhanThoatVan;
        }
        else if (hopThoaiKiemThu == HopThoaiKiemThu::Hoa)
        {
            van_.deNghiHoa(Phe::Do);
            noiDungHopThoai = noiDungDeNghiHoa(banDich_, van_.tenDo());
            mucHopThoai = 1;
            loaiHopThoai = LoaiHopThoai::DeNghiHoa;
        }
        else if (hopThoaiKiemThu == HopThoaiKiemThu::LichSu) hienLichSu_ = true;
        else if (hopThoaiKiemThu == HopThoaiKiemThu::MenuPhu) vanDauUi.moMenuPhu();
        else if (hopThoaiKiemThu == HopThoaiKiemThu::LuuTen)
            moNhapTenLuu(false);
    }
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
    auto kichHoatChonVan = [this, &daPhatAmKetQua, &theHeThongBaoDaXuLy, &amThanh]()
    {
        if (mucChon_ == 0)
            cheDoChon_ = cheDoChon_ == CheDoChoi::HaiNguoi ? CheDoChoi::DauMay : CheDoChoi::HaiNguoi;
        else if (mucChon_ == 1)
            cauHinhChon_ = laCauHinhChap(cauHinhChon_) ? CauHinhCo::TieuChuan : CauHinhCo::ChapXeDo;
        else if (mucChon_ == 2)
        {
            amThanh.dungKetQua();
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
        else if (mucChon_ == 3) { manHinh_ = ManHinh::MenuChinh; mucChon_ = 0; }
        else if (mucChon_ == 4)
        {
            CauHinhChap chap = giaiMaCauHinhChap(cauHinhChon_);
            chap.phe = chap.phe == Phe::Do ? Phe::Xanh : Phe::Do;
            cauHinhChon_ = maHoaCauHinhChap(chap);
        }
        else if (mucChon_ >= 5 && mucChon_ <= 10)
        {
            CauHinhChap chap = giaiMaCauHinhChap(cauHinhChon_);
            const unsigned bit = 1u << static_cast<unsigned>(mucChon_ - 5);
            const unsigned matNaMoi = chap.matNa ^ bit;
            if (matNaMoi != 0) chap.matNa = matNaMoi;
            cauHinhChon_ = maHoaCauHinhChap(chap);
        }
    };
    auto choiLai = [this, &daPhatAmKetQua, &theHeThongBaoDaXuLy, &amThanh]()
    {
        amThanh.dungKetQua();
        const CheDoChoi cheDo = van_.cheDo();
        const CauHinhCo cauHinh = van_.cauHinh() == CauHinhCo::TieuChuan
            ? CauHinhCo::TieuChuan : maHoaCauHinhChap(van_.cauHinhChap());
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

    if (tuChupAnhKiemThu && kiemThuChonVanLuu)
    {
        lamMoiDanhSachLuu();
        for (int i = static_cast<int>(mucVanLuu.size()); i < 7; ++i)
        {
            ThongTinVanLuu mau;
            mau.tep = "shot-save-" + std::to_string(i + 1) + ".txt";
            mau.ten = "Ván lưu " + std::to_string(i + 1);
            mau.ngayLuu = "27/11/2026 20:" + std::to_string(10 + i);
            mau.ketQua = i % 3 == 0 ? KetQuaVan::DoThang :
                (i % 3 == 1 ? KetQuaVan::XanhThang : KetQuaVan::DangChoi);
            mau.cheDo = i % 2 == 0 ? CheDoChoi::HaiNguoi : CheDoChoi::DauMay;
            mau.tenDo = "Người chơi Đỏ";
            mau.tenXanh = i % 2 == 0 ? "Người chơi Xanh" : "Máy";
            mau.soNuoc = 12 + i * 7;
            mucVanLuu.push_back(std::move(mau));
        }
        coVanLuu = true;
    }

    auto tuDongLuuKhiDongCuaSo = [this, &dauVanDaLuu]()
    {
        if (manHinh_ != ManHinh::TrongVan && manHinh_ != ManHinh::KetQua) return;
        if (van_.lichSu().empty()) return;
        const std::uint64_t dauHienTai = dauTrangThaiVan(van_);
        if (dauHienTai == dauVanDaLuu) return;

        const std::string tenVan = van_.tenVan().empty() ? tenVanMacDinh(van_) : van_.tenVan();
        std::string loi;
        const std::filesystem::path tepTuDong = LuuTruGame::taoTepVanLuuMoi();
        if (van_.luu(tepTuDong, tenVan, loi))
        {
            dauVanDaLuu = dauHienTai;
            return;
        }

        loi.clear();
        if (!van_.luu(LuuTruGame::tepLuuTuongThichCu(), tenVan, loi))
            TraceLog(LOG_ERROR, "Khong the tu dong luu khi dong cua so: %s", loi.c_str());
        else dauVanDaLuu = dauHienTai;
    };

    constexpr double ThoiGianChoMay = 2.5;
    std::future<std::optional<NuocDiCoBan>> nuocMay;
    int theHeMay = -1;
    double lucMayDuocDi = 0;
    int soKhungHinh = 0;
    while (!thoat_)
    {
        if (WindowShouldClose())
        {
            tuDongLuuKhiDongCuaSo();
            break;
        }
        amThanh.capNhat();
        bool daPhatBamNut = false;
        auto phatBamNut = [&amThanh, &daPhatBamNut]()
        {
            if (daPhatBamNut) return;
            amThanh.phatBamNut();
            daPhatBamNut = true;
        };
        bool vuaMoHopThoaiThoat = false;
        bool daDongHopThoaiBangEsc = false;
        if (!tuChupAnhKiemThu && loaiHopThoai == LoaiHopThoai::Khong &&
            (manHinh_ == ManHinh::MenuChinh || manHinh_ == ManHinh::TrongVan) &&
            !vanDauUi.dangMoModal() && IsKeyPressed(KEY_F6))
        {
            phatBamNut();
            mucHopThoai = 3;
            loaiHopThoai = LoaiHopThoai::ChonKetQua;
        }
        if (loaiHopThoai == LoaiHopThoai::XacNhanThoatVan && IsKeyPressed(KEY_ESCAPE))
        {
            phatBamNut();
            loaiHopThoai = LoaiHopThoai::Khong;
            daDongHopThoaiBangEsc = true;
        }
        if (daDongHopThoaiBangEsc || loaiHopThoai != LoaiHopThoai::Khong)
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
                if (IsKeyPressed(KEY_R))
                { phatBamNut(); moXemLaiTep(mucVanLuu[mucVanLuuChon].tep); }
            }
            if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_BACKSPACE))
            { phatBamNut(); manHinh_ = ManHinh::MenuChinh; mucChon_ = 1; }
        }
        else if (manHinh_ == ManHinh::ChonVan)
        {
            if (oNhapTen_ < 0)
            {
                const int soMuc = laCauHinhChap(cauHinhChon_) ? 11 : 4;
                if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) mucChon_ = (mucChon_ + soMuc - 1) % soMuc;
                if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) mucChon_ = (mucChon_ + 1) % soMuc;
                if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) { phatBamNut(); kichHoatChonVan(); }
                if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_BACKSPACE))
                { phatBamNut(); manHinh_ = ManHinh::MenuChinh; mucChon_ = 0; }
            }
        }
        else if (manHinh_ == ManHinh::TrongVan)
        {
            van_.capNhatDongHo(GetFrameTime());
            if (!vanDauUi.dangMoModal() && IsKeyPressed(KEY_F3))
            {
                phatBamNut();
                caiDat_.tapTrung = !caiDat_.tapTrung;
                vanDauUi.datTapTrung(caiDat_.tapTrung);
                if (!tuChupAnhKiemThu) caiDat_.luu(LuuTruGame::tepCaiDat());
            }
            if (IsKeyPressed(KEY_F2))
            { phatBamNut(); manHinhTruocCaiDat_ = ManHinh::TrongVan; manHinh_ = ManHinh::CaiDat; caiDatUi.dongBo(caiDat_); mucChon_ = 0; }
            if (IsKeyPressed(KEY_F1))
            { phatBamNut(); manHinhTruocHuongDan_ = ManHinh::TrongVan; manHinh_ = ManHinh::HuongDan; huongDanUi.mo(); mucChon_ = 0; }
            if (IsKeyPressed(KEY_F5))
            { phatBamNut(); moNhapTenLuu(false); }
            if (!caiDat_.tapTrung && IsKeyPressed(KEY_H)) { phatBamNut(); hienLichSu_ = !hienLichSu_; }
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
                        vuaMoHopThoaiThoat = true;
                    }
                }
                ViTri oChuot{};
                if (vanDauUi.oDuoiChuot(GetMousePosition(), oChuot) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
                {
                    van_.datConTro(oChuot);
                    van_.xacNhan();
                }
            }

            const bool choMayDi = van_.denLuotMay() && manHinh_ == ManHinh::TrongVan &&
                loaiHopThoai == LoaiHopThoai::Khong && !vanDauUi.dangMoModal();
            if (choMayDi && !nuocMay.valid())
            {
                theHeMay = theHeVan_;
                lucMayDuocDi = GetTime() + ThoiGianChoMay;
                nuocMay = std::async(std::launch::async,
                    [ban = van_.banCo(), phe = van_.luot(), mucDo = caiDat_.mucDoMay]() mutable
                    { return MayTinh::chonNuocDi(std::move(ban), phe, mucDo); });
            }
            const bool quaHanCho = choMayDi && GetTime() >= lucMayDuocDi;
            if (nuocMay.valid() && (theHeMay != theHeVan_ || quaHanCho || !van_.denLuotMay()) &&
                nuocMay.wait_for(std::chrono::seconds(0)) == std::future_status::ready)
            {
                const auto nuoc = nuocMay.get();
                if (theHeMay == theHeVan_ && quaHanCho && nuoc)
                    van_.thucHienNuocDi(nuoc->tu, nuoc->den);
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
                    else if (van_.cheDo() == CheDoChoi::DauMay &&
                        van_.ketQua() == KetQuaVan::XanhThang) amThanh.phatThua();
                    else amThanh.phatThang();
                    daPhatAmKetQua = true;
                }
                manHinh_ = ManHinh::KetQua;
                mucChon_ = 0;
            }
        }
        else if (manHinh_ == ManHinh::KetQua)
        {
            if (dangXemTruocKetQua)
            {
                if (IsKeyPressed(KEY_F6) || IsKeyPressed(KEY_ESCAPE))
                { phatBamNut(); dongXemTruocKetQua(); }
            }
            else
            {
                if (IsKeyPressed(KEY_R)) { phatBamNut(); moXemLaiKetQua(); }
                if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) mucChon_ = (mucChon_ + 2) % 3;
                if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) mucChon_ = (mucChon_ + 1) % 3;
                if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER))
                {
                    phatBamNut();
                    if (mucChon_ == 0) choiLai();
                    else if (mucChon_ == 1) moXemLaiKetQua();
                    else { amThanh.dungKetQua(); manHinh_ = ManHinh::MenuChinh; }
                    mucChon_ = 0;
                }
            }
        }

        if (manHinh_ != ManHinh::ChonVan && loaiHopThoai != LoaiHopThoai::NhapTenLuu)
            dongNhapTenUnicode();
        BeginDrawing();
        ClearBackground(Color{ 18, 18, 21, 255 });

        if (manHinh_ == ManHinh::TrongVan || manHinh_ == ManHinh::KetQua)
        {
            if (coTaiNguyen)
            {
                const bool dangMoLopPhuTruoc = vanDauUi.dangMoModal();
                const bool bamGoiYNuocDi = !caiDat_.tapTrung && !dangMoLopPhuTruoc &&
                    loaiHopThoai == LoaiHopThoai::Khong &&
                    IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
                    CheckCollisionPointRec(GetMousePosition(),
                        BoCucVanDau::nutGoiYNuocDi(GetScreenWidth(), GetScreenHeight()));
                const auto tuongTac = vanDauUi.ve(van_, font, fontQuan, banDich_,
                    hienLichSu_, loaiHopThoai == LoaiHopThoai::ChonKetQua);
                if (tuongTac.luuVan || tuongTac.doiLichSu || tuongTac.moHuongDan ||
                    tuongTac.moCaiDat || tuongTac.hoanNuoc || tuongTac.lamLai || tuongTac.xinThua ||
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
                    vuaMoHopThoaiThoat = true;
                }
                if (!khoaBoiHopThoai && manHinh_ == ManHinh::TrongVan && tuongTac.hoanNuoc)
                {
                    ++theHeVan_;
                    if (van_.hoanNuoc()) { soNuocDaPhat_ = van_.lichSu().size(); thongBaoTam(banDich_.lay(KhoaChu::DaHoan)); }
                    else thongBaoTam(banDich_.lay(KhoaChu::KhongTheHoan));
                }
                if (!khoaBoiHopThoai && manHinh_ == ManHinh::TrongVan && tuongTac.lamLai)
                {
                    ++theHeVan_;
                    if (van_.lamLai()) soNuocDaPhat_ = van_.lichSu().size();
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
            const auto bam = menuUi.veMenuChinh(fontTieuDe, font, banDich_, mucChon_, coVanLuu);
            if (loaiHopThoai == LoaiHopThoai::Khong && bam)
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
                tenDoChon_, tenXanhChon_, oNhapTen_, caiDat_.mucDoMay))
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
        else if (coTaiNguyen && manHinh_ == ManHinh::XemLai)
        {
            if (xemLaiUi.capNhatVaVe(fontTieuDe, font, fontQuan, banDich_, caiDat_.skin, caiDat_.latBanCo))
            { phatBamNut(); manHinh_ = manHinhTruocXemLai_; }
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
            const auto bam = ketQuaUi.ve(dangXemTruocKetQua ? vanXemTruoc : van_,
                font, banDich_, mucChon_, dangXemTruocKetQua);
            if (bam)
            {
                phatBamNut();
                if (dangXemTruocKetQua) dongXemTruocKetQua();
                else if (*bam == 0) choiLai();
                else if (*bam == 1) moXemLaiKetQua();
                else { amThanh.dungKetQua(); manHinh_ = ManHinh::MenuChinh; }
                mucChon_ = 0;
            }
        }

        if (loaiHopThoai == LoaiHopThoai::XacNhanThoatVan && !vuaMoHopThoaiThoat)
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
                    amThanh.dungKetQua();
                    manHinh_ = ManHinh::MenuChinh;
                    mucChon_ = 0;
                }
                else loaiHopThoai = LoaiHopThoai::Khong;
            }
        }
        else if (loaiHopThoai == LoaiHopThoai::NhapTenLuu)
        {
            if (const auto xong = HopThoai::veNhapTen(fontTieuDe, font, banDich_,
                KhoaChu::DatTenVanLuu, tenVanDangNhap, dangChonTenVanMacDinh))
            {
                phatBamNut();
                const bool canThoat = thoatSauKhiLuu;
                const bool daLuu = *xong && luuVanVoiTen(tenVanDangNhap);
                loaiHopThoai = LoaiHopThoai::Khong;
                thoatSauKhiLuu = false;
                if (canThoat && daLuu)
                {
                    ++theHeVan_;
                    amThanh.dungKetQua();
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
        else if (loaiHopThoai == LoaiHopThoai::ChonKetQua)
        {
            const std::vector<KhoaChu> nut{
                KhoaChu::ChienThang, KhoaChu::ThatBai, KhoaChu::KetQuaHoa, KhoaChu::Huy };
            if (const auto chon = HopThoai::veXacNhan(fontTieuDe, font, banDich_,
                KhoaChu::ChonKetQua, banDich_.lay(KhoaChu::ChonKetQua), nut, mucHopThoai))
            {
                phatBamNut();
                loaiHopThoai = LoaiHopThoai::Khong;
                if (*chon < 3)
                {
                    amThanh.dungKetQua();
                    manHinhTruocXemTruoc = manHinh_;
                    vanXemTruoc.batDauMoi(CheDoChoi::DauMay, CauHinhCo::TieuChuan);
                    vanXemTruoc.datTenNguoiChoi(van_.tenDo(),
                        banDich_.ngonNgu() == NgonNgu::TiengViet ? "MÁY" : "COMPUTER");
                    if (*chon == 0)
                    {
                        vanXemTruoc.thucHienNuocDi({ 6, 0 }, { 5, 0 });
                        vanXemTruoc.xinThua(); // May xin thua: nguoi choi thang.
                        amThanh.phatThang();
                    }
                    else if (*chon == 1)
                    {
                        vanXemTruoc.xinThua(); // Phe Do xin thua: hien canh that bai.
                        amThanh.phatThua();
                    }
                    else
                    {
                        vanXemTruoc.deNghiHoa(Phe::Do);
                        vanXemTruoc.chapNhanHoa();
                        amThanh.phatHoa();
                    }
                    dangXemTruocKetQua = true;
                    manHinh_ = ManHinh::KetQua;
                    mucChon_ = 0;
                }
            }
        }

        if (manHinh_ == ManHinh::TrongVan && caiDat_.tapTrung) thongBaoUi_.clear();
        if (!thongBaoUi_.empty() && GetTime() < hetHanThongBao_)
        {
            const float co = 21;
            const float rong = Ui::rongChu(font, thongBaoUi_.c_str(), co) + 42;
            const Rectangle toast{ (GetScreenWidth() - rong) * 0.5f, GetScreenHeight() - 105.0f, rong, 48 };
            Ui::veBangKeo(taiNguyen.bangKeoConcept(), toast, Color{ 244, 236, 202, 248 }, -1.0f);
            Ui::veChuVien(font, thongBaoUi_.c_str(), toast.x + 21, toast.y + 12, co,
                Color{ 24, 24, 26, 255 }, Color{ 250, 246, 226, 130 }, 1.0f);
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

    if (nuocMay.valid()) nuocMay.wait();
    dongNhapTenUnicode();
    amThanh.dong();
    taiNguyen.giaiPhong();
    CloseWindow();
    return 0;
}
