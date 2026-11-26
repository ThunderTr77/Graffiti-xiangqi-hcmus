#pragma once

#include <raylib.h>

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
    void phatThang() const;
    void phatThua() const;
    void phatHoa() const;
    void phatChieu() const;
    void phatXemTruoc() const;
    void dong();

private:
    Sound tiengBamNut_{};
    Sound tiengDatQuan_{};
    Sound tiengAnQuan_{};
    Sound tiengThang_{};
    Sound tiengThua_{};
    Sound tiengHoa_{};
    Sound tiengChieu_{};
    Music nhacNen_{};
    bool daMoAudio_ = false;
    bool coTiengBamNut_ = false;
    bool coTiengDatQuan_ = false;
    bool coTiengAnQuan_ = false;
    bool coTiengThang_ = false;
    bool coTiengThua_ = false;
    bool coTiengHoa_ = false;
    bool coTiengChieu_ = false;
    bool coNhacNen_ = false;
    float amLuongNhac_ = 0.55f;
    float amLuongHieuUng_ = 0.80f;
    bool batNhac_ = true;
    bool batHieuUng_ = true;
};
