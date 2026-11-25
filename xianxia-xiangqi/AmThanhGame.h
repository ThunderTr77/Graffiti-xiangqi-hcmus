#pragma once

#include <raylib.h>

class AmThanhGame
{
public:
    AmThanhGame() = default;
    ~AmThanhGame();

    bool khoiTao();
    void phatDatQuan() const;
    void dong();

private:
    Sound tiengDatQuan_{};
    bool daMoAudio_ = false;
    bool coTiengDatQuan_ = false;
};
