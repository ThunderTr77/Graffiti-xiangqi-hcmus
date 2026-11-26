#include "AmThanhGame.h"

#include "DuongDanTaiNguyen.h"

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <vector>

namespace
{
Sound taoTiengTongHop(int loai)
{
    constexpr unsigned int tanSo = 44100;
    const unsigned int soMau = loai == 1 ? 13230u : (loai == 2 ? 11025u : 6615u);
    std::vector<float> mau(soMau);
    unsigned int nhieu = 0x91e10da5u;
    for (unsigned int i = 0; i < soMau; ++i)
    {
        const float t = static_cast<float>(i) / tanSo;
        const float p = static_cast<float>(i) / static_cast<float>(soMau);
        nhieu = nhieu * 1664525u + 1013904223u;
        const float hat = static_cast<float>((nhieu >> 16) & 0x7fff) / 16384.0f - 1.0f;
        float giaTri = 0.0f;
        if (loai == 0)
            giaTri = std::exp(-24.0f * t) * (0.58f * std::sin(2.0f * PI * 170.0f * t) + 0.42f * hat);
        else if (loai == 1)
            giaTri = std::exp(-5.5f * t) * std::sin(2.0f * PI * (330.0f - 210.0f * p) * t);
        else if (loai == 2)
            giaTri = std::exp(-7.0f * t) * (0.5f * std::sin(2.0f * PI * 392.0f * t) +
                0.5f * std::sin(2.0f * PI * 440.0f * t));
        else
            giaTri = std::exp(-12.0f * t) * (0.65f * std::sin(2.0f * PI * 880.0f * t) +
                0.35f * std::sin(2.0f * PI * 1320.0f * t));
        mau[i] = 0.72f * giaTri;
    }
    Wave wave{ soMau, tanSo, 32, 1, mau.data() };
    return LoadSoundFromWave(wave);
}

void phatNeuCo(const Sound& sound, bool coTieng, bool bat, float amLuong)
{
    if (coTieng && bat && amLuong > 0.0f) PlaySound(sound);
}
}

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
    tiengAnQuan_ = taoTiengTongHop(0);
    coTiengAnQuan_ = tiengAnQuan_.frameCount > 0;
    tiengThua_ = taoTiengTongHop(1);
    coTiengThua_ = tiengThua_.frameCount > 0;
    tiengHoa_ = taoTiengTongHop(2);
    coTiengHoa_ = tiengHoa_.frameCount > 0;
    tiengChieu_ = taoTiengTongHop(3);
    coTiengChieu_ = tiengChieu_.frameCount > 0;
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
        const auto tepThang = *goc / "asset" / "Sound Effect" / "win sound.mp3";
        if (std::filesystem::exists(tepThang))
        {
            tiengThang_ = LoadSound(tepThang.string().c_str());
            coTiengThang_ = tiengThang_.frameCount > 0;
        }
    }
    datAmLuongHieuUng(amLuongHieuUng_, batHieuUng_);
    return coTiengBamNut_ || coTiengDatQuan_ || coTiengAnQuan_ || coTiengThang_ ||
        coTiengThua_ || coTiengHoa_ || coTiengChieu_ || coNhacNen_;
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
    if (coTiengAnQuan_) SetSoundVolume(tiengAnQuan_, batHieuUng_ ? amLuongHieuUng_ : 0.0f);
    if (coTiengThang_) SetSoundVolume(tiengThang_, batHieuUng_ ? amLuongHieuUng_ : 0.0f);
    if (coTiengThua_) SetSoundVolume(tiengThua_, batHieuUng_ ? amLuongHieuUng_ : 0.0f);
    if (coTiengHoa_) SetSoundVolume(tiengHoa_, batHieuUng_ ? amLuongHieuUng_ : 0.0f);
    if (coTiengChieu_) SetSoundVolume(tiengChieu_, batHieuUng_ ? amLuongHieuUng_ : 0.0f);
}

void AmThanhGame::phatBamNut() const
{
    if (coTiengBamNut_ && batHieuUng_ && amLuongHieuUng_ > 0.0f) PlaySound(tiengBamNut_);
}

void AmThanhGame::phatDatQuan() const
{
    if (coTiengDatQuan_ && batHieuUng_ && amLuongHieuUng_ > 0.0f) PlaySound(tiengDatQuan_);
}

void AmThanhGame::phatAnQuan() const { phatNeuCo(tiengAnQuan_, coTiengAnQuan_, batHieuUng_, amLuongHieuUng_); }
void AmThanhGame::phatThang() const { phatNeuCo(tiengThang_, coTiengThang_, batHieuUng_, amLuongHieuUng_); }
void AmThanhGame::phatThua() const { phatNeuCo(tiengThua_, coTiengThua_, batHieuUng_, amLuongHieuUng_); }
void AmThanhGame::phatHoa() const { phatNeuCo(tiengHoa_, coTiengHoa_, batHieuUng_, amLuongHieuUng_); }
void AmThanhGame::phatChieu() const { phatNeuCo(tiengChieu_, coTiengChieu_, batHieuUng_, amLuongHieuUng_); }

void AmThanhGame::phatXemTruoc() const { phatDatQuan(); }

void AmThanhGame::dong()
{
    if (coTiengBamNut_) UnloadSound(tiengBamNut_);
    coTiengBamNut_ = false;
    tiengBamNut_ = {};
    if (coTiengDatQuan_) UnloadSound(tiengDatQuan_);
    coTiengDatQuan_ = false;
    tiengDatQuan_ = {};
    if (coTiengAnQuan_) UnloadSound(tiengAnQuan_);
    if (coTiengThang_) UnloadSound(tiengThang_);
    if (coTiengThua_) UnloadSound(tiengThua_);
    if (coTiengHoa_) UnloadSound(tiengHoa_);
    if (coTiengChieu_) UnloadSound(tiengChieu_);
    tiengAnQuan_ = {};
    tiengThang_ = {};
    tiengThua_ = {};
    tiengHoa_ = {};
    tiengChieu_ = {};
    coTiengAnQuan_ = false;
    coTiengThang_ = false;
    coTiengThua_ = false;
    coTiengHoa_ = false;
    coTiengChieu_ = false;
    if (coNhacNen_) UnloadMusicStream(nhacNen_);
    coNhacNen_ = false;
    nhacNen_ = {};
    if (daMoAudio_ && IsAudioDeviceReady()) CloseAudioDevice();
    daMoAudio_ = false;
}
