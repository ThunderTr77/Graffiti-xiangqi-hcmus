#include "BoDieuKhienVan.h"

#include "CacQuanCo.h"
#include "QuanCo.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <memory>

namespace
{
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
}

BoDieuKhienVan::BoDieuKhienVan(CheDoChoi cheDo, CauHinhCo cauHinh)
{
    batDauMoi(cheDo, cauHinh);
}

void BoDieuKhienVan::batDauMoi(CheDoChoi cheDo, CauHinhCo cauHinh)
{
    banCo_.khoiTaoTieuChuan();
    cheDo_ = cheDo;
    cauHinh_ = cauHinh;
    if (cauHinh_ == CauHinhCo::ChapXeDo)
    {
        banCo_.xoaQuanTai(9, 0);
    }
    ketQua_ = KetQuaVan::DangChoi;
    luot_ = Phe::Do;
    conTro_ = { 9, 0 };
    dangChon_.reset();
    lichSu_.clear();
    cacAnhTrangThai_.clear();
    thoiGianDo_ = 300.0f;
    thoiGianXanh_ = 300.0f;
    thongBao_ = "Red to move";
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
const std::string& BoDieuKhienVan::thongBao() const { return thongBao_; }
CheDoChoi BoDieuKhienVan::cheDo() const { return cheDo_; }
CauHinhCo BoDieuKhienVan::cauHinh() const { return cauHinh_; }
KetQuaVan BoDieuKhienVan::ketQua() const { return ketQua_; }
float BoDieuKhienVan::thoiGianDo() const { return thoiGianDo_; }
float BoDieuKhienVan::thoiGianXanh() const { return thoiGianXanh_; }
bool BoDieuKhienVan::daKetThuc() const { return ketQua_ != KetQuaVan::DangChoi; }
bool BoDieuKhienVan::denLuotMay() const { return cheDo_ == CheDoChoi::DauMay && luot_ == Phe::Xanh && !daKetThuc(); }
const std::string& BoDieuKhienVan::tenDo() const { return tenDo_; }
const std::string& BoDieuKhienVan::tenXanh() const { return tenXanh_; }
void BoDieuKhienVan::datTenNguoiChoi(std::string tenDo, std::string tenXanh)
{
    tenDo_ = tenDo.empty() ? "NGƯỜI CHƠI ĐỎ" : std::move(tenDo);
    tenXanh_ = tenXanh.empty() ? "NGƯỜI CHƠI XANH" : std::move(tenXanh);
    if (tenDo_.size() > 48) tenDo_.resize(48);
    if (tenXanh_.size() > 48) tenXanh_.resize(48);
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
            thongBao_ = std::string(tenLoaiQuan(taiConTro->loai())) + " selected";
        }
        return false;
    }

    if (taiConTro != nullptr && taiConTro->phe() == luot_)
    {
        dangChon_ = conTro_;
        thongBao_ = std::string(tenLoaiQuan(taiConTro->loai())) + " selected";
        return false;
    }

    if (!thucHienNuocDi(*dangChon_, conTro_))
    {
        thongBao_ = "Invalid move";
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
    NuocDi nuocDi{ dangDi->loai(), pheVuaDi, tu, den, {} };
    AnhTrangThai anh;
    anh.banCo = banCo_;
    anh.ketQua = ketQua_;
    anh.luot = luot_;
    anh.conTro = conTro_;
    anh.dangChon = dangChon_;
    anh.lichSu = lichSu_;
    anh.thongBao = thongBao_;
    anh.thoiGianDo = thoiGianDo_;
    anh.thoiGianXanh = thoiGianXanh_;
    if (!banCo_.diChuyen(tu.hang, tu.cot, den.hang, den.cot, nuocDi.quanBiAn))
    {
        return false;
    }
    cacAnhTrangThai_.push_back(std::move(anh));
    lichSu_.push_back(std::move(nuocDi));
    dangChon_.reset();
    conTro_ = den;
    capNhatSauNuocDi(pheVuaDi);
    return true;
}

void BoDieuKhienVan::khoiPhucAnhTrangThai()
{
    AnhTrangThai anh = std::move(cacAnhTrangThai_.back());
    cacAnhTrangThai_.pop_back();
    banCo_ = std::move(anh.banCo);
    ketQua_ = anh.ketQua;
    luot_ = anh.luot;
    conTro_ = anh.conTro;
    dangChon_ = anh.dangChon;
    lichSu_ = std::move(anh.lichSu);
    thongBao_ = std::move(anh.thongBao);
    thoiGianDo_ = anh.thoiGianDo;
    thoiGianXanh_ = anh.thoiGianXanh;
}

bool BoDieuKhienVan::hoanNuoc()
{
    if (cacAnhTrangThai_.empty()) return false;
    khoiPhucAnhTrangThai();
    if (cheDo_ == CheDoChoi::DauMay && luot_ == Phe::Xanh && !cacAnhTrangThai_.empty())
        khoiPhucAnhTrangThai();
    dangChon_.reset();
    thongBao_ = std::string(tenPhe(luot_)) + " to move";
    return true;
}

void BoDieuKhienVan::xinThua()
{
    if (daKetThuc()) return;
    ketQua_ = luot_ == Phe::Do ? KetQuaVan::XanhThang : KetQuaVan::DoThang;
    thongBao_ = "Resigned";
    dangChon_.reset();
}

void BoDieuKhienVan::chapNhanHoa()
{
    if (daKetThuc()) return;
    ketQua_ = KetQuaVan::Hoa;
    thongBao_ = "Draw agreed";
    dangChon_.reset();
}

void BoDieuKhienVan::capNhatSauNuocDi(Phe pheVuaDi)
{
    const Phe doiThu = pheVuaDi == Phe::Do ? Phe::Xanh : Phe::Do;
    if (!conTuong(banCo_, doiThu))
    {
        ketQua_ = pheVuaDi == Phe::Do ? KetQuaVan::DoThang : KetQuaVan::XanhThang;
        thongBao_ = std::string(tenPhe(pheVuaDi)) + " wins";
        return;
    }

    luot_ = doiThu;
    const bool dangChieu = banCo_.dangBiChieu(luot_);
    if (banCo_.danhSachNuocDi(luot_).empty())
    {
        ketQua_ = pheVuaDi == Phe::Do ? KetQuaVan::DoThang : KetQuaVan::XanhThang;
        thongBao_ = dangChieu ? "Checkmate" : "No legal moves";
        return;
    }
    thongBao_ = dangChieu ? std::string("Check - ") + tenPhe(luot_) + " to move" :
        std::string(tenPhe(luot_)) + " to move";
}

void BoDieuKhienVan::boChon()
{
    dangChon_.reset();
    if (!daKetThuc())
    {
        thongBao_ = std::string(tenPhe(luot_)) + " to move";
    }
}

void BoDieuKhienVan::capNhatDongHo(float deltaGiay)
{
    if (daKetThuc() || deltaGiay <= 0.0f)
    {
        return;
    }
    float& dongHo = luot_ == Phe::Do ? thoiGianDo_ : thoiGianXanh_;
    dongHo = std::max(0.0f, dongHo - deltaGiay);
    if (dongHo <= 0.0f)
    {
        ketQua_ = luot_ == Phe::Do ? KetQuaVan::XanhThang : KetQuaVan::DoThang;
        thongBao_ = "Time expired";
        dangChon_.reset();
    }
}

bool BoDieuKhienVan::luu(const std::string& duongDan, std::string& loi) const
{
    const std::filesystem::path dich(duongDan);
    const std::filesystem::path tam = dich.string() + ".tmp";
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
    out << "XIANGQI_SAVE 2\n";
    out << static_cast<int>(cheDo_) << ' ' << static_cast<int>(cauHinh_) << ' '
        << static_cast<int>(luot_) << ' ' << static_cast<int>(ketQua_) << '\n';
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

    std::filesystem::remove(dich, ec);
    ec.clear();
    std::filesystem::rename(tam, dich, ec);
    if (ec)
    {
        loi = "Cannot replace save file";
        std::filesystem::remove(tam, ec);
        return false;
    }
    loi.clear();
    return true;
}

bool BoDieuKhienVan::tai(const std::string& duongDan, std::string& loi)
{
    std::ifstream in(duongDan);
    std::string nhan;
    int phienBan = 0;
    if (!(in >> nhan >> phienBan) || nhan != "XIANGQI_SAVE" || phienBan < 1 || phienBan > 2)
    {
        loi = "Invalid or unsupported save file";
        return false;
    }

    int cheDo = 0, cauHinh = 0, luot = 0, ketQua = 0;
    std::string tenDo = "NGƯỜI CHƠI ĐỎ", tenXanh = "NGƯỜI CHƠI XANH";
    float thoiGianDo = 0.0f, thoiGianXanh = 0.0f;
    std::size_t soQuan = 0;
    if (!(in >> cheDo >> cauHinh >> luot >> ketQua) ||
        cheDo < 0 || cheDo > 1 || cauHinh < 0 || cauHinh > 1 || luot < 0 || luot > 1 ||
        ketQua < 0 || ketQua > 3)
    {
        loi = "Corrupted save state";
        return false;
    }
    if (phienBan >= 2 && (!(in >> std::quoted(tenDo) >> std::quoted(tenXanh)) ||
        tenDo.empty() || tenXanh.empty() || tenDo.size() > 48 || tenXanh.size() > 48))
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
    luot_ = static_cast<Phe>(luot);
    ketQua_ = static_cast<KetQuaVan>(ketQua);
    thoiGianDo_ = thoiGianDo;
    thoiGianXanh_ = thoiGianXanh;
    tenDo_ = std::move(tenDo);
    tenXanh_ = std::move(tenXanh);
    lichSu_ = std::move(lichSuMoi);
    cacAnhTrangThai_.clear();
    dangChon_.reset();
    conTro_ = { 9, 0 };
    thongBao_ = daKetThuc() ? "Game finished" : std::string(tenPhe(luot_)) + " to move";
    loi.clear();
    return true;
}
