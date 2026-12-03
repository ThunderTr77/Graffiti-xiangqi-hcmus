#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

#include "BoDieuKhienVan.h"

#include "CacQuanCo.h"
#include "QuanCo.h"

#include <algorithm>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <memory>
#include <sstream>

namespace
{
std::string catTenUtf8(const std::string& ten, std::size_t soKyTu)
{
    std::size_t viTri = 0;
    std::size_t daDem = 0;
    while (viTri < ten.size())
    {
        const auto byte = static_cast<unsigned char>(ten[viTri]);
        if ((byte & 0xc0u) != 0x80u && daDem++ == soKyTu) break;
        ++viTri;
    }
    return ten.substr(0, viTri);
}

std::unique_ptr<QuanCo> taoQuan(LoaiQuan loai, Phe phe, int hang, int cot)
{
    switch (loai)
    {
    case LoaiQuan::Xe: return std::make_unique<Xe>(phe, hang, cot);
    case LoaiQuan::Voi: return std::make_unique<Voi>(phe, hang, cot);
    case LoaiQuan::Ma: return std::make_unique<Ma>(phe, hang, cot);
    case LoaiQuan::Phao: return std::make_unique<Phao>(phe, hang, cot);
    case LoaiQuan::Tuong: return std::make_unique<Tuong>(phe, hang, cot);
    case LoaiQuan::Si: return std::make_unique<Si>(phe, hang, cot);
    case LoaiQuan::Tot: return std::make_unique<Tot>(phe, hang, cot);
    }
    return nullptr;
}

bool conTuong(const BanCo& banCo, Phe phe)
{
    for (const auto& quan : banCo.cacQuan())
    {
        if (quan->phe() == phe && quan->loai() == LoaiQuan::Tuong)
        {
            return true;
        }
    }
    return false;
}

std::string ngayGioHienTai()
{
    const std::time_t luc = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
    std::tm gio{};
    localtime_s(&gio, &luc);
    std::ostringstream out;
    out << std::put_time(&gio, "%Y-%m-%d %H:%M");
    return out.str();
}
}

BoDieuKhienVan::BoDieuKhienVan(CheDoChoi cheDo, CauHinhCo cauHinh)
{
    batDauMoi(cheDo, cauHinh);
}

void BoDieuKhienVan::batDauMoi(CheDoChoi cheDo, CauHinhCo cauHinh)
{
    banCo_.khoiTaoTieuChuan();
    cheDo_ = cheDo;
    cauHinh_ = laCauHinhChap(cauHinh) ? CauHinhCo::ChapXeDo : CauHinhCo::TieuChuan;
    cauHinhChap_ = giaiMaCauHinhChap(cauHinh);
    if (cauHinh_ == CauHinhCo::ChapXeDo)
    {
        const int hangSau = cauHinhChap_.phe == Phe::Do ? 9 : 0;
        const int hangPhao = cauHinhChap_.phe == Phe::Do ? 7 : 2;
        const struct { unsigned bit; int hang; int cot; } cacQuan[] = {
            { QuanChap::XeTrai, hangSau, 0 }, { QuanChap::XePhai, hangSau, 8 },
            { QuanChap::MaTrai, hangSau, 1 }, { QuanChap::MaPhai, hangSau, 7 },
            { QuanChap::PhaoTrai, hangPhao, 1 }, { QuanChap::PhaoPhai, hangPhao, 7 }
        };
        for (const auto& quan : cacQuan)
            if ((cauHinhChap_.matNa & quan.bit) != 0) banCo_.xoaQuanTai(quan.hang, quan.cot);
    }
    ketQua_ = KetQuaVan::DangChoi;
    luot_ = Phe::Do;
    conTro_ = { 9, 0 };
    dangChon_.reset();
    lichSu_.clear();
    cacAnhTrangThai_.clear();
    cacAnhLamLai_.clear();
    thoiGianDo_ = static_cast<float>(giayMoiBen_);
    thoiGianXanh_ = static_cast<float>(giayMoiBen_);
    pheDangDeNghiHoa_.reset();
    tenVan_.clear();
    ngayLuu_.clear();
    phatThongBao(LoaiThongBao::Khong, Phe::Do);
}

void BoDieuKhienVan::batDauTheCo(const BanCo& banCo, Phe luot)
{
    batDauMoi(CheDoChoi::TheCo, CauHinhCo::TieuChuan);
    banCo_ = banCo;
    luot_ = luot;
    conTro_ = luot == Phe::Do ? ViTri{ 9, 4 } : ViTri{ 0, 4 };
    phatThongBao(LoaiThongBao::Khong, luot_);
}

const BanCo& BoDieuKhienVan::banCo() const { return banCo_; }
BanCo& BoDieuKhienVan::banCo() { return banCo_; }
Phe BoDieuKhienVan::luot() const { return luot_; }
ViTri BoDieuKhienVan::conTro() const { return conTro_; }
const std::optional<ViTri>& BoDieuKhienVan::dangChon() const { return dangChon_; }
std::vector<ViTri> BoDieuKhienVan::nuocDiHopLeDaChon() const
{
    std::vector<ViTri> ketQua;
    if (!dangChon_) return ketQua;
    BanCo banThu = banCo_;
    for (int hang = 0; hang < BanCo::SoHang; ++hang)
        for (int cot = 0; cot < BanCo::SoCot; ++cot)
            if (banThu.coTheDi(dangChon_->hang, dangChon_->cot, hang, cot))
                ketQua.push_back({ hang, cot });
    return ketQua;
}
const std::vector<NuocDi>& BoDieuKhienVan::lichSu() const { return lichSu_; }
const ThongBaoVan& BoDieuKhienVan::thongBaoVan() const { return thongBaoVan_; }
CheDoChoi BoDieuKhienVan::cheDo() const { return cheDo_; }
CauHinhCo BoDieuKhienVan::cauHinh() const { return cauHinh_; }
const CauHinhChap& BoDieuKhienVan::cauHinhChap() const { return cauHinhChap_; }
KetQuaVan BoDieuKhienVan::ketQua() const { return ketQua_; }
float BoDieuKhienVan::thoiGianDo() const { return thoiGianDo_; }
float BoDieuKhienVan::thoiGianXanh() const { return thoiGianXanh_; }
bool BoDieuKhienVan::daKetThuc() const { return ketQua_ != KetQuaVan::DangChoi; }
bool BoDieuKhienVan::denLuotMay() const { return cheDo_ == CheDoChoi::DauMay && luot_ == Phe::Xanh && !daKetThuc(); }
const std::string& BoDieuKhienVan::tenDo() const { return tenDo_; }
const std::string& BoDieuKhienVan::tenXanh() const { return tenXanh_; }
const std::string& BoDieuKhienVan::tenVan() const { return tenVan_; }
const std::string& BoDieuKhienVan::ngayLuu() const { return ngayLuu_; }
void BoDieuKhienVan::datTenNguoiChoi(std::string tenDo, std::string tenXanh)
{
    tenDo_ = tenDo.empty() ? "NGƯỜI CHƠI ĐỎ" : std::move(tenDo);
    tenXanh_ = tenXanh.empty() ? "NGƯỜI CHƠI XANH" : std::move(tenXanh);
    tenDo_ = catTenUtf8(tenDo_, 48);
    tenXanh_ = catTenUtf8(tenXanh_, 48);
}

void BoDieuKhienVan::datThoiGianMoiBen(int giay)
{
    giayMoiBen_ = std::max(0, giay);
    thoiGianDo_ = static_cast<float>(giayMoiBen_);
    thoiGianXanh_ = static_cast<float>(giayMoiBen_);
}

void BoDieuKhienVan::phatThongBao(LoaiThongBao loai, Phe phe, LoaiQuan quan,
    LoaiQuan quanBiAn, ViTri viTri)
{
    thongBaoVan_ = { loai, phe, quan, quanBiAn, viTri, ++theHeThongBao_ };
}

void BoDieuKhienVan::diChuyenConTro(int deltaHang, int deltaCot)
{
    conTro_.hang = std::clamp(conTro_.hang + deltaHang, 0, BanCo::SoHang - 1);
    conTro_.cot = std::clamp(conTro_.cot + deltaCot, 0, BanCo::SoCot - 1);
}

void BoDieuKhienVan::datConTro(ViTri viTri)
{
    if (banCo_.trongBien(viTri.hang, viTri.cot))
    {
        conTro_ = viTri;
    }
}

bool BoDieuKhienVan::xacNhan()
{
    if (daKetThuc() || denLuotMay())
    {
        return false;
    }

    QuanCo* taiConTro = banCo_.quanTai(conTro_.hang, conTro_.cot);
    if (!dangChon_)
    {
        if (taiConTro != nullptr && taiConTro->phe() == luot_)
        {
            dangChon_ = conTro_;
            phatThongBao(LoaiThongBao::ChonQuan, luot_, taiConTro->loai(), LoaiQuan::Tot, conTro_);
        }
        return false;
    }

    if (taiConTro != nullptr && taiConTro->phe() == luot_)
    {
        dangChon_ = conTro_;
        phatThongBao(LoaiThongBao::ChonQuan, luot_, taiConTro->loai(), LoaiQuan::Tot, conTro_);
        return false;
    }

    if (!thucHienNuocDi(*dangChon_, conTro_))
    {
        phatThongBao(LoaiThongBao::NuocKhongHopLe, luot_);
        return false;
    }
    return true;
}

bool BoDieuKhienVan::thucHienNuocDi(ViTri tu, ViTri den)
{
    if (daKetThuc())
    {
        return false;
    }
    QuanCo* dangDi = banCo_.quanTai(tu.hang, tu.cot);
    if (dangDi == nullptr || dangDi->phe() != luot_)
    {
        return false;
    }

    const Phe pheVuaDi = dangDi->phe();
    const LoaiQuan loaiDangDi = dangDi->loai();
    const QuanCo* biAn = banCo_.quanTai(den.hang, den.cot);
    const bool coAnQuan = biAn != nullptr;
    const LoaiQuan loaiBiAn = biAn ? biAn->loai() : LoaiQuan::Tot;
    NuocDi nuocDi{ dangDi->loai(), pheVuaDi, tu, den, {} };
    AnhTrangThai anh = taoAnhTrangThai();
    if (!banCo_.diChuyen(tu.hang, tu.cot, den.hang, den.cot, nuocDi.quanBiAn))
    {
        return false;
    }
    cacAnhTrangThai_.push_back(std::move(anh));
    cacAnhLamLai_.clear();
    lichSu_.push_back(std::move(nuocDi));
    dangChon_.reset();
    conTro_ = den;
    capNhatSauNuocDi(pheVuaDi);
    if (coAnQuan && thongBaoVan_.loai != LoaiThongBao::Chieu)
        phatThongBao(LoaiThongBao::AnQuan, pheVuaDi, loaiDangDi, loaiBiAn, den);
    return true;
}

BoDieuKhienVan::AnhTrangThai BoDieuKhienVan::taoAnhTrangThai() const
{
    AnhTrangThai anh;
    anh.banCo = banCo_;
    anh.ketQua = ketQua_;
    anh.luot = luot_;
    anh.conTro = conTro_;
    anh.dangChon = dangChon_;
    anh.lichSu = lichSu_;
    anh.thongBaoVan = thongBaoVan_;
    anh.pheDangDeNghiHoa = pheDangDeNghiHoa_;
    anh.thoiGianDo = thoiGianDo_;
    anh.thoiGianXanh = thoiGianXanh_;
    return anh;
}

void BoDieuKhienVan::apDungAnhTrangThai(AnhTrangThai anh)
{
    banCo_ = std::move(anh.banCo);
    ketQua_ = anh.ketQua;
    luot_ = anh.luot;
    conTro_ = anh.conTro;
    dangChon_ = anh.dangChon;
    lichSu_ = std::move(anh.lichSu);
    thongBaoVan_ = anh.thongBaoVan;
    pheDangDeNghiHoa_ = anh.pheDangDeNghiHoa;
    thoiGianDo_ = anh.thoiGianDo;
    thoiGianXanh_ = anh.thoiGianXanh;
}

void BoDieuKhienVan::khoiPhucAnhTrangThai(bool luuChoLamLai)
{
    if (luuChoLamLai) cacAnhLamLai_.push_back(taoAnhTrangThai());
    AnhTrangThai anh = std::move(cacAnhTrangThai_.back());
    cacAnhTrangThai_.pop_back();
    apDungAnhTrangThai(std::move(anh));
}

bool BoDieuKhienVan::hoanNuoc()
{
    if (cacAnhTrangThai_.empty()) return false;
    khoiPhucAnhTrangThai(true);
    if (cheDo_ == CheDoChoi::DauMay && luot_ == Phe::Xanh && !cacAnhTrangThai_.empty())
        khoiPhucAnhTrangThai(true);
    dangChon_.reset();
    phatThongBao(LoaiThongBao::HoanTac, luot_);
    return true;
}

bool BoDieuKhienVan::lamLai()
{
    if (cacAnhLamLai_.empty()) return false;
    cacAnhTrangThai_.push_back(taoAnhTrangThai());
    AnhTrangThai anh = std::move(cacAnhLamLai_.back());
    cacAnhLamLai_.pop_back();
    apDungAnhTrangThai(std::move(anh));
    if (cheDo_ == CheDoChoi::DauMay && luot_ == Phe::Xanh && !cacAnhLamLai_.empty())
    {
        cacAnhTrangThai_.push_back(taoAnhTrangThai());
        AnhTrangThai anhMay = std::move(cacAnhLamLai_.back());
        cacAnhLamLai_.pop_back();
        apDungAnhTrangThai(std::move(anhMay));
    }
    dangChon_.reset();
    phatThongBao(LoaiThongBao::LamLai, luot_);
    return true;
}

bool BoDieuKhienVan::coTheLamLai() const { return !cacAnhLamLai_.empty(); }

void BoDieuKhienVan::xinThua()
{
    if (daKetThuc()) return;
    const Phe pheXinThua = luot_;
    ketQua_ = luot_ == Phe::Do ? KetQuaVan::XanhThang : KetQuaVan::DoThang;
    dangChon_.reset();
    pheDangDeNghiHoa_.reset();
    phatThongBao(LoaiThongBao::XinThua, pheXinThua);
}

void BoDieuKhienVan::deNghiHoa(Phe phe)
{
    if (daKetThuc()) return;
    pheDangDeNghiHoa_ = phe;
    phatThongBao(LoaiThongBao::DeNghiHoa, phe);
}

void BoDieuKhienVan::tuChoiHoa()
{
    if (!pheDangDeNghiHoa_ || daKetThuc()) return;
    const Phe pheTuChoi = *pheDangDeNghiHoa_ == Phe::Do ? Phe::Xanh : Phe::Do;
    pheDangDeNghiHoa_.reset();
    phatThongBao(LoaiThongBao::TuChoiHoa, pheTuChoi);
}

std::optional<Phe> BoDieuKhienVan::pheDangDeNghiHoa() const { return pheDangDeNghiHoa_; }

void BoDieuKhienVan::chapNhanHoa()
{
    if (daKetThuc()) return;
    const Phe pheChapNhan = pheDangDeNghiHoa_ ?
        (*pheDangDeNghiHoa_ == Phe::Do ? Phe::Xanh : Phe::Do) : luot_;
    ketQua_ = KetQuaVan::Hoa;
    dangChon_.reset();
    pheDangDeNghiHoa_.reset();
    phatThongBao(LoaiThongBao::ChapNhanHoa, pheChapNhan);
}

void BoDieuKhienVan::capNhatSauNuocDi(Phe pheVuaDi)
{
    const Phe doiThu = pheVuaDi == Phe::Do ? Phe::Xanh : Phe::Do;
    if (!conTuong(banCo_, doiThu))
    {
        ketQua_ = pheVuaDi == Phe::Do ? KetQuaVan::DoThang : KetQuaVan::XanhThang;
        phatThongBao(LoaiThongBao::AnQuan, pheVuaDi, LoaiQuan::Tuong,
            LoaiQuan::Tuong, conTro_);
        return;
    }

    luot_ = doiThu;
    const bool dangChieu = banCo_.dangBiChieu(luot_);
    if (banCo_.danhSachNuocDi(luot_).empty())
    {
        ketQua_ = pheVuaDi == Phe::Do ? KetQuaVan::DoThang : KetQuaVan::XanhThang;
        if (dangChieu) phatThongBao(LoaiThongBao::Chieu, pheVuaDi, LoaiQuan::Tuong,
            LoaiQuan::Tot, conTro_);
        else phatThongBao(LoaiThongBao::Khong, pheVuaDi, LoaiQuan::Tot,
            LoaiQuan::Tot, conTro_);
        return;
    }
    if (dangChieu) phatThongBao(LoaiThongBao::Chieu, pheVuaDi, LoaiQuan::Tuong,
        LoaiQuan::Tot, conTro_);
    else phatThongBao(LoaiThongBao::Khong, pheVuaDi, LoaiQuan::Tot,
        LoaiQuan::Tot, conTro_);
}

void BoDieuKhienVan::boChon()
{
    dangChon_.reset();
    if (!daKetThuc())
    {
        phatThongBao(LoaiThongBao::Khong, luot_);
    }
}

void BoDieuKhienVan::capNhatDongHo(float deltaGiay)
{
    if (daKetThuc() || deltaGiay <= 0.0f)
    {
        return;
    }
    if (giayMoiBen_ == 0) return;
    float& dongHo = luot_ == Phe::Do ? thoiGianDo_ : thoiGianXanh_;
    dongHo = std::max(0.0f, dongHo - deltaGiay);
    if (dongHo <= 0.0f)
    {
        ketQua_ = luot_ == Phe::Do ? KetQuaVan::XanhThang : KetQuaVan::DoThang;
        dangChon_.reset();
        phatThongBao(LoaiThongBao::HetGio, luot_);
    }
}

bool BoDieuKhienVan::luu(const std::filesystem::path& duongDan, const std::string& tenVan, std::string& loi) const
{
    const std::filesystem::path dich(duongDan);
    std::filesystem::path tam = dich;
    tam += L".tmp";
    std::error_code ec;
    if (dich.has_parent_path())
    {
        std::filesystem::create_directories(dich.parent_path(), ec);
        if (ec)
        {
            loi = "Cannot create save folder";
            return false;
        }
    }

    std::ofstream out(tam, std::ios::trunc);
    if (!out)
    {
        loi = "Cannot write save file";
        return false;
    }
    const std::string tenDaChuanHoa = tenVan.empty() ? dich.stem().u8string() : catTenUtf8(tenVan, 64);
    out << "XIANGQI_SAVE 4\n";
    out << std::quoted(tenDaChuanHoa) << ' ' << std::quoted(ngayGioHienTai()) << '\n';
    out << static_cast<int>(cheDo_) << ' ' << static_cast<int>(cauHinh_) << ' '
        << static_cast<int>(luot_) << ' ' << static_cast<int>(ketQua_) << ' '
        << static_cast<int>(cauHinhChap_.phe) << ' ' << cauHinhChap_.matNa << '\n';
    out << std::quoted(tenDo_) << ' ' << std::quoted(tenXanh_) << '\n';
    out << std::setprecision(9) << thoiGianDo_ << ' ' << thoiGianXanh_ << '\n';
    out << banCo_.cacQuan().size() << '\n';
    for (const auto& quan : banCo_.cacQuan())
    {
        out << static_cast<int>(quan->loai()) << ' ' << static_cast<int>(quan->phe()) << ' '
            << quan->hang() << ' ' << quan->cot() << '\n';
    }
    out << lichSu_.size() << '\n';
    for (const NuocDi& nuoc : lichSu_)
    {
        out << static_cast<int>(nuoc.loaiQuan) << ' ' << static_cast<int>(nuoc.phe) << ' '
            << nuoc.tu.hang << ' ' << nuoc.tu.cot << ' ' << nuoc.den.hang << ' ' << nuoc.den.cot << ' '
            << std::quoted(nuoc.quanBiAn) << '\n';
    }
    out.close();
    if (!out)
    {
        loi = "Cannot finish save file";
        std::filesystem::remove(tam, ec);
        return false;
    }

    // Replace in the same folder without deleting the previous save first.
    if (!MoveFileExW(tam.c_str(), dich.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
    {
        loi = "Cannot replace save file";
        std::filesystem::remove(tam, ec);
        return false;
    }
    loi.clear();
    return true;
}

bool BoDieuKhienVan::luu(const std::filesystem::path& duongDan, std::string& loi) const
{
    return luu(duongDan, duongDan.stem().u8string(), loi);
}

bool BoDieuKhienVan::tai(const std::filesystem::path& duongDan, std::string& loi)
{
    std::ifstream in(duongDan);
    std::string nhan;
    int phienBan = 0;
    if (!(in >> nhan >> phienBan) || nhan != "XIANGQI_SAVE" || phienBan < 1 || phienBan > 4)
    {
        loi = "Invalid or unsupported save file";
        return false;
    }

    std::string tenVan = duongDan.stem().u8string();
    std::string ngayLuu;
    if (phienBan >= 3 && (!(in >> std::quoted(tenVan) >> std::quoted(ngayLuu)) ||
        tenVan.empty() || tenVan.size() > 256 || ngayLuu.size() > 32))
    {
        loi = "Corrupted save metadata";
        return false;
    }

    int cheDo = 0, cauHinh = 0, luot = 0, ketQua = 0;
    int pheChap = static_cast<int>(Phe::Do);
    unsigned matNaChap = QuanChap::XeTrai;
    std::string tenDo = "NGƯỜI CHƠI ĐỎ", tenXanh = "NGƯỜI CHƠI XANH";
    float thoiGianDo = 0.0f, thoiGianXanh = 0.0f;
    std::size_t soQuan = 0;
    if (!(in >> cheDo >> cauHinh >> luot >> ketQua) ||
        cheDo < 0 || cheDo > 2 || cauHinh < 0 || cauHinh > 1 || luot < 0 || luot > 1 ||
        ketQua < 0 || ketQua > 3)
    {
        loi = "Corrupted save state";
        return false;
    }
    if (phienBan >= 4 && (!(in >> pheChap >> matNaChap) || pheChap < 0 || pheChap > 1 ||
        matNaChap == 0 || (matNaChap & ~QuanChap::TatCa) != 0))
    {
        loi = "Corrupted handicap settings";
        return false;
    }
    if (phienBan >= 2 && (!(in >> std::quoted(tenDo) >> std::quoted(tenXanh)) ||
        tenDo.empty() || tenXanh.empty() || tenDo.size() > 192 || tenXanh.size() > 192))
    {
        loi = "Corrupted player names";
        return false;
    }
    if (!(in >> thoiGianDo >> thoiGianXanh >> soQuan) || thoiGianDo < 0.0f ||
        thoiGianXanh < 0.0f || soQuan > 32)
    {
        loi = "Corrupted save state";
        return false;
    }

    BanCo banMoi;
    banMoi.xoaTatCa();
    for (std::size_t i = 0; i < soQuan; ++i)
    {
        int loai = 0, phe = 0, hang = 0, cot = 0;
        if (!(in >> loai >> phe >> hang >> cot) || loai < 0 || loai > 6 || phe < 0 || phe > 1 ||
            !banMoi.trongBien(hang, cot) || banMoi.quanTai(hang, cot) != nullptr)
        {
            loi = "Corrupted piece data";
            return false;
        }
        banMoi.themQuan(taoQuan(static_cast<LoaiQuan>(loai), static_cast<Phe>(phe), hang, cot));
    }

    std::size_t soNuoc = 0;
    if (!(in >> soNuoc) || soNuoc > 10000)
    {
        loi = "Corrupted move history";
        return false;
    }
    std::vector<NuocDi> lichSuMoi;
    for (std::size_t i = 0; i < soNuoc; ++i)
    {
        int loai = 0, phe = 0;
        NuocDi nuoc;
        if (!(in >> loai >> phe >> nuoc.tu.hang >> nuoc.tu.cot >> nuoc.den.hang >> nuoc.den.cot >>
            std::quoted(nuoc.quanBiAn)) || loai < 0 || loai > 6 || phe < 0 || phe > 1 ||
            !banMoi.trongBien(nuoc.tu.hang, nuoc.tu.cot) || !banMoi.trongBien(nuoc.den.hang, nuoc.den.cot))
        {
            loi = "Corrupted move history";
            return false;
        }
        nuoc.loaiQuan = static_cast<LoaiQuan>(loai);
        nuoc.phe = static_cast<Phe>(phe);
        lichSuMoi.push_back(std::move(nuoc));
    }
    in >> std::ws;
    if (!in.eof())
    {
        loi = "Unexpected data in save file";
        return false;
    }

    banCo_ = std::move(banMoi);
    cheDo_ = static_cast<CheDoChoi>(cheDo);
    cauHinh_ = static_cast<CauHinhCo>(cauHinh);
    cauHinhChap_ = { static_cast<Phe>(pheChap), matNaChap };
    luot_ = static_cast<Phe>(luot);
    ketQua_ = static_cast<KetQuaVan>(ketQua);
    thoiGianDo_ = thoiGianDo;
    thoiGianXanh_ = thoiGianXanh;
    tenDo_ = std::move(tenDo);
    tenXanh_ = std::move(tenXanh);
    lichSu_ = std::move(lichSuMoi);
    cacAnhTrangThai_.clear();
    cacAnhLamLai_.clear();
    dangChon_.reset();
    pheDangDeNghiHoa_.reset();
    conTro_ = { 9, 0 };
    tenVan_ = std::move(tenVan);
    ngayLuu_ = std::move(ngayLuu);
    giayMoiBen_ = (thoiGianDo_ <= 0.0f && thoiGianXanh_ <= 0.0f) ? 0 :
        static_cast<int>(std::max(thoiGianDo_, thoiGianXanh_));
    phatThongBao(LoaiThongBao::Khong, luot_);
    loi.clear();
    return true;
}
