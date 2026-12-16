#pragma once

#include <raylib.h>
#include <vector>

class AmThanhGame
{
public:
    AmThanhGame() = default;
    ~AmThanhGame();

    bool khoiTao();
    void capNhat();
    void datAmLuongNhac(float amLuong, bool bat);
    void datAmLuongHieuUng(float amLuong, bool bat);
    void phatBamNut() const;
    void phatDatQuan() const;
    void phatAnQuan() const;
    void phatThang();
    void phatThua();
    void phatHoa();
    void phatChieu() const;
    void phatXemTruoc() const;
    void dungKetQua();
    void dong();

private:
    float amLuongKetQua() const;
    void capNhatAmLuongKetQua();
    void batDauHaNhacNen();
    Sound tiengBamNut_{};
    Sound tiengDatQuan_{};
    Sound tiengAnQuan_{};
    Sound tiengThang_{};
    Sound tiengThua_{};
    Sound tiengHoa_{};
    Sound tiengChieu_{};
    Music nhacNen_{};
    Music nhacThang_{};
    std::vector<unsigned char> duLieuNhacNen_;
    std::vector<unsigned char> duLieuNhacThang_;
    bool daMoAudio_ = false;
    bool coTiengBamNut_ = false;
    bool coTiengDatQuan_ = false;
    bool coTiengAnQuan_ = false;
    bool coTiengThang_ = false;
    bool coTiengThua_ = false;
    bool coTiengHoa_ = false;
    bool coTiengChieu_ = false;
    bool coNhacNen_ = false;
    bool coNhacThang_ = false;
    bool dangPhatNhacThang_ = false;
    int ketQuaDangPhat_ = 0; // 1 win, 2 loss, 3 draw; cleared on leaving results
    float thoiGianHaNhacConLai_ = 0.0f;
    float amLuongNhac_ = 0.55f;
    float amLuongHieuUng_ = 0.80f;
    bool batNhac_ = true;
    bool batHieuUng_ = true;
};
