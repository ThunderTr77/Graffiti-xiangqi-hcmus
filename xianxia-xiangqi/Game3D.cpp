#include "Game3D.h"

#include "AmThanhGame.h"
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

void luuNgonNgu(NgonNgu ngonNgu)
{
    std::error_code loi;
    std::filesystem::create_directories(thuMucDuLieu(), loi);
    if (!loi)
    {
        std::ofstream out(duongDanCaiDat(), std::ios::trunc);
        out << (ngonNgu == NgonNgu::TiengViet ? 0 : 1) << '\n';
    }
}

NgonNgu taiNgonNgu()
{
    std::ifstream in(duongDanCaiDat());
    int ngonNgu = 0;
    return in >> ngonNgu && ngonNgu == 1 ? NgonNgu::English : NgonNgu::TiengViet;
}

Font taiFont(bool& soHuuFont)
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
    const auto fontPath = std::filesystem::path(windows) / "Fonts" / "segoeui.ttf";
    std::free(windows);
    if (!std::filesystem::exists(fontPath)) return GetFontDefault();

    const char* mauChu =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789 .,():/-!"
        "ÀÁÂÃÈÉÊÌÍÒÓÔÕÙÚĂĐĨŨƠƯàáâãèéêìíòóôõùúăđĩũơư"
        "ẠẢẤẦẨẪẬẮẰẲẴẶẸẺẼẾỀỂỄỆỈỊỌỎỐỒỔỖỘỚỜỞỠỢỤỦỨỪỬỮỰỲỴỶỸ"
        "ạảấầẩẫậắằẳẵặẹẻẽếềểễệỉịọỏốồổỗộớờởỡợụủứừửữựỳỵỷỹ";
    int soMa = 0;
    int* maChu = LoadCodepoints(mauChu, &soMa);
    Font font = LoadFontEx(fontPath.string().c_str(), 36, maChu, soMa);
    UnloadCodepoints(maChu);
    if (!IsFontValid(font)) return GetFontDefault();
    SetTextureFilter(font.texture, TEXTURE_FILTER_BILINEAR);
    soHuuFont = true;
    return font;
}
}

int Game3D::chay(bool tuChupAnhKiemThu, bool kiemThuTiengAnh, bool kiemThuMenu, bool kiemThuKetQua)
{
    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_WINDOW_RESIZABLE);
    InitWindow(1280, 800, "Xianxia Xiangqi");
    SetExitKey(KEY_Q);
    SetTargetFPS(60);

    banDich_.datNgonNgu(tuChupAnhKiemThu ?
        (kiemThuTiengAnh ? NgonNgu::English : NgonNgu::TiengViet) : taiNgonNgu());
    if (tuChupAnhKiemThu && kiemThuKetQua)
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

    bool soHuuFont = false;
    Font font = taiFont(soHuuFont);
    TaiNguyenGame taiNguyen;
    const bool coTaiNguyen = taiNguyen.tai();
    ManHinhMenuUi menuUi(taiNguyen);
    ManHinhVanDau vanDauUi(taiNguyen);
    ManHinhKetQua ketQuaUi;
    if (tuChupAnhKiemThu && !kiemThuMenu && !kiemThuKetQua && !vanDauUi.tuKiemTraPicking())
    {
        TraceLog(LOG_ERROR, "Board picking self-check failed at a corner or river intersection.");
        taiNguyen.giaiPhong();
        if (soHuuFont) UnloadFont(font);
        CloseWindow();
        return 3;
    }
    AmThanhGame amThanh;
    amThanh.khoiTao();

    auto thongBaoTam = [this](const char* text)
    {
        thongBaoUi_ = text;
        hetHanThongBao_ = GetTime() + 3.5;
    };
    auto doiNgonNgu = [this]()
    {
        banDich_.doiNgonNgu();
        luuNgonNgu(banDich_.ngonNgu());
    };
    auto taiVan = [this, &thongBaoTam]()
    {
        std::string loi;
        if (van_.tai(duongDanLuu().string(), loi))
        {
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
        else if (mucChon_ == 2) { manHinhTruocCaiDat_ = ManHinh::MenuChinh; manHinh_ = ManHinh::CaiDat; mucChon_ = 0; }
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
            soNuocDaPhat_ = 0;
            hienLichSu_ = false;
            manHinh_ = ManHinh::TrongVan;
        }
        else { manHinh_ = ManHinh::MenuChinh; mucChon_ = 0; }
    };

    int soKhungHinh = 0;
    while (!thoat_ && !WindowShouldClose())
    {
        if (manHinh_ == ManHinh::MenuChinh)
        {
            if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) mucChon_ = (mucChon_ + 3) % 4;
            if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) mucChon_ = (mucChon_ + 1) % 4;
            if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) kichHoatMenu();
        }
        else if (manHinh_ == ManHinh::ChonVan)
        {
            if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) mucChon_ = (mucChon_ + 3) % 4;
            if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) mucChon_ = (mucChon_ + 1) % 4;
            if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) kichHoatChonVan();
            if (IsKeyPressed(KEY_ESCAPE)) { manHinh_ = ManHinh::MenuChinh; mucChon_ = 0; }
        }
        else if (manHinh_ == ManHinh::CaiDat)
        {
            if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W) || IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) mucChon_ = 1 - mucChon_;
            if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER))
            {
                if (mucChon_ == 0) doiNgonNgu();
                else { manHinh_ = manHinhTruocCaiDat_; mucChon_ = 0; }
            }
            if (IsKeyPressed(KEY_ESCAPE)) { manHinh_ = manHinhTruocCaiDat_; mucChon_ = 0; }
        }
        else if (manHinh_ == ManHinh::TrongVan)
        {
            van_.capNhatDongHo(GetFrameTime());
            if (IsKeyPressed(KEY_F2)) { manHinhTruocCaiDat_ = ManHinh::TrongVan; manHinh_ = ManHinh::CaiDat; mucChon_ = 0; }
            if (IsKeyPressed(KEY_F5))
            {
                std::string loi;
                thongBaoTam(van_.luu(duongDanLuu().string(), loi) ? banDich_.lay(KhoaChu::DaLuu) : banDich_.lay(KhoaChu::LoiLuu));
            }
            if (IsKeyPressed(KEY_H)) hienLichSu_ = !hienLichSu_;

            if (!van_.denLuotMay())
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
                nuocMay_ = std::async(std::launch::async, [ban = std::move(banSao), pheMay]() mutable
                    { return MayTinh::chonNuocDi(std::move(ban), pheMay); });
                mayDangTinh_ = true;
            }
            if (mayDangTinh_ && nuocMay_.wait_for(std::chrono::seconds(0)) == std::future_status::ready)
            {
                const auto nuoc = nuocMay_.get();
                mayDangTinh_ = false;
                if (nuoc) van_.thucHienNuocDi(nuoc->tu, nuoc->den);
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
                const auto tuongTac = vanDauUi.ve(van_, font, banDich_, hienLichSu_);
                if (manHinh_ == ManHinh::TrongVan && tuongTac.luuVan)
                {
                    std::string loi;
                    thongBaoTam(van_.luu(duongDanLuu().string(), loi) ? banDich_.lay(KhoaChu::DaLuu) : banDich_.lay(KhoaChu::LoiLuu));
                }
                if (manHinh_ == ManHinh::TrongVan && tuongTac.doiLichSu) hienLichSu_ = !hienLichSu_;
            }
            else Ui::veChu(font, "MISSING LOCAL ASSET PACK", 390, 350, 34, RED);
        }

        if (coTaiNguyen && manHinh_ == ManHinh::MenuChinh)
        {
            if (const auto bam = menuUi.veMenuChinh(font, banDich_, mucChon_)) { mucChon_ = *bam; kichHoatMenu(); }
        }
        else if (coTaiNguyen && manHinh_ == ManHinh::ChonVan)
        {
            if (const auto bam = menuUi.veChonVan(font, banDich_, mucChon_, cheDoChon_, cauHinhChon_)) { mucChon_ = *bam; kichHoatChonVan(); }
        }
        else if (coTaiNguyen && manHinh_ == ManHinh::CaiDat)
        {
            if (const auto bam = menuUi.veCaiDat(font, banDich_, mucChon_))
            {
                if (*bam == 0) { mucChon_ = 0; doiNgonNgu(); }
                else { manHinh_ = manHinhTruocCaiDat_; mucChon_ = 0; }
            }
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
            const char* tenAnh = kiemThuKetQua ?
                (kiemThuTiengAnh ? "result-smoke-en.png" : "result-smoke-vi.png") :
                (kiemThuMenu ? (kiemThuTiengAnh ? "menu-smoke-en.png" : "menu-smoke-vi.png") :
                    (kiemThuTiengAnh ? "board-smoke-en.png" : "board-smoke-vi.png"));
            TakeScreenshot(tenAnh);
            break;
        }
    }

    if (mayDangTinh_ && nuocMay_.valid()) nuocMay_.wait();
    amThanh.dong();
    taiNguyen.giaiPhong();
    if (soHuuFont) UnloadFont(font);
    CloseWindow();
    return 0;
}
