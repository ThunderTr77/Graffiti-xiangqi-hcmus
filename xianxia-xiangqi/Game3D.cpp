#include "Game3D.h"

#include "AmThanhGame.h"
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
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <future>
#include <string>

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
std::filesystem::path duongDanCaiDat() { return thuMucDuLieu() / "settings.cfg"; }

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
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789 .,():;/%|!?[]+-"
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
    int rongKiemThu, int caoKiemThu)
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
    if (tuChupAnhKiemThu && kiemThuHuongDan)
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
    else if (tuChupAnhKiemThu && !kiemThuMenu)
    {
        van_.batDauMoi(CheDoChoi::HaiNguoi, CauHinhCo::TieuChuan);
        van_.thucHienNuocDi({ 6, 0 }, { 5, 0 });
        van_.thucHienNuocDi({ 3, 0 }, { 4, 0 });
        van_.thucHienNuocDi({ 5, 0 }, { 4, 0 });
        std::string loiKiemThu;
        if (van_.luu(duongDanLuu().string(), loiKiemThu))
            van_.tai(duongDanLuu().string(), loiKiemThu);
        soNuocDaPhat_ = van_.lichSu().size();
        manHinh_ = ManHinh::TrongVan;
    }

    bool soHuuFont = false, soHuuFontQuan = false;
    Font font = taiFont(soHuuFont, false);
    Font fontQuan = taiFont(soHuuFontQuan, true);
    TaiNguyenGame taiNguyen;
    const bool coTaiNguyen = taiNguyen.tai();
    ManHinhMenuUi menuUi(taiNguyen);
    ManHinhVanDau vanDauUi(taiNguyen);
    ManHinhKetQua ketQuaUi;
    ManHinhCaiDat caiDatUi(taiNguyen);
    ManHinhHuongDan huongDanUi(taiNguyen);
    caiDatUi.dongBo(caiDat_);
    huongDanUi.mo();
    if (tuChupAnhKiemThu && kiemThuHuongDan) huongDanUi.datTrang(trangHuongDanKiemThu);
    if (tuChupAnhKiemThu && !kiemThuMenu && !kiemThuKetQua && !kiemThuCaiDat && !kiemThuHuongDan && !vanDauUi.tuKiemTraPicking())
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
    auto taiVan = [this, &thongBaoTam]()
    {
        if (!std::filesystem::exists(duongDanLuu()))
        {
            thongBaoTam(banDich_.lay(KhoaChu::ChuaCoVanLuu));
            return;
        }
        std::string loi;
        if (van_.tai(duongDanLuu().string(), loi))
        {
            ++theHeVan_;
            soNuocDaPhat_ = van_.lichSu().size();
            manHinh_ = van_.daKetThuc() ? ManHinh::KetQua : ManHinh::TrongVan;
            hienLichSu_ = false;
        }
        else thongBaoTam(banDich_.lay(KhoaChu::KhongTheTai));
    };
    auto kichHoatMenu = [this, &taiVan]()
    {
        if (mucChon_ == 0) { manHinh_ = ManHinh::ChonVan; mucChon_ = 0; }
        else if (mucChon_ == 1) taiVan();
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
            {
                std::string loi;
                thongBaoTam(van_.luu(duongDanLuu().string(), loi) ? banDich_.lay(KhoaChu::DaLuu) : banDich_.lay(KhoaChu::LoiLuu));
            }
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
                {
                    std::string loi;
                    thongBaoTam(van_.luu(duongDanLuu().string(), loi) ? banDich_.lay(KhoaChu::DaLuu) : banDich_.lay(KhoaChu::LoiLuu));
                }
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
            if (const auto bam = menuUi.veMenuChinh(font, banDich_, mucChon_, std::filesystem::exists(duongDanLuu())))
            { mucChon_ = *bam; kichHoatMenu(); }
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
            const char* tenAnh = kiemThuHuongDan && rongKiemThu > 0 ? "guide-compact-smoke-vi.png" :
                (kiemThuHuongDan ?
                (trangHuongDanKiemThu == 1 ? "guide-pieces-smoke-vi.png" :
                    (trangHuongDanKiemThu == 2 ? "guide-end-smoke-vi.png" :
                        (trangHuongDanKiemThu == 3 ? "guide-controls-smoke-vi.png" :
                            (kiemThuTiengAnh ? "guide-smoke-en.png" : "guide-smoke-vi.png")))) :
                (kiemThuCaiDat ?
                (kiemThuTiengAnh ? "settings-smoke-en.png" : "settings-smoke-vi.png") :
                (kiemThuKetQua ?
                (kiemThuTiengAnh ? "result-smoke-en.png" : "result-smoke-vi.png") :
                (kiemThuMenu ? (kiemThuTiengAnh ? "menu-smoke-en.png" : "menu-smoke-vi.png") :
                    (rongKiemThu > 0 ? "board-narrow-smoke-vi.png" :
                        (kiemThuTiengAnh ? "board-smoke-en.png" : "board-smoke-vi.png"))))));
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
