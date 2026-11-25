#include "Game3D.h"

#include "MayTinh.h"
#include "QuanCo.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <future>
#include <string>
#include <vector>

namespace
{
constexpr float KhoangCach = 1.15f;
constexpr float MatBan = 0.24f;

Vector3 toaDoTheGioi(ViTri viTri, float y = MatBan)
{
    return {
        (viTri.cot - 4.0f) * KhoangCach,
        y,
        (viTri.hang - 4.5f) * KhoangCach
    };
}

Color mauPhe(Phe phe)
{
    return phe == Phe::Do ? Color{ 226, 52, 47, 255 } : Color{ 30, 205, 184, 255 };
}

void veBanCo()
{
    const float rong = (BanCo::SoCot - 1) * KhoangCach + 0.9f;
    const float dai = (BanCo::SoHang - 1) * KhoangCach + 0.9f;
    DrawCube({ 0.0f, 0.0f, 0.0f }, rong, 0.45f, dai, Color{ 71, 57, 49, 255 });
    DrawCube({ 0.0f, MatBan - 0.05f, 0.0f }, rong - 0.18f, 0.12f, dai - 0.18f, Color{ 202, 180, 132, 255 });

    const Color duong{ 60, 44, 35, 255 };
    for (int hang = 0; hang < BanCo::SoHang; ++hang)
    {
        DrawLine3D(toaDoTheGioi({ hang, 0 }, MatBan + 0.02f),
            toaDoTheGioi({ hang, 8 }, MatBan + 0.02f), duong);
    }
    for (int cot = 0; cot < BanCo::SoCot; ++cot)
    {
        if (cot == 0 || cot == 8)
        {
            DrawLine3D(toaDoTheGioi({ 0, cot }, MatBan + 0.02f),
                toaDoTheGioi({ 9, cot }, MatBan + 0.02f), duong);
        }
        else
        {
            DrawLine3D(toaDoTheGioi({ 0, cot }, MatBan + 0.02f),
                toaDoTheGioi({ 4, cot }, MatBan + 0.02f), duong);
            DrawLine3D(toaDoTheGioi({ 5, cot }, MatBan + 0.02f),
                toaDoTheGioi({ 9, cot }, MatBan + 0.02f), duong);
        }
    }

    DrawLine3D(toaDoTheGioi({ 0, 3 }, MatBan + 0.025f), toaDoTheGioi({ 2, 5 }, MatBan + 0.025f), duong);
    DrawLine3D(toaDoTheGioi({ 0, 5 }, MatBan + 0.025f), toaDoTheGioi({ 2, 3 }, MatBan + 0.025f), duong);
    DrawLine3D(toaDoTheGioi({ 7, 3 }, MatBan + 0.025f), toaDoTheGioi({ 9, 5 }, MatBan + 0.025f), duong);
    DrawLine3D(toaDoTheGioi({ 7, 5 }, MatBan + 0.025f), toaDoTheGioi({ 9, 3 }, MatBan + 0.025f), duong);

    DrawCube({ 0.0f, MatBan + 0.01f, 0.0f }, rong - 0.25f, 0.02f, KhoangCach * 0.78f,
        Color{ 31, 127, 139, 90 });
}

void veQuan(const QuanCo& quan)
{
    const Vector3 p = toaDoTheGioi(quan.viTri(), MatBan + 0.08f);
    const Color mau = mauPhe(quan.phe());
    DrawCylinder(p, 0.40f, 0.44f, 0.26f, 24, Color{ 35, 31, 31, 255 });
    DrawCylinder({ p.x, p.y + 0.18f, p.z }, 0.34f, 0.39f, 0.12f, 24, mau);

    switch (quan.loai())
    {
    case LoaiQuan::Xe: DrawCube({ p.x, p.y + 0.38f, p.z }, 0.38f, 0.25f, 0.38f, mau); break;
    case LoaiQuan::Voi: DrawSphere({ p.x, p.y + 0.39f, p.z }, 0.24f, mau); break;
    case LoaiQuan::Ma: DrawCube({ p.x + 0.08f, p.y + 0.42f, p.z }, 0.20f, 0.35f, 0.28f, mau); break;
    case LoaiQuan::Phao: DrawCylinder({ p.x, p.y + 0.35f, p.z }, 0.17f, 0.22f, 0.30f, 16, mau); break;
    case LoaiQuan::Tuong: DrawCylinder({ p.x, p.y + 0.38f, p.z }, 0.12f, 0.30f, 0.35f, 20, mau); break;
    case LoaiQuan::Si: DrawCube({ p.x, p.y + 0.37f, p.z }, 0.29f, 0.25f, 0.29f, mau); break;
    case LoaiQuan::Tot: DrawSphere({ p.x, p.y + 0.34f, p.z }, 0.18f, mau); break;
    }
}

bool oDuoiChuot(Camera3D camera, ViTri& ketQua)
{
    const Ray ray = GetMouseRay(GetMousePosition(), camera);
    if (std::abs(ray.direction.y) < 0.0001f)
    {
        return false;
    }
    const float t = (MatBan - ray.position.y) / ray.direction.y;
    if (t <= 0.0f)
    {
        return false;
    }
    const Vector3 hit{
        ray.position.x + ray.direction.x * t,
        MatBan,
        ray.position.z + ray.direction.z * t
    };
    const int cot = static_cast<int>(std::round(hit.x / KhoangCach + 4.0f));
    const int hang = static_cast<int>(std::round(hit.z / KhoangCach + 4.5f));
    if (hang < 0 || hang >= BanCo::SoHang || cot < 0 || cot >= BanCo::SoCot)
    {
        return false;
    }
    const Vector3 tam = toaDoTheGioi({ hang, cot });
    if (std::abs(hit.x - tam.x) > KhoangCach * 0.48f || std::abs(hit.z - tam.z) > KhoangCach * 0.48f)
    {
        return false;
    }
    ketQua = { hang, cot };
    return true;
}

void veChu(Font font, const char* text, float x, float y, float size, Color color)
{
    DrawTextEx(font, text, { x, y }, size, size * 0.035f, color);
}

float rongChu(Font font, const char* text, float size)
{
    return MeasureTextEx(font, text, size, size * 0.035f).x;
}

bool veNut(Font font, Rectangle rect, const char* text, bool dangChon, Color mauNhan)
{
    const bool hover = CheckCollisionPointRec(GetMousePosition(), rect);
    const Color nen = dangChon || hover ? Color{ 48, 48, 53, 245 } : Color{ 27, 27, 31, 235 };
    DrawRectangleRounded(rect, 0.14f, 8, nen);
    DrawRectangleRoundedLinesEx(rect, 0.14f, 8, dangChon ? 3.0f : 1.5f, dangChon ? mauNhan : Color{ 105, 105, 110, 255 });
    const float size = 25.0f;
    veChu(font, text, rect.x + (rect.width - rongChu(font, text, size)) * 0.5f,
        rect.y + (rect.height - size) * 0.48f, size, RAYWHITE);
    return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

std::filesystem::path thuMucDuLieu()
{
    char* local = nullptr;
    std::size_t doDai = 0;
    _dupenv_s(&local, &doDai, "LOCALAPPDATA");
    if (local != nullptr && doDai > 1)
    {
        const std::filesystem::path ketQua = std::filesystem::path(local) / "XianxiaXiangqi";
        std::free(local);
        return ketQua;
    }
    std::free(local);
    return std::filesystem::current_path() / "XianxiaXiangqiData";
}

std::filesystem::path duongDanLuu()
{
    return thuMucDuLieu() / "savegame.txt";
}

std::filesystem::path duongDanCaiDat()
{
    return thuMucDuLieu() / "settings.cfg";
}

void luuNgonNgu(NgonNgu ngonNgu)
{
    std::error_code ec;
    std::filesystem::create_directories(thuMucDuLieu(), ec);
    if (!ec)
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
    if (windows == nullptr || doDai <= 1)
    {
        std::free(windows);
        return GetFontDefault();
    }
    const std::filesystem::path fontPath = std::filesystem::path(windows) / "Fonts" / "segoeui.ttf";
    std::free(windows);
    if (!std::filesystem::exists(fontPath))
    {
        return GetFontDefault();
    }
    const char* mauChu =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789 .,():/-!"
        "ÀÁÂÃÈÉÊÌÍÒÓÔÕÙÚĂĐĨŨƠƯàáâãèéêìíòóôõùúăđĩũơư"
        "ẠẢẤẦẨẪẬẮẰẲẴẶẸẺẼỀỀỂỄỆỈỊỌỎỐỒỔỖỘỚỜỞỠỢỤỦỨỪỬỮỰỲỴỶỸ"
        "ạảấầẩẫậắằẳẵặẹẻẽềểễệỉịọỏốồổỗộớờởỡợụủứừửữựỳỵỷỹ";
    int soMa = 0;
    int* maChu = LoadCodepoints(mauChu, &soMa);
    Font font = LoadFontEx(fontPath.string().c_str(), 36, maChu, soMa);
    UnloadCodepoints(maChu);
    if (!IsFontValid(font))
    {
        return GetFontDefault();
    }
    SetTextureFilter(font.texture, TEXTURE_FILTER_BILINEAR);
    soHuuFont = true;
    return font;
}

Sound taoTiengDatQuan(bool& hopLe)
{
    hopLe = false;
    constexpr unsigned int tanSo = 44100;
    constexpr unsigned int soMau = 3200;
    std::vector<float> mau(soMau);
    unsigned int nhieu = 0x12345678u;
    for (unsigned int i = 0; i < soMau; ++i)
    {
        const float t = static_cast<float>(i) / static_cast<float>(tanSo);
        nhieu = nhieu * 1664525u + 1013904223u;
        const float hat = static_cast<float>((nhieu >> 16) & 0x7fff) / 16384.0f - 1.0f;
        const float vo = std::exp(-58.0f * t);
        mau[i] = vo * (0.64f * std::sin(2.0f * PI * 620.0f * t) +
            0.24f * std::sin(2.0f * PI * 1180.0f * t) + 0.12f * hat);
    }
    Wave wave{};
    wave.frameCount = soMau;
    wave.sampleRate = tanSo;
    wave.sampleSize = 32;
    wave.channels = 1;
    wave.data = mau.data();
    Sound sound = LoadSoundFromWave(wave);
    hopLe = IsSoundValid(sound);
    return sound;
}

const char* tenQuanUi(LoaiQuan loai, NgonNgu ngonNgu)
{
    if (ngonNgu == NgonNgu::English)
    {
        return tenLoaiQuan(loai);
    }
    switch (loai)
    {
    case LoaiQuan::Xe: return "Xe";
    case LoaiQuan::Voi: return "Voi";
    case LoaiQuan::Ma: return "Mã";
    case LoaiQuan::Phao: return "Pháo";
    case LoaiQuan::Tuong: return "Tướng";
    case LoaiQuan::Si: return "Sĩ";
    case LoaiQuan::Tot: return "Tốt";
    }
    return "Quân";
}

const char* tenQuanBiAnUi(const std::string& ten, NgonNgu ngonNgu)
{
    for (int i = 0; i <= static_cast<int>(LoaiQuan::Tot); ++i)
    {
        const LoaiQuan loai = static_cast<LoaiQuan>(i);
        if (ten == tenLoaiQuan(loai))
        {
            return tenQuanUi(loai, ngonNgu);
        }
    }
    return "";
}
}

int Game3D::chay(bool tuChupAnhKiemThu, bool kiemThuTiengAnh, bool kiemThuMenu)
{
    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_WINDOW_RESIZABLE);
    InitWindow(1280, 800, "Xianxia Xiangqi");
    SetExitKey(KEY_Q);
    SetTargetFPS(60);

    banDich_.datNgonNgu(tuChupAnhKiemThu ?
        (kiemThuTiengAnh ? NgonNgu::English : NgonNgu::TiengViet) : taiNgonNgu());
    if (tuChupAnhKiemThu && !kiemThuMenu)
    {
        van_.batDauMoi(CheDoChoi::HaiNguoi, CauHinhCo::TieuChuan);
        van_.thucHienNuocDi({ 6, 0 }, { 5, 0 });
        manHinh_ = ManHinh::TrongVan;
    }

    bool soHuuFont = false;
    Font font = taiFont(soHuuFont);
    InitAudioDevice();
    bool coTiengDatQuan = false;
    Sound tiengDatQuan{};
    if (IsAudioDeviceReady())
    {
        tiengDatQuan = taoTiengDatQuan(coTiengDatQuan);
    }

    Camera3D camera{};
    camera.position = { 8.8f, 13.5f, 13.8f };
    camera.target = { 0.0f, 0.0f, 0.0f };
    camera.up = { 0.0f, 1.0f, 0.0f };
    camera.fovy = 42.0f;
    camera.projection = CAMERA_PERSPECTIVE;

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
        else
        {
            thongBaoTam(banDich_.lay(KhoaChu::KhongTheTai));
        }
    };

    auto kichHoatMenu = [this, &taiVan]()
    {
        if (mucChon_ == 0)
        {
            manHinh_ = ManHinh::ChonVan;
            mucChon_ = 0;
        }
        else if (mucChon_ == 1)
        {
            taiVan();
        }
        else if (mucChon_ == 2)
        {
            manHinhTruocCaiDat_ = ManHinh::MenuChinh;
            manHinh_ = ManHinh::CaiDat;
            mucChon_ = 0;
        }
        else
        {
            thoat_ = true;
        }
    };

    auto kichHoatChonVan = [this]()
    {
        if (mucChon_ == 0)
        {
            cheDoChon_ = cheDoChon_ == CheDoChoi::HaiNguoi ? CheDoChoi::DauMay : CheDoChoi::HaiNguoi;
        }
        else if (mucChon_ == 1)
        {
            cauHinhChon_ = cauHinhChon_ == CauHinhCo::TieuChuan ? CauHinhCo::ChapXeDo : CauHinhCo::TieuChuan;
        }
        else if (mucChon_ == 2)
        {
            van_.batDauMoi(cheDoChon_, cauHinhChon_);
            soNuocDaPhat_ = 0;
            hienLichSu_ = false;
            manHinh_ = ManHinh::TrongVan;
        }
        else
        {
            manHinh_ = ManHinh::MenuChinh;
            mucChon_ = 0;
        }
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
            if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W) || IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S))
                mucChon_ = 1 - mucChon_;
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
            if (IsKeyPressed(KEY_F2))
            {
                manHinhTruocCaiDat_ = ManHinh::TrongVan;
                manHinh_ = ManHinh::CaiDat;
                mucChon_ = 0;
            }
            if (IsKeyPressed(KEY_F5))
            {
                std::string loi;
                thongBaoTam(van_.luu(duongDanLuu().string(), loi) ?
                    banDich_.lay(KhoaChu::DaLuu) : banDich_.lay(KhoaChu::LoiLuu));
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
                if (oDuoiChuot(camera, oChuot) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
                {
                    van_.datConTro(oChuot);
                    van_.xacNhan();
                }
            }

            if (van_.denLuotMay() && !mayDangTinh_)
            {
                BanCo banSao = van_.banCo();
                const Phe pheMay = van_.luot();
                nuocMay_ = std::async(std::launch::async,
                    [ban = std::move(banSao), pheMay]() mutable
                    {
                        return MayTinh::chonNuocDi(std::move(ban), pheMay);
                    });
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
                if (coTiengDatQuan) PlaySound(tiengDatQuan);
                soNuocDaPhat_ = van_.lichSu().size();
            }
            if (van_.daKetThuc())
            {
                manHinh_ = ManHinh::KetQua;
                mucChon_ = 0;
            }
        }
        else if (manHinh_ == ManHinh::KetQua)
        {
            if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W) || IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S))
                mucChon_ = 1 - mucChon_;
            if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER))
            {
                if (mucChon_ == 0)
                {
                    manHinh_ = ManHinh::ChonVan;
                    mucChon_ = 0;
                }
                else
                {
                    manHinh_ = ManHinh::MenuChinh;
                    mucChon_ = 0;
                }
            }
        }

        BeginDrawing();
        ClearBackground(Color{ 18, 18, 21, 255 });

        const bool hienBan = manHinh_ == ManHinh::TrongVan || manHinh_ == ManHinh::KetQua;
        if (hienBan)
        {
            BeginMode3D(camera);
            DrawPlane({ 0.0f, -0.25f, 0.0f }, { 28.0f, 28.0f }, Color{ 27, 29, 32, 255 });
            veBanCo();

            if (!van_.lichSu().empty())
            {
                const NuocDi& cuoi = van_.lichSu().back();
                DrawCubeWires(toaDoTheGioi(cuoi.tu, MatBan + 0.16f), 0.82f, 0.26f, 0.82f, Color{ 246, 165, 56, 255 });
                DrawCubeWires(toaDoTheGioi(cuoi.den, MatBan + 0.16f), 0.90f, 0.30f, 0.90f, Color{ 246, 165, 56, 255 });
            }
            for (const auto& quan : van_.banCo().cacQuan()) veQuan(*quan);

            if (van_.dangChon())
            {
                DrawCylinderWires(toaDoTheGioi(*van_.dangChon(), MatBan + 0.06f), 0.54f, 0.54f, 0.16f, 28, WHITE);
            }
            const Vector3 conTro = toaDoTheGioi(van_.conTro(), MatBan + 0.42f);
            DrawCubeWires(conTro, 0.92f, 0.82f, 0.92f, Color{ 247, 213, 78, 255 });

            if (!van_.daKetThuc() && van_.banCo().dangBiChieu(van_.luot()))
            {
                for (const auto& quan : van_.banCo().cacQuan())
                {
                    if (quan->phe() == van_.luot() && quan->loai() == LoaiQuan::Tuong)
                    {
                        DrawCubeWires(toaDoTheGioi(quan->viTri(), MatBan + 0.46f), 1.05f, 0.94f, 1.05f, YELLOW);
                    }
                }
            }
            EndMode3D();

            DrawRectangle(18, 16, 410, 112, Color{ 8, 8, 10, 218 });
            veChu(font, banDich_.lay(KhoaChu::TieuDe), 34, 27, 25, RAYWHITE);
            const char* trangThai = van_.denLuotMay() ? banDich_.lay(KhoaChu::DangTinh) :
                (van_.luot() == Phe::Do ? banDich_.lay(KhoaChu::LuotDo) : banDich_.lay(KhoaChu::LuotXanh));
            if (van_.thongBao() == "Invalid move") trangThai = banDich_.lay(KhoaChu::NuocSai);
            else if (van_.thongBao().find("selected") != std::string::npos) trangThai = banDich_.lay(KhoaChu::DaChon);
            else if (van_.thongBao().find("Check -") != std::string::npos) trangThai = banDich_.lay(KhoaChu::Chieu);
            veChu(font, trangThai, 34, 65, 23, mauPhe(van_.luot()));

            char dongHo[64]{};
            const char* doLabel = banDich_.ngonNgu() == NgonNgu::TiengViet ? "ĐỎ" : "RED";
            const char* xanhLabel = banDich_.ngonNgu() == NgonNgu::TiengViet ? "XANH" : "TEAL";
            std::snprintf(dongHo, sizeof(dongHo), "%s %02d:%02d    %s %02d:%02d", doLabel,
                static_cast<int>(van_.thoiGianDo()) / 60, static_cast<int>(van_.thoiGianDo()) % 60, xanhLabel,
                static_cast<int>(van_.thoiGianXanh()) / 60, static_cast<int>(van_.thoiGianXanh()) % 60);
            veChu(font, dongHo, GetScreenWidth() - rongChu(font, dongHo, 22) - 22, 20, 22, RAYWHITE);
            veChu(font, banDich_.lay(KhoaChu::HuongDan), 20, static_cast<float>(GetScreenHeight() - 55), 18, Color{ 222, 216, 201, 255 });
            veChu(font, banDich_.lay(KhoaChu::MoCaiDat), 20, static_cast<float>(GetScreenHeight() - 31), 17, Color{ 160, 160, 164, 255 });

            if (hienLichSu_)
            {
                const Rectangle panel{ static_cast<float>(GetScreenWidth() - 365), 90.0f, 345.0f, 520.0f };
                DrawRectangleRounded(panel, 0.05f, 8, Color{ 10, 10, 13, 235 });
                veChu(font, banDich_.lay(KhoaChu::LichSu), panel.x + 18, panel.y + 16, 25, RAYWHITE);
                const auto& lichSu = van_.lichSu();
                if (lichSu.empty())
                {
                    veChu(font, banDich_.lay(KhoaChu::ChuaCoNuoc), panel.x + 18, panel.y + 58, 19, GRAY);
                }
                const std::size_t batDau = lichSu.size() > 12 ? lichSu.size() - 12 : 0;
                float y = panel.y + 58;
                for (std::size_t i = batDau; i < lichSu.size(); ++i)
                {
                    const NuocDi& nuoc = lichSu[i];
                    const char* biAn = tenQuanBiAnUi(nuoc.quanBiAn, banDich_.ngonNgu());
                    char dong[160]{};
                    std::snprintf(dong, sizeof(dong), "%d. %s (%d,%d)-(%d,%d)%s%s",
                        static_cast<int>(i + 1), tenQuanUi(nuoc.loaiQuan, banDich_.ngonNgu()),
                        nuoc.tu.hang, nuoc.tu.cot, nuoc.den.hang, nuoc.den.cot,
                        nuoc.quanBiAn.empty() ? "" : " x ", biAn);
                    veChu(font, dong, panel.x + 18, y, 18, nuoc.phe == Phe::Do ? mauPhe(Phe::Do) : mauPhe(Phe::Xanh));
                    y += 34.0f;
                }
            }

            if (manHinh_ == ManHinh::TrongVan)
            {
                if (veNut(font, { 20, 140, 176, 42 }, banDich_.lay(KhoaChu::LuuVan), false, mauPhe(Phe::Do)))
                {
                    std::string loi;
                    thongBaoTam(van_.luu(duongDanLuu().string(), loi) ?
                        banDich_.lay(KhoaChu::DaLuu) : banDich_.lay(KhoaChu::LoiLuu));
                }
                if (veNut(font, { 20, 190, 176, 42 },
                    banDich_.lay(hienLichSu_ ? KhoaChu::AnLichSu : KhoaChu::LichSu), false, mauPhe(Phe::Xanh)))
                {
                    hienLichSu_ = !hienLichSu_;
                }
            }
        }

        if (manHinh_ == ManHinh::MenuChinh || manHinh_ == ManHinh::ChonVan || manHinh_ == ManHinh::CaiDat)
        {
            DrawRectangleGradientV(0, 0, GetScreenWidth(), GetScreenHeight(), Color{ 17, 17, 20, 255 }, Color{ 7, 8, 10, 255 });
            DrawCircleGradient({ static_cast<float>(GetScreenWidth()) / 4.0f, static_cast<float>(GetScreenHeight()) / 2.0f },
                330.0f, Color{ 126, 28, 31, 95 }, BLANK);
            DrawCircleGradient({ static_cast<float>(GetScreenWidth()) * 3.0f / 4.0f, static_cast<float>(GetScreenHeight()) / 2.0f },
                330.0f, Color{ 16, 115, 111, 85 }, BLANK);
            veChu(font, banDich_.lay(KhoaChu::TieuDe),
                (GetScreenWidth() - rongChu(font, banDich_.lay(KhoaChu::TieuDe), 46)) * 0.5f, 105, 46, RAYWHITE);

            const float x = GetScreenWidth() * 0.5f - 235.0f;
            if (manHinh_ == ManHinh::MenuChinh)
            {
                const KhoaChu nhan[] = { KhoaChu::VanMoi, KhoaChu::TaiVan, KhoaChu::CaiDat, KhoaChu::Thoat };
                for (int i = 0; i < 4; ++i)
                {
                    if (veNut(font, { x, 255.0f + i * 76.0f, 470.0f, 58.0f }, banDich_.lay(nhan[i]), mucChon_ == i,
                        i % 2 == 0 ? mauPhe(Phe::Do) : mauPhe(Phe::Xanh)))
                    {
                        mucChon_ = i;
                        kichHoatMenu();
                    }
                }
            }
            else if (manHinh_ == ManHinh::ChonVan)
            {
                const char* mode = cheDoChon_ == CheDoChoi::HaiNguoi ? banDich_.lay(KhoaChu::HaiNguoi) : banDich_.lay(KhoaChu::DauMay);
                const char* setup = cauHinhChon_ == CauHinhCo::TieuChuan ? banDich_.lay(KhoaChu::CoTieuChuan) : banDich_.lay(KhoaChu::CoChap);
                const char* nhan[] = { mode, setup, banDich_.lay(KhoaChu::BatDau), banDich_.lay(KhoaChu::QuayLai) };
                for (int i = 0; i < 4; ++i)
                {
                    if (veNut(font, { x, 238.0f + i * 76.0f, 470.0f, 58.0f }, nhan[i], mucChon_ == i,
                        i < 2 ? mauPhe(Phe::Xanh) : mauPhe(Phe::Do)))
                    {
                        mucChon_ = i;
                        kichHoatChonVan();
                    }
                }
                if (cauHinhChon_ == CauHinhCo::ChapXeDo)
                {
                    veChu(font, banDich_.lay(KhoaChu::PheChap),
                        (GetScreenWidth() - rongChu(font, banDich_.lay(KhoaChu::PheChap), 19)) * 0.5f,
                        560, 19, Color{ 245, 185, 94, 255 });
                }
            }
            else
            {
                std::string ngonNgu = std::string(banDich_.lay(KhoaChu::NgonNgu)) + ": " +
                    banDich_.lay(banDich_.ngonNgu() == NgonNgu::TiengViet ? KhoaChu::TiengViet : KhoaChu::English);
                if (veNut(font, { x, 285, 470, 62 }, ngonNgu.c_str(), mucChon_ == 0, mauPhe(Phe::Xanh)))
                {
                    mucChon_ = 0;
                    doiNgonNgu();
                }
                if (veNut(font, { x, 365, 470, 62 }, banDich_.lay(KhoaChu::QuayLai), mucChon_ == 1, mauPhe(Phe::Do)))
                {
                    manHinh_ = manHinhTruocCaiDat_;
                    mucChon_ = 0;
                }
            }
        }

        if (manHinh_ == ManHinh::KetQua)
        {
            DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Color{ 0, 0, 0, 165 });
            const Rectangle hop{ GetScreenWidth() * 0.5f - 280.0f, 185.0f, 560.0f, 390.0f };
            DrawRectangleRounded(hop, 0.08f, 10, Color{ 18, 18, 22, 248 });
            const char* ketQua = van_.ketQua() == KetQuaVan::DoThang ? banDich_.lay(KhoaChu::DoThang) : banDich_.lay(KhoaChu::XanhThang);
            veChu(font, ketQua, (GetScreenWidth() - rongChu(font, ketQua, 40)) * 0.5f, 235, 40,
                van_.ketQua() == KetQuaVan::DoThang ? mauPhe(Phe::Do) : mauPhe(Phe::Xanh));
            const char* lyDo = van_.thongBao() == "Checkmate" ? banDich_.lay(KhoaChu::ChieuHet) :
                (van_.thongBao() == "No legal moves" ? banDich_.lay(KhoaChu::HetNuoc) :
                    (van_.thongBao() == "Time expired" ? banDich_.lay(KhoaChu::HetGio) : ""));
            veChu(font, lyDo, (GetScreenWidth() - rongChu(font, lyDo, 23)) * 0.5f, 294, 23, LIGHTGRAY);
            const float bx = GetScreenWidth() * 0.5f - 205.0f;
            if (veNut(font, { bx, 365, 410, 60 }, banDich_.lay(KhoaChu::ChoiLai), mucChon_ == 0, mauPhe(Phe::Do)))
            {
                manHinh_ = ManHinh::ChonVan;
                mucChon_ = 0;
            }
            if (veNut(font, { bx, 443, 410, 60 }, banDich_.lay(KhoaChu::VeMenu), mucChon_ == 1, mauPhe(Phe::Xanh)))
            {
                manHinh_ = ManHinh::MenuChinh;
                mucChon_ = 0;
            }
        }

        if (!thongBaoUi_.empty() && GetTime() < hetHanThongBao_)
        {
            const float size = 21.0f;
            const float width = rongChu(font, thongBaoUi_.c_str(), size) + 42.0f;
            const Rectangle toast{ (GetScreenWidth() - width) * 0.5f, GetScreenHeight() - 105.0f, width, 48.0f };
            DrawRectangleRounded(toast, 0.2f, 8, Color{ 20, 20, 24, 245 });
            veChu(font, thongBaoUi_.c_str(), toast.x + 21, toast.y + 12, size, RAYWHITE);
        }
        else if (GetTime() >= hetHanThongBao_)
        {
            thongBaoUi_.clear();
        }

        EndDrawing();

        ++soKhungHinh;
        if (tuChupAnhKiemThu && soKhungHinh >= 3)
        {
            const char* tenAnh = kiemThuMenu ?
                (kiemThuTiengAnh ? "menu-smoke-en.png" : "menu-smoke-vi.png") :
                (kiemThuTiengAnh ? "board-smoke-en.png" : "board-smoke-vi.png");
            TakeScreenshot(tenAnh);
            break;
        }
    }

    if (mayDangTinh_ && nuocMay_.valid()) nuocMay_.wait();
    if (coTiengDatQuan) UnloadSound(tiengDatQuan);
    if (IsAudioDeviceReady()) CloseAudioDevice();
    if (soHuuFont) UnloadFont(font);
    CloseWindow();
    return 0;
}
