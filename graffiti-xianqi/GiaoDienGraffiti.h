#pragma once
#include "raylib.h"

namespace GiaoDien
{
    extern const Color Chanh;   // Color{200,243,29,255}
    extern const Color DoSon;   // Color{238,49,49,255}
    extern const Color Teal;    // Color{18,202,193,255}
    extern const Color Kem;     // Color{248,245,230,255}
    extern const Color Than;    // Color{26,26,27,255}
    extern const Color Muc;     // Color{18,18,20,255}

    // Phủ kín màn hình bằng texture (cover, giữ tỉ lệ), rồi vignette + hạt bê tông.
    // doToi 0..1: mức tối tổng thể. seed cố định để hạt không nhấp nháy giữa các frame.
    void veTuong(const Texture2D& anh, float doToi, unsigned seed);

    // Mảng sơn xịt: mép rách + overspray + 3-6 giọt chảy. gocDeg tính bằng độ.
    void veVetSon(Rectangle vung, Color mau, float gocDeg, float doDam = 1.0f);

    // Lưới điểm halftone mờ dần theo một hướng (gocDeg).
    void veHalftone(Rectangle vung, Color mau, float banKinh, float gocDeg, float doDam = 0.5f);

    // Tờ giấy dán tường: mép hơi rách, vân giấy, bóng đổ lệch, băng keo tuỳ chọn.
    void veToGiay(Rectangle vung, Color mauGiay, bool bangKeo, float gocDeg = 0.0f);

    // Miếng băng keo bán trong suốt (dùng texture bangKeoConcept nếu có, không thì tự vẽ).
    void veBangKeo(Rectangle vung, float gocDeg);

    // Nét bút dạ vẽ tay (gạch chân tiêu đề, mũi tên tay).
    void veGachTay(Vector2 tu, Vector2 den, Color mau, float day);

    // Chữ viền dày kiểu stencil.
    void veChuStencil(Font font, const char* text, Vector2 viTri, float co,
        Color mauChu, Color mauVien, float dayVien);

    // Nhãn kiểu sticker: nền màu, chữ đậm, mép hơi lệch + bóng.
    void veSticker(Font font, Rectangle vung, const char* text,
        Color mauNen, Color mauChu, float gocDeg);

    // Nút sticker/giấy dán. chinh = nút chính (nền chanh, chữ đen).
    // dangChon = hover/đang chọn. mo = nút phụ (nền tối, viền kem).
    // Trả true nếu chuột nhả trong vùng (dùng đúng logic click mà code hiện tại đang dùng).
    bool veNut(Font font, Rectangle vung, const char* nhan, bool chinh, bool dangChon, bool mo = false);
}
