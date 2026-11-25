#include "Game3D.h"

#include "MayTinh.h"
#include "QuanCo.h"

#include <raylib.h>

#include <cmath>
#include <chrono>
#include <cstdio>
#include <future>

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
    case LoaiQuan::Xe:
        DrawCube({ p.x, p.y + 0.38f, p.z }, 0.38f, 0.25f, 0.38f, mau);
        break;
    case LoaiQuan::Voi:
        DrawSphere({ p.x, p.y + 0.39f, p.z }, 0.24f, mau);
        break;
    case LoaiQuan::Ma:
        DrawCube({ p.x + 0.08f, p.y + 0.42f, p.z }, 0.20f, 0.35f, 0.28f, mau);
        break;
    case LoaiQuan::Phao:
        DrawCylinder({ p.x, p.y + 0.35f, p.z }, 0.17f, 0.22f, 0.30f, 16, mau);
        break;
    case LoaiQuan::Tuong:
        DrawCylinder({ p.x, p.y + 0.38f, p.z }, 0.12f, 0.30f, 0.35f, 20, mau);
        break;
    case LoaiQuan::Si:
        DrawCube({ p.x, p.y + 0.37f, p.z }, 0.29f, 0.25f, 0.29f, mau);
        break;
    case LoaiQuan::Tot:
        DrawSphere({ p.x, p.y + 0.34f, p.z }, 0.18f, mau);
        break;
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
}

int Game3D::chay(bool tuChupAnhKiemThu)
{
    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_WINDOW_RESIZABLE);
    InitWindow(1280, 800, "Xianxia Xiangqi");
    SetExitKey(KEY_Q);
    SetTargetFPS(60);

    Camera3D camera{};
    camera.position = { 8.8f, 13.5f, 13.8f };
    camera.target = { 0.0f, 0.0f, 0.0f };
    camera.up = { 0.0f, 1.0f, 0.0f };
    camera.fovy = 42.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    int soKhungHinh = 0;
    while (!WindowShouldClose())
    {
        van_.capNhatDongHo(GetFrameTime());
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
            if (nuoc)
            {
                van_.thucHienNuocDi(nuoc->tu, nuoc->den);
            }
        }

        if (IsKeyPressed(KEY_W)) van_.diChuyenConTro(-1, 0);
        if (IsKeyPressed(KEY_S)) van_.diChuyenConTro(1, 0);
        if (IsKeyPressed(KEY_A)) van_.diChuyenConTro(0, -1);
        if (IsKeyPressed(KEY_D)) van_.diChuyenConTro(0, 1);
        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) van_.xacNhan();
        if (IsKeyPressed(KEY_ESCAPE)) van_.boChon();

        ViTri oChuot{};
        if (oDuoiChuot(camera, oChuot))
        {
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                van_.datConTro(oChuot);
                van_.xacNhan();
            }
        }

        BeginDrawing();
        ClearBackground(Color{ 18, 18, 21, 255 });
        BeginMode3D(camera);
        DrawPlane({ 0.0f, -0.25f, 0.0f }, { 28.0f, 28.0f }, Color{ 27, 29, 32, 255 });
        veBanCo();
        for (const auto& quan : van_.banCo().cacQuan())
        {
            veQuan(*quan);
        }

        const Vector3 conTro = toaDoTheGioi(van_.conTro(), MatBan + 0.42f);
        DrawCubeWires(conTro, 0.92f, 0.82f, 0.92f, Color{ 247, 213, 78, 255 });
        if (van_.dangChon())
        {
            const Vector3 chon = toaDoTheGioi(*van_.dangChon(), MatBan + 0.06f);
            DrawCylinderWires(chon, 0.54f, 0.54f, 0.16f, 28, WHITE);
        }
        EndMode3D();

        DrawRectangle(20, 18, 420, 96, Color{ 8, 8, 10, 205 });
        DrawText("XIANXIA XIANGQI", 38, 31, 28, RAYWHITE);
        DrawText(van_.thongBao().c_str(), 38, 67, 22, mauPhe(van_.luot()));
        DrawText("WASD: cursor  ENTER: select/move  ESC: cancel  Q: quit", 26,
            GetScreenHeight() - 38, 18, Color{ 220, 214, 199, 255 });

        char toaDo[64]{};
        std::snprintf(toaDo, sizeof(toaDo), "Intersection: (%d, %d)   Moves: %d",
            van_.conTro().hang, van_.conTro().cot, static_cast<int>(van_.lichSu().size()));
        DrawText(toaDo, GetScreenWidth() - MeasureText(toaDo, 20) - 24, 24, 20, Color{ 220, 214, 199, 255 });
        char dongHo[64]{};
        std::snprintf(dongHo, sizeof(dongHo), "RED %02d:%02d    TEAL %02d:%02d",
            static_cast<int>(van_.thoiGianDo()) / 60, static_cast<int>(van_.thoiGianDo()) % 60,
            static_cast<int>(van_.thoiGianXanh()) / 60, static_cast<int>(van_.thoiGianXanh()) % 60);
        DrawText(dongHo, GetScreenWidth() - MeasureText(dongHo, 22) - 24, 54, 22, RAYWHITE);
        EndDrawing();

        ++soKhungHinh;
        if (tuChupAnhKiemThu && soKhungHinh >= 3)
        {
            TakeScreenshot("board-smoke.png");
            break;
        }
    }

    CloseWindow();
    return 0;
}
