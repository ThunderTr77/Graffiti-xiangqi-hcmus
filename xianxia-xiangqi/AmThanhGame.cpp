#include "AmThanhGame.h"

#include <cmath>
#include <vector>

AmThanhGame::~AmThanhGame()
{
    dong();
}

bool AmThanhGame::khoiTao()
{
    if (!IsAudioDeviceReady()) InitAudioDevice();
    daMoAudio_ = IsAudioDeviceReady();
    if (!daMoAudio_) return false;

    constexpr unsigned int tanSo = 44100;
    constexpr unsigned int soMau = 3200;
    std::vector<float> mau(soMau);
    unsigned int nhieu = 0x12345678u;
    for (unsigned int i = 0; i < soMau; ++i)
    {
        const float t = static_cast<float>(i) / tanSo;
        nhieu = nhieu * 1664525u + 1013904223u;
        const float hat = static_cast<float>((nhieu >> 16) & 0x7fff) / 16384.0f - 1.0f;
        const float vo = std::exp(-58.0f * t);
        mau[i] = vo * (0.64f * std::sin(2.0f * PI * 620.0f * t) +
            0.24f * std::sin(2.0f * PI * 1180.0f * t) + 0.12f * hat);
    }
    Wave wave{ soMau, tanSo, 32, 1, mau.data() };
    tiengDatQuan_ = LoadSoundFromWave(wave);
    coTiengDatQuan_ = tiengDatQuan_.frameCount > 0;
    return coTiengDatQuan_;
}

void AmThanhGame::phatDatQuan() const
{
    if (coTiengDatQuan_) PlaySound(tiengDatQuan_);
}

void AmThanhGame::dong()
{
    if (coTiengDatQuan_) UnloadSound(tiengDatQuan_);
    coTiengDatQuan_ = false;
    tiengDatQuan_ = {};
    if (daMoAudio_ && IsAudioDeviceReady()) CloseAudioDevice();
    daMoAudio_ = false;
}
