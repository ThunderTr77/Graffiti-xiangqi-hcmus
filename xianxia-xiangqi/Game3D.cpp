#include "Game3D.h"

#include "AmThanhGame.h"
#include "BoCucVanDau.h"
#include "ManHinhCaiDat.h"
#include "ManHinhHuongDan.h"
#include "ManHinhKetQua.h"
#include "ManHinhMenu.h"
#include "ManHinhVanDau.h"
#include "MayTinh.h"
#include "QuanCo.h"
#include "TaiNguyenGame.h"
#include "UiDungChung.h"

#include <chrono>
#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <future>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>
#include <rlgl.h>

namespace
{
std::filesystem::path thuMucDuLieu()
{
    char* local = nullptr;
    std::size_t doDai = 0;
    _dupenv_s(&local, &doDai, "LOCALAPPDATA");
    if (local && doDai > 1)
    {
        const auto ketQua = std::filesystem::path(local) / "XianxiaXiangqi";
        std::free(local);
        return ketQua;
    }
    std::free(local);
    return std::filesystem::current_path() / "XianxiaXiangqiData";
}

std::filesystem::path duongDanLuu() { return thuMucDuLieu() / "savegame.txt"; }
std::filesystem::path thuMucVanLuu() { return thuMucDuLieu() / "saves"; }
std::filesystem::path duongDanCaiDat() { return thuMucDuLieu() / "settings.cfg"; }

std::vector<std::filesystem::path> lietKeTepLuu()
{
    std::vector<std::filesystem::path> ketQua;
    if (std::filesystem::exists(duongDanLuu())) ketQua.push_back(duongDanLuu());
    std::error_code ec;
    if (std::filesystem::exists(thuMucVanLuu(), ec))
        for (const auto& muc : std::filesystem::directory_iterator(thuMucVanLuu(), ec))
            if (!ec && muc.is_regular_file() && muc.path().extension() == ".save") ketQua.push_back(muc.path());
    std::sort(ketQua.begin(), ketQua.end(), [](const auto& a, const auto& b)
    {
        std::error_code loiA, loiB;
        return std::filesystem::last_write_time(a, loiA) > std::filesystem::last_write_time(b, loiB);
    });
    return ketQua;
}

std::filesystem::path taoTenTepLuuMoi()
{
    std::error_code ec;
    std::filesystem::create_directories(thuMucVanLuu(), ec);
    const std::time_t luc = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
    std::tm gio{};
    localtime_s(&gio, &luc);
    std::ostringstream ten;
    ten << "van-" << std::put_time(&gio, "%Y%m%d-%H%M%S");
    std::filesystem::path tep = thuMucVanLuu() / (ten.str() + ".save");
    for (int i = 2; std::filesystem::exists(tep); ++i)
        tep = thuMucVanLuu() / (ten.str() + "-" + std::to_string(i) + ".save");
    return tep;
}

void veManHinhDangTai(Font font, const BanDich& d, float tienDo, const char* anhKiemThu = nullptr)
{
    BeginDrawing();
    ClearBackground(Color{ 13, 11, 15, 255 });
    DrawRectangleGradientV(0, 0, GetScreenWidth(), GetScreenHeight(),
        Color{ 42, 14, 20, 255 }, Color{ 5, 8, 11, 255 });
    for (int i = 0; i < 9; ++i)
        DrawCircle(GetScreenWidth() / 2 - 160 + i * 40, GetScreenHeight() / 2 - 62,
            5.0f + (i % 3) * 2.0f, i % 2 ? Color{ 18, 202, 193, 180 } : Color{ 238, 49, 49, 190 });
    const char* title = d.lay(KhoaChu::TieuDe);
    const float coTitle = std::clamp(GetScreenHeight() * 0.085f, 36.0f, 68.0f);
    Ui::veChu(font, title, (GetScreenWidth() - Ui::rongChu(font, title, coTitle)) * 0.5f,
        GetScreenHeight() * 0.35f, coTitle, RAYWHITE);
    const char* dangTai = d.lay(KhoaChu::DangTai);
    Ui::veChu(font, dangTai, (GetScreenWidth() - Ui::rongChu(font, dangTai, 22)) * 0.5f,
        GetScreenHeight() * 0.57f, 22, Color{ 255, 221, 101, 255 });
    const Rectangle ray{ GetScreenWidth() * 0.5f - 190, GetScreenHeight() * 0.66f, 380, 12 };
    DrawRectangleRounded(ray, 1.0f, 8, Color{ 50, 49, 55, 255 });
    DrawRectangleRounded({ ray.x, ray.y, ray.width * std::clamp(tienDo, 0.0f, 1.0f), ray.height },
        1.0f, 8, Color{ 154, 202, 27, 255 });
    if (anhKiemThu)
    {
        rlDrawRenderBatchActive();
        TakeScreenshot(anhKiemThu);
    }
    EndDrawing();
}

Font taiFont(bool& soHuuFont, bool choQuanCo)
{
    soHuuFont = false;
    char* windows = nullptr;
    std::size_t doDai = 0;
    _dupenv_s(&windows, &doDai, "WINDIR");
    if (!windows || doDai <= 1)
    {
        std::free(windows);
        return GetFontDefault();
    }
    auto fontPath = std::filesystem::path(windows) / "Fonts" /
        (choQuanCo ? "ARIALUNI.ttf" : "bahnschrift.ttf");
    if (!std::filesystem::exists(fontPath) && !choQuanCo)
        fontPath = std::filesystem::path(windows) / "Fonts" / "segoeuib.ttf";
    if (!std::filesystem::exists(fontPath))
        fontPath = std::filesystem::path(windows) / "Fonts" / "ARIALUNI.ttf";
    std::free(windows);
    if (!std::filesystem::exists(fontPath)) return GetFontDefault();

    const char* mauChu =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789 .,():;/%|!?[]+-Ýý"
        "ÀÁÂÃÈÉÊÌÍÒÓÔÕÙÚĂĐĨŨƠƯàáâãèéêìíòóôõùúăđĩũơư"
        "ẠẢẤẦẨẪẬẮẰẲẴẶẸẺẼẾỀỂỄỆỈỊỌỎỐỒỔỖỘỚỜỞỠỢỤỦỨỪỬỮỰỲỴỶỸ"
        "ạảấầẩẫậắằẳẵặẹẻẽếềểễệỉịọỏốồổỗộớờởỡợụủứừửữựỳỵỷỹ"
        u8"\u4fe5\u8eca\u76f8\u8c61\u508c\u99ac\u70ae\u7832\u5e25\u5c07\u4ed5\u58eb\u5175\u5352";
    int soMa = 0;
    int* maChu = LoadCodepoints(mauChu, &soMa);
    Font font = LoadFontEx(fontPath.string().c_str(), choQuanCo ? 42 : 40, maChu, soMa);
    UnloadCodepoints(maChu);
    if (!IsFontValid(font)) return GetFontDefault();
    SetTextureFilter(font.texture, TEXTURE_FILTER_BILINEAR);
    soHuuFont = true;
    return font;
}
}

int Game3D::chay(bool tuChupAnhKiemThu, bool kiemThuTiengAnh, bool kiemThuMenu,
    bool kiemThuKetQua, bool kiemThuCaiDat, bool kiemThuHuongDan, int trangHuongDanKiemThu,
    int rongKiemThu, int caoKiemThu, bool kiemThuChonVan, bool kiemThuChonVanLuu,
    bool kiemThuGoiY)
{
    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_WINDOW_RESIZABLE);
    InitWindow(1280, 800, u8"Cờ Tướng");
    if (rongKiemThu > 0 && caoKiemThu > 0) SetWindowSize(rongKiemThu, caoKiemThu);
    SetExitKey(KEY_Q);
    SetTargetFPS(60);

    caiDat_.tai(duongDanCaiDat());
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
        if (van_.luu(duongDanLuu().string(), loiKiemThu))
            van_.tai(duongDanLuu().string(), loiKiemThu);
        soNuocDaPhat_ = van_.lichSu().size();
        if (kiemThuGoiY)
        {
            van_.datConTro({ 3, 2 });
            van_.xacNhan();
        }
        manHinh_ = ManHinh::TrongVan;
    }

    bool soHuuFont = false, soHuuFontQuan = false;
    Font font = taiFont(soHuuFont, false);
    Font fontQuan = taiFont(soHuuFontQuan, true);
    veManHinhDangTai(font, banDich_, 0.18f,
        tuChupAnhKiemThu && kiemThuMenu ? "loading-smoke-vi.png" : nullptr);
    TaiNguyenGame taiNguyen;
    const bool coTaiNguyen = taiNguyen.tai();
    veManHinhDangTai(font, banDich_, coTaiNguyen ? 1.0f : 0.35f);
    ManHinhMenuUi menuUi(taiNguyen);
    ManHinhVanDau vanDauUi(taiNguyen);
    ManHinhKetQua ketQuaUi;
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
        if (soHuuFontQuan) UnloadFont(fontQuan);
        if (soHuuFont) UnloadFont(font);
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
    auto apDungCaiDat = [this, &amThanh]()
    {
        banDich_.datNgonNgu(caiDat_.ngonNgu);
        amThanh.datAmLuongNhac(caiDat_.amLuongNhac, caiDat_.batNhac);
        amThanh.datAmLuongHieuUng(caiDat_.amLuongHieuUng, caiDat_.batHieuUng);
    };

    std::vector<std::filesystem::path> tepVanLuu;
    std::vector<MucVanLuu> mucVanLuu;
    int mucVanLuuChon = 0;
    bool coVanLuu = !lietKeTepLuu().empty();
    auto lamMoiDanhSachLuu = [this, &tepVanLuu, &mucVanLuu, &mucVanLuuChon, &coVanLuu]()
    {
        tepVanLuu = lietKeTepLuu();
        mucVanLuu.clear();
        for (const auto& tep : tepVanLuu)
        {
            MucVanLuu muc;
            muc.ten = tep == duongDanLuu() ?
                (banDich_.ngonNgu() == NgonNgu::TiengViet ? "Ván lưu tương thích cũ" : "Legacy compatible save") :
                tep.stem().u8string();
            BoDieuKhienVan thu;
            std::string loi;
            muc.hopLe = thu.tai(tep.string(), loi);
            if (muc.hopLe)
            {
                char chiTiet[180]{};
                std::snprintf(chiTiet, sizeof(chiTiet), "%s vs %s | %d %s | %02d:%02d",
                    thu.tenDo().c_str(), thu.tenXanh().c_str(), static_cast<int>(thu.lichSu().size()),
                    banDich_.ngonNgu() == NgonNgu::TiengViet ? "nước" : "moves",
                    static_cast<int>(thu.thoiGianDo()) / 60, static_cast<int>(thu.thoiGianDo()) % 60);
                muc.chiTiet = chiTiet;
            }
            else muc.chiTiet = banDich_.lay(KhoaChu::LoiTai);
            mucVanLuu.push_back(std::move(muc));
        }
        coVanLuu = !tepVanLuu.empty();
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
    auto luuVanMoi = [this, &thongBaoTam, &coVanLuu]()
    {
        std::string loi;
        const std::filesystem::path tep = taoTenTepLuuMoi();
        const bool daLuu = van_.luu(tep.string(), loi);
        if (daLuu) coVanLuu = true;
        thongBaoTam(banDich_.lay(daLuu ? KhoaChu::DaLuu : KhoaChu::LoiLuu));
    };
    auto kichHoatMenu = [this, &lamMoiDanhSachLuu]()
    {
        if (mucChon_ == 0) { manHinh_ = ManHinh::ChonVan; mucChon_ = 0; }
        else if (mucChon_ == 1) { lamMoiDanhSachLuu(); manHinh_ = ManHinh::ChonVanLuu; mucChon_ = 0; }
        else if (mucChon_ == 2) { manHinhTruocHuongDan_ = ManHinh::MenuChinh; manHinh_ = ManHinh::HuongDan; mucChon_ = 0; }
        else if (mucChon_ == 3) { manHinhTruocCaiDat_ = ManHinh::MenuChinh; manHinh_ = ManHinh::CaiDat; mucChon_ = 0; }
        else thoat_ = true;
    };
    auto kichHoatChonVan = [this]()
    {
        if (mucChon_ == 0)
            cheDoChon_ = cheDoChon_ == CheDoChoi::HaiNguoi ? CheDoChoi::DauMay : CheDoChoi::HaiNguoi;
        else if (mucChon_ == 1)
            cauHinhChon_ = cauHinhChon_ == CauHinhCo::TieuChuan ? CauHinhCo::ChapXeDo : CauHinhCo::TieuChuan;
        else if (mucChon_ == 2)
        {
            van_.batDauMoi(cheDoChon_, cauHinhChon_);
            van_.datTenNguoiChoi(tenDoChon_, cheDoChon_ == CheDoChoi::DauMay ?
                (banDich_.ngonNgu() == NgonNgu::TiengViet ? "MÁY" : "COMPUTER") : tenXanhChon_);
            ++theHeVan_;
            soNuocDaPhat_ = 0;
            hienLichSu_ = false;
            manHinh_ = ManHinh::TrongVan;
        }
        else { manHinh_ = ManHinh::MenuChinh; mucChon_ = 0; }
    };

    if (tuChupAnhKiemThu && kiemThuChonVanLuu) lamMoiDanhSachLuu();

    int soKhungHinh = 0;
    while (!thoat_ && !WindowShouldClose())
    {
        amThanh.capNhat();
        if (manHinh_ == ManHinh::MenuChinh)
        {
            if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) mucChon_ = (mucChon_ + 4) % 5;
            if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) mucChon_ = (mucChon_ + 1) % 5;
            if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) kichHoatMenu();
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
                    taiVan(tepVanLuu[mucVanLuuChon]);
            }
            if (IsKeyPressed(KEY_ESCAPE)) { manHinh_ = ManHinh::MenuChinh; mucChon_ = 1; }
        }
        else if (manHinh_ == ManHinh::ChonVan)
        {
            if (oNhapTen_ < 0)
            {
                if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) mucChon_ = (mucChon_ + 3) % 4;
                if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) mucChon_ = (mucChon_ + 1) % 4;
                if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) kichHoatChonVan();
                if (IsKeyPressed(KEY_ESCAPE)) { manHinh_ = ManHinh::MenuChinh; mucChon_ = 0; }
            }
        }
        else if (manHinh_ == ManHinh::TrongVan)
        {
            van_.capNhatDongHo(GetFrameTime());
            if (IsKeyPressed(KEY_F2))
            { manHinhTruocCaiDat_ = ManHinh::TrongVan; manHinh_ = ManHinh::CaiDat; caiDatUi.dongBo(caiDat_); mucChon_ = 0; }
            if (IsKeyPressed(KEY_F1))
            { manHinhTruocHuongDan_ = ManHinh::TrongVan; manHinh_ = ManHinh::HuongDan; huongDanUi.mo(); mucChon_ = 0; }
            if (IsKeyPressed(KEY_F5))
                luuVanMoi();
            if (IsKeyPressed(KEY_H)) hienLichSu_ = !hienLichSu_;
            if (!vanDauUi.dangMoModal() && IsKeyPressed(KEY_R)) vanDauUi.moXacNhanXinThua();
            if (!vanDauUi.dangMoModal() && IsKeyPressed(KEY_O)) vanDauUi.moXacNhanCauHoa();
            if (!vanDauUi.dangMoModal() && IsKeyPressed(KEY_U))
            {
                ++theHeVan_;
                if (van_.hoanNuoc()) { soNuocDaPhat_ = van_.lichSu().size(); thongBaoTam(banDich_.lay(KhoaChu::DaHoan)); }
                else thongBaoTam(banDich_.lay(KhoaChu::KhongTheHoan));
            }

            if (!van_.denLuotMay() && !vanDauUi.dangMoModal())
            {
                if (IsKeyPressed(KEY_W)) van_.diChuyenConTro(-1, 0);
                if (IsKeyPressed(KEY_S)) van_.diChuyenConTro(1, 0);
                if (IsKeyPressed(KEY_A)) van_.diChuyenConTro(0, -1);
                if (IsKeyPressed(KEY_D)) van_.diChuyenConTro(0, 1);
                if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) van_.xacNhan();
                if (IsKeyPressed(KEY_ESCAPE)) van_.boChon();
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
                nuocMay_ = std::async(std::launch::async, [ban = std::move(banSao), pheMay, theHe]() mutable
                    { return KetQuaMay{ theHe, MayTinh::chonNuocDi(std::move(ban), pheMay) }; });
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
                amThanh.phatDatQuan();
                soNuocDaPhat_ = van_.lichSu().size();
            }
            if (van_.daKetThuc()) { manHinh_ = ManHinh::KetQua; mucChon_ = 0; }
        }
        else if (manHinh_ == ManHinh::KetQua)
        {
            if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W) || IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) mucChon_ = 1 - mucChon_;
            if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER))
            {
                manHinh_ = mucChon_ == 0 ? ManHinh::ChonVan : ManHinh::MenuChinh;
                mucChon_ = 0;
            }
        }

        BeginDrawing();
        ClearBackground(Color{ 18, 18, 21, 255 });

        if (manHinh_ == ManHinh::TrongVan || manHinh_ == ManHinh::KetQua)
        {
            if (coTaiNguyen)
            {
                const auto tuongTac = vanDauUi.ve(van_, font, fontQuan, banDich_, hienLichSu_);
                if (manHinh_ == ManHinh::TrongVan && tuongTac.luuVan)
                    luuVanMoi();
                if (manHinh_ == ManHinh::TrongVan && tuongTac.doiLichSu) hienLichSu_ = !hienLichSu_;
                if (manHinh_ == ManHinh::TrongVan && tuongTac.moHuongDan)
                { manHinhTruocHuongDan_ = ManHinh::TrongVan; manHinh_ = ManHinh::HuongDan; huongDanUi.mo(); }
                if (manHinh_ == ManHinh::TrongVan && tuongTac.moCaiDat)
                { manHinhTruocCaiDat_ = ManHinh::TrongVan; manHinh_ = ManHinh::CaiDat; caiDatUi.dongBo(caiDat_); }
                if (manHinh_ == ManHinh::TrongVan && tuongTac.hoanNuoc)
                {
                    ++theHeVan_;
                    if (van_.hoanNuoc()) { soNuocDaPhat_ = van_.lichSu().size(); thongBaoTam(banDich_.lay(KhoaChu::DaHoan)); }
                    else thongBaoTam(banDich_.lay(KhoaChu::KhongTheHoan));
                }
                if (manHinh_ == ManHinh::TrongVan && tuongTac.xinThua) { ++theHeVan_; van_.xinThua(); }
                if (manHinh_ == ManHinh::TrongVan && tuongTac.chapNhanHoa) { ++theHeVan_; van_.chapNhanHoa(); }
            }
            else Ui::veChu(font, "MISSING LOCAL ASSET PACK", 390, 350, 34, RED);
        }

        if (coTaiNguyen && manHinh_ == ManHinh::MenuChinh)
        {
            if (const auto bam = menuUi.veMenuChinh(font, banDich_, mucChon_, coVanLuu))
            { mucChon_ = *bam; kichHoatMenu(); }
        }
        else if (coTaiNguyen && manHinh_ == ManHinh::ChonVanLuu)
        {
            if (const auto bam = menuUi.veChonVanLuu(font, banDich_, mucVanLuu, mucVanLuuChon))
            {
                if (*bam < 0) { manHinh_ = ManHinh::MenuChinh; mucChon_ = 1; }
                else { mucVanLuuChon = *bam; taiVan(tepVanLuu[mucVanLuuChon]); }
            }
        }
        else if (coTaiNguyen && manHinh_ == ManHinh::ChonVan)
        {
            if (const auto bam = menuUi.veChonVan(font, banDich_, mucChon_, cheDoChon_, cauHinhChon_,
                tenDoChon_, tenXanhChon_, oNhapTen_))
            { oNhapTen_ = -1; mucChon_ = *bam; kichHoatChonVan(); }
        }
        else if (coTaiNguyen && manHinh_ == ManHinh::CaiDat)
        {
            const auto tt = caiDatUi.capNhatVaVe(font, banDich_, caiDat_);
            if (tt.daThayDoi)
            {
                apDungCaiDat();
                if (!tuChupAnhKiemThu) caiDat_.luu(duongDanCaiDat());
            }
            if (tt.xemTruocHieuUng) amThanh.phatXemTruoc();
            if (tt.apDung) { caiDat_.luu(duongDanCaiDat()); thongBaoTam(banDich_.lay(KhoaChu::ApDung)); }
            if (tt.quayLai) { caiDat_.luu(duongDanCaiDat()); manHinh_ = manHinhTruocCaiDat_; }
        }
        else if (coTaiNguyen && manHinh_ == ManHinh::HuongDan)
        {
            if (huongDanUi.capNhatVaVe(font, banDich_).quayLai) manHinh_ = manHinhTruocHuongDan_;
        }

        if (manHinh_ == ManHinh::KetQua)
        {
            if (const auto bam = ketQuaUi.ve(van_, font, banDich_, mucChon_))
            {
                manHinh_ = *bam == 0 ? ManHinh::ChonVan : ManHinh::MenuChinh;
                mucChon_ = 0;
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
            const char* tenAnh = kiemThuTiengAnh ? "board-smoke-en.png" : "board-smoke-vi.png";
            if (kiemThuChonVan) tenAnh = "mode-narrow-smoke-vi.png";
            else if (kiemThuChonVanLuu) tenAnh = "save-browser-smoke-vi.png";
            else if (kiemThuGoiY) tenAnh = "moves-smoke-vi.png";
            else if (kiemThuHuongDan && rongKiemThu > 0) tenAnh = "guide-compact-smoke-vi.png";
            else if (kiemThuHuongDan)
            {
                if (trangHuongDanKiemThu == 1) tenAnh = "guide-pieces-smoke-vi.png";
                else if (trangHuongDanKiemThu == 2) tenAnh = "guide-end-smoke-vi.png";
                else if (trangHuongDanKiemThu == 3) tenAnh = "guide-controls-smoke-vi.png";
                else tenAnh = kiemThuTiengAnh ? "guide-smoke-en.png" : "guide-smoke-vi.png";
            }
            else if (kiemThuCaiDat) tenAnh = kiemThuTiengAnh ? "settings-smoke-en.png" : "settings-smoke-vi.png";
            else if (kiemThuKetQua) tenAnh = kiemThuTiengAnh ? "result-smoke-en.png" : "result-smoke-vi.png";
            else if (kiemThuMenu) tenAnh = kiemThuTiengAnh ? "menu-smoke-en.png" : "menu-smoke-vi.png";
            else if (rongKiemThu > 0) tenAnh = "board-narrow-smoke-vi.png";
            TakeScreenshot(tenAnh);
            break;
        }
    }

    if (mayDangTinh_ && nuocMay_.valid()) nuocMay_.wait();
    amThanh.dong();
    taiNguyen.giaiPhong();
    if (soHuuFontQuan) UnloadFont(fontQuan);
    if (soHuuFont) UnloadFont(font);
    CloseWindow();
    return 0;
}
