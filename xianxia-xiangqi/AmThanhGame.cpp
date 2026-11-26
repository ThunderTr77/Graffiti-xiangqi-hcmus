#include "AmThanhGame.h"

#include "DuongDanTaiNguyen.h"

#include <algorithm>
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

    constexpr unsigned int soMauBam = 2205;
    std::vector<float> mauBam(soMauBam);
    for (unsigned int i = 0; i < soMauBam; ++i)
    {
        const float t = static_cast<float>(i) / tanSo;
        const float vo = std::exp(-92.0f * t);
        const float than = std::sin(2.0f * PI * (1450.0f - 5200.0f * t) * t);
        mauBam[i] = vo * (0.74f * than + 0.26f * std::sin(2.0f * PI * 2350.0f * t));
    }
    Wave waveBam{ soMauBam, tanSo, 32, 1, mauBam.data() };
    tiengBamNut_ = LoadSoundFromWave(waveBam);
    coTiengBamNut_ = tiengBamNut_.frameCount > 0;
    if (const auto goc = DuongDanTaiNguyen::timThuMucTaiNguyen())
    {
        const auto tepNhac = *goc / "asset" / "Sound Effect" / "backround sound.mp3";
        nhacNen_ = LoadMusicStream(tepNhac.string().c_str());
        coNhacNen_ = nhacNen_.frameCount > 0;
        if (coNhacNen_)
        {
            nhacNen_.looping = true;
            SetMusicVolume(nhacNen_, batNhac_ ? amLuongNhac_ : 0.0f);
            PlayMusicStream(nhacNen_);
        }
    }
    datAmLuongHieuUng(amLuongHieuUng_, batHieuUng_);
    return coTiengBamNut_ || coTiengDatQuan_ || coNhacNen_;
}

void AmThanhGame::capNhat()
{
    if (coNhacNen_) UpdateMusicStream(nhacNen_);
}

void AmThanhGame::datAmLuongNhac(float amLuong, bool bat)
{
    amLuongNhac_ = std::clamp(amLuong, 0.0f, 1.0f);
    batNhac_ = bat;
    if (coNhacNen_) SetMusicVolume(nhacNen_, batNhac_ ? amLuongNhac_ : 0.0f);
}

void AmThanhGame::datAmLuongHieuUng(float amLuong, bool bat)
{
    amLuongHieuUng_ = std::clamp(amLuong, 0.0f, 1.0f);
    batHieuUng_ = bat;
    if (coTiengBamNut_) SetSoundVolume(tiengBamNut_, batHieuUng_ ? amLuongHieuUng_ : 0.0f);
    if (coTiengDatQuan_) SetSoundVolume(tiengDatQuan_, batHieuUng_ ? amLuongHieuUng_ : 0.0f);
}

void AmThanhGame::phatBamNut() const
{
    if (coTiengBamNut_ && batHieuUng_ && amLuongHieuUng_ > 0.0f) PlaySound(tiengBamNut_);
}

void AmThanhGame::phatDatQuan() const
{
    if (coTiengDatQuan_ && batHieuUng_ && amLuongHieuUng_ > 0.0f) PlaySound(tiengDatQuan_);
}

void AmThanhGame::phatXemTruoc() const { phatDatQuan(); }

void AmThanhGame::dong()
{
    if (coTiengBamNut_) UnloadSound(tiengBamNut_);
    coTiengBamNut_ = false;
    tiengBamNut_ = {};
    if (coTiengDatQuan_) UnloadSound(tiengDatQuan_);
    coTiengDatQuan_ = false;
    tiengDatQuan_ = {};
    if (coNhacNen_) UnloadMusicStream(nhacNen_);
    coNhacNen_ = false;
    nhacNen_ = {};
    if (daMoAudio_ && IsAudioDeviceReady()) CloseAudioDevice();
    daMoAudio_ = false;
}
