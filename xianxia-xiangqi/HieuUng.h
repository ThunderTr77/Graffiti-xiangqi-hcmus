#pragma once

#include "GameTypes.h"

#include <raylib.h>

#include <string>
#include <vector>

enum class KieuHieuUngKetQua
{
    Thang,
    Thua,
    Hoa
};

class HieuUng
{
public:
    void batDauAnQuan(Vector2 viTri, Phe phe);
    void batDauChieu(Vector2 viTriTuong);
    void batDauKetQua(KieuHieuUngKetQua kieu, std::string nhanKetQua,
        std::string tenNguoiChoi, Texture2D avatar = {});
    void capNhat(float deltaGiay);
    Vector2 doRungManHinh() const;
    void veTrenBanCo() const;
    void veKetQua(Font fontTieuDe, Font fontNoiDung) const;
    bool dangChayKetQua() const;

private:
    struct Hat
    {
        Vector2 viTri{};
        Vector2 vanToc{};
        Color mau{ 255, 255, 255, 255 };
        float kichThuoc = 3.0f;
        float tuoi = 0.0f;
        float song = 0.0f;
    };

    std::vector<Hat> hat_;
    Vector2 viTriChieu_{};
    float thoiGianChieu_ = 0.0f;
    float thoiGianRung_ = 0.0f;
    float thoiGianKetQua_ = 0.0f;
    KieuHieuUngKetQua kieuKetQua_ = KieuHieuUngKetQua::Hoa;
    std::string nhanKetQua_;
    std::string tenNguoiChoi_;
    Texture2D avatar_{};
};
