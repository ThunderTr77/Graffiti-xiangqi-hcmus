#include "AmThanhGame.h"

#include "DuongDanTaiNguyen.h"
#include "DocTepUnicode.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <vector>

namespace
{
Sound taoTiengTongHop(int loai)
{
    constexpr unsigned int tanSo = 44100;
    const unsigned int soMau = loai == 1 ? 13230u :
        (loai == 2 ? 11025u : (loai == 4 ? 17640u : 6615u));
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
        else if (loai == 3)
            giaTri = std::exp(-12.0f * t) * (0.65f * std::sin(2.0f * PI * 880.0f * t) +
                0.35f * std::sin(2.0f * PI * 1320.0f * t));
        else
            giaTri = std::exp(-4.8f * t) * (0.42f * std::sin(2.0f * PI * 523.25f * t) +
                0.34f * std::sin(2.0f * PI * 659.25f * t) +
                0.24f * std::sin(2.0f * PI * 783.99f * t));
        mau[i] = 0.72f * giaTri;
    }
    Wave wave{ soMau, tanSo, 32, 1, mau.data() };
    return LoadSoundFromWave(wave);
}

void phatNeuCo(const Sound& sound, bool coTieng, bool bat, float amLuong)
{
    if (coTieng && bat && amLuong > 0.0f) PlaySound(sound);
}

void uuTienTepAmThanh(Sound& sound, bool& coTieng, const std::filesystem::path& tep)
{
    const auto data = docTepUnicode(tep);
    if (data.empty()) return;
    const auto duoi = tep.extension().u8string();
    // Some bundled sounds have a WAV suffix but contain MPEG audio.
    const bool mp3 = data.size() >= 3 && ((data[0] == 'I' && data[1] == 'D' && data[2] == '3') ||
        (data[0] == 0xff && (data[1] & 0xe0) == 0xe0));
    Wave wave = LoadWaveFromMemory(mp3 ? ".mp3" : duoi.c_str(), data.data(), static_cast<int>(data.size()));
    if (!wave.data) return;
    Sound tuTep = LoadSoundFromWave(wave);
    UnloadWave(wave);
    if (tuTep.frameCount == 0) return;
    if (coTieng) UnloadSound(sound);
    sound = tuTep;
    coTieng = true;
}

void ghiNhatKyKetQua(const char* suKien, unsigned int soKhung, float amLuong,
    bool yeuCauPhat, bool batNhac, bool batHieuUng, float amLuongNhac,
    float amLuongHieuUng, bool coNhacNen)
{
    char* tep = nullptr;
    std::size_t doDai = 0;
    if (_dupenv_s(&tep, &doDai, "XQ_AUDIO_LOG") != 0 || !tep || doDai <= 1)
    {
        std::free(tep);
        return;
    }
    std::ofstream out(tep, std::ios::app);
    std::free(tep);
    if (!out) return;
    const auto luc = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    out << "time_ms=" << luc
        << " event=" << suKien
        << " frameCount=" << soKhung
        << " volume=" << amLuong
        << " play_requested=" << (yeuCauPhat ? 1 : 0)
        << " music_enabled=" << (batNhac ? 1 : 0)
        << " sfx_enabled=" << (batHieuUng ? 1 : 0)
        << " music_volume=" << amLuongNhac
        << " sfx_volume=" << amLuongHieuUng
        << " background_loaded=" << (coNhacNen ? 1 : 0)
        << '\n';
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
    tiengThang_ = taoTiengTongHop(4);
    coTiengThang_ = tiengThang_.frameCount > 0;
    tiengThua_ = taoTiengTongHop(1);
    coTiengThua_ = tiengThua_.frameCount > 0;
    tiengHoa_ = taoTiengTongHop(2);
    coTiengHoa_ = tiengHoa_.frameCount > 0;
    tiengChieu_ = taoTiengTongHop(3);
    coTiengChieu_ = tiengChieu_.frameCount > 0;
    if (const auto goc = DuongDanTaiNguyen::timThuMucTaiNguyen())
    {
        const auto tepNhac = *goc / "asset" / "game" / "audio" / "backround sound.mp3";
        duLieuNhacNen_ = docTepUnicode(tepNhac);
        if (!duLieuNhacNen_.empty()) nhacNen_ = LoadMusicStreamFromMemory(".mp3", duLieuNhacNen_.data(), static_cast<int>(duLieuNhacNen_.size()));
        coNhacNen_ = nhacNen_.frameCount > 0;
        if (coNhacNen_)
        {
            nhacNen_.looping = true;
            SetMusicVolume(nhacNen_, batNhac_ ? amLuongNhac_ : 0.0f);
            PlayMusicStream(nhacNen_);
        }
        const auto tepThang = *goc / "asset" / "game" / "audio" / "win sound.mp3";
        if (std::filesystem::exists(tepThang))
        {
            duLieuNhacThang_ = docTepUnicode(tepThang);
            if (!duLieuNhacThang_.empty()) nhacThang_ = LoadMusicStreamFromMemory(".mp3", duLieuNhacThang_.data(), static_cast<int>(duLieuNhacThang_.size()));
            coNhacThang_ = nhacThang_.frameCount > 0;
            if (coNhacThang_)
            {
                nhacThang_.looping = true;
                SetMusicVolume(nhacThang_, batNhac_ ? amLuongNhac_ : 0.0f);
            }
        }
        uuTienTepAmThanh(tiengThua_, coTiengThua_,
            *goc / "asset" / "game" / "audio" / "lose sound.wav");
        uuTienTepAmThanh(tiengHoa_, coTiengHoa_,
            *goc / "asset" / "game" / "audio" / "draw sound.wav");
        // Hai tep WAV thay the duoc nap sau am thanh du phong, nen phai dat lai
        // volume tren chinh Sound moi ngay tai day.
        if (coTiengThua_) SetSoundVolume(tiengThua_, amLuongKetQua());
        if (coTiengHoa_) SetSoundVolume(tiengHoa_, amLuongKetQua());
    }
    capNhatAmLuongKetQua();
    datAmLuongHieuUng(amLuongHieuUng_, batHieuUng_);
    return coTiengBamNut_ || coTiengDatQuan_ || coTiengAnQuan_ || coTiengThang_ ||
        coTiengThua_ || coTiengHoa_ || coTiengChieu_ || coNhacNen_ || coNhacThang_;
}

void AmThanhGame::capNhat()
{
    if (coNhacNen_ && ketQuaDangPhat_ == 0) UpdateMusicStream(nhacNen_);
    if (ketQuaDangPhat_ == 2 && coTiengThua_ && !IsSoundPlaying(tiengThua_)) PlaySound(tiengThua_);
    if (ketQuaDangPhat_ == 3 && coTiengHoa_ && !IsSoundPlaying(tiengHoa_)) PlaySound(tiengHoa_);
    if (ketQuaDangPhat_ == 1 && !coNhacThang_ && coTiengThang_ && !IsSoundPlaying(tiengThang_)) PlaySound(tiengThang_);
    if (coNhacThang_ && dangPhatNhacThang_)
    {
        UpdateMusicStream(nhacThang_);
        if (!IsMusicStreamPlaying(nhacThang_)) PlayMusicStream(nhacThang_);
    }
    if (thoiGianHaNhacConLai_ > 0.0f)
    {
        thoiGianHaNhacConLai_ = std::max(0.0f, thoiGianHaNhacConLai_ - GetFrameTime());
        if (thoiGianHaNhacConLai_ <= 0.0f && coNhacNen_)
        {
            SetMusicVolume(nhacNen_, batNhac_ ? amLuongNhac_ : 0.0f);
        }
    }
}

void AmThanhGame::datAmLuongNhac(float amLuong, bool bat)
{
    amLuongNhac_ = std::clamp(amLuong, 0.0f, 1.0f);
    batNhac_ = bat;
    if (coNhacNen_)
        SetMusicVolume(nhacNen_, batNhac_ ? amLuongNhac_ *
            (thoiGianHaNhacConLai_ > 0.0f ? 0.25f : 1.0f) : 0.0f);
    if (coNhacThang_) SetMusicVolume(nhacThang_, batNhac_ ? amLuongNhac_ : 0.0f);
    capNhatAmLuongKetQua();
}

void AmThanhGame::datAmLuongHieuUng(float amLuong, bool bat)
{
    amLuongHieuUng_ = std::clamp(amLuong, 0.0f, 1.0f);
    batHieuUng_ = bat;
    if (coTiengBamNut_) SetSoundVolume(tiengBamNut_, batHieuUng_ ? amLuongHieuUng_ : 0.0f);
    if (coTiengDatQuan_) SetSoundVolume(tiengDatQuan_, batHieuUng_ ? amLuongHieuUng_ : 0.0f);
    if (coTiengAnQuan_) SetSoundVolume(tiengAnQuan_, batHieuUng_ ? amLuongHieuUng_ : 0.0f);
    if (coTiengChieu_) SetSoundVolume(tiengChieu_, batHieuUng_ ? amLuongHieuUng_ : 0.0f);
    capNhatAmLuongKetQua();
}

float AmThanhGame::amLuongKetQua() const
{
    return batHieuUng_ ? amLuongHieuUng_ : 0.0f;
}

void AmThanhGame::capNhatAmLuongKetQua()
{
    const float amLuong = amLuongKetQua();
    if (coNhacThang_) SetMusicVolume(nhacThang_, amLuong);
    if (coTiengThang_) SetSoundVolume(tiengThang_, amLuong);
    if (coTiengThua_) SetSoundVolume(tiengThua_, amLuong);
    if (coTiengHoa_) SetSoundVolume(tiengHoa_, amLuong);
}

void AmThanhGame::batDauHaNhacNen()
{
    thoiGianHaNhacConLai_ = 0.0f;
    if (coNhacNen_) PauseMusicStream(nhacNen_);
    if (coNhacNen_)
        SetMusicVolume(nhacNen_, batNhac_ ? amLuongNhac_ * 0.25f : 0.0f);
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
void AmThanhGame::phatThang()
{
    dungKetQua();
    ketQuaDangPhat_ = 1;
    batDauHaNhacNen();
    const float amLuong = amLuongKetQua();
    if (amLuong <= 0.0f) return;
    if (coNhacThang_)
    {
        SetMusicVolume(nhacThang_, amLuong);
        PlayMusicStream(nhacThang_);
        dangPhatNhacThang_ = true;
        ghiNhatKyKetQua("win", nhacThang_.frameCount, amLuong, true,
            batNhac_, batHieuUng_, amLuongNhac_, amLuongHieuUng_, coNhacNen_);
        batDauHaNhacNen();
    }
    else if (coTiengThang_)
    {
        SetSoundVolume(tiengThang_, amLuong);
        PlaySound(tiengThang_);
        ghiNhatKyKetQua("win", tiengThang_.frameCount, amLuong, true,
            batNhac_, batHieuUng_, amLuongNhac_, amLuongHieuUng_, coNhacNen_);
        batDauHaNhacNen();
    }
}

void AmThanhGame::phatThua()
{
    dungKetQua();
    ketQuaDangPhat_ = 2;
    batDauHaNhacNen();
    const float amLuong = amLuongKetQua();
    const bool phat = coTiengThua_ && amLuong > 0.0f;
    if (!phat) return;
    SetSoundVolume(tiengThua_, amLuong);
    PlaySound(tiengThua_);
    ghiNhatKyKetQua("loss", coTiengThua_ ? tiengThua_.frameCount : 0u,
        amLuong, true, batNhac_, batHieuUng_, amLuongNhac_, amLuongHieuUng_, coNhacNen_);
    batDauHaNhacNen();
}

void AmThanhGame::phatHoa()
{
    dungKetQua();
    ketQuaDangPhat_ = 3;
    batDauHaNhacNen();
    const float amLuong = amLuongKetQua();
    const bool phat = coTiengHoa_ && amLuong > 0.0f;
    if (!phat) return;
    SetSoundVolume(tiengHoa_, amLuong);
    PlaySound(tiengHoa_);
    ghiNhatKyKetQua("draw", coTiengHoa_ ? tiengHoa_.frameCount : 0u,
        amLuong, true, batNhac_, batHieuUng_, amLuongNhac_, amLuongHieuUng_, coNhacNen_);
    batDauHaNhacNen();
}
void AmThanhGame::phatChieu() const { phatNeuCo(tiengChieu_, coTiengChieu_, batHieuUng_, amLuongHieuUng_); }

void AmThanhGame::phatXemTruoc() const { phatDatQuan(); }

void AmThanhGame::dungKetQua()
{
    ketQuaDangPhat_ = 0;
    thoiGianHaNhacConLai_ = 0.0f;
    if (coNhacThang_)
    {
        StopMusicStream(nhacThang_);
        dangPhatNhacThang_ = false;
    }
    if (coTiengThang_) StopSound(tiengThang_);
    if (coTiengThua_) StopSound(tiengThua_);
    if (coTiengHoa_) StopSound(tiengHoa_);
    if (coNhacNen_)
    {
        SetMusicVolume(nhacNen_, batNhac_ ? amLuongNhac_ : 0.0f);
        if (!IsMusicStreamPlaying(nhacNen_)) PlayMusicStream(nhacNen_);
    }
}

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
    duLieuNhacNen_.clear();
    coNhacNen_ = false;
    nhacNen_ = {};
    if (coNhacThang_) UnloadMusicStream(nhacThang_);
    duLieuNhacThang_.clear();
    coNhacThang_ = false;
    dangPhatNhacThang_ = false;
    thoiGianHaNhacConLai_ = 0.0f;
    nhacThang_ = {};
    if (daMoAudio_ && IsAudioDeviceReady()) CloseAudioDevice();
    daMoAudio_ = false;
}
