#pragma once

#include "BanCo.h"

#include <optional>
#include <filesystem>
#include <string>
#include <vector>

enum class CheDoChoi
{
    HaiNguoi,
    DauMay,
    TheCo
};

enum class CauHinhCo
{
    TieuChuan,
    ChapXeDo
};

namespace QuanChap
{
constexpr unsigned XeTrai = 1u << 0;
constexpr unsigned XePhai = 1u << 1;
constexpr unsigned MaTrai = 1u << 2;
constexpr unsigned MaPhai = 1u << 3;
constexpr unsigned PhaoTrai = 1u << 4;
constexpr unsigned PhaoPhai = 1u << 5;
constexpr unsigned TatCa = XeTrai | XePhai | MaTrai | MaPhai | PhaoTrai | PhaoPhai;
}

struct CauHinhChap
{
    Phe phe = Phe::Do;
    unsigned matNa = QuanChap::XeTrai;
};

inline bool laCauHinhChap(CauHinhCo cauHinh)
{
    return cauHinh != CauHinhCo::TieuChuan;
}

inline CauHinhChap giaiMaCauHinhChap(CauHinhCo cauHinh)
{
    const int ma = static_cast<int>(cauHinh);
    if (ma <= static_cast<int>(CauHinhCo::ChapXeDo)) return {};
    const int giaTri = ma - 2;
    return { giaTri >= 64 ? Phe::Xanh : Phe::Do,
        static_cast<unsigned>(giaTri % 64) + 1u };
}

inline CauHinhCo maHoaCauHinhChap(CauHinhChap cauHinh)
{
    unsigned matNa = cauHinh.matNa & QuanChap::TatCa;
    if (matNa == 0) matNa = QuanChap::XeTrai;
    const int ma = 1 + static_cast<int>(matNa) + (cauHinh.phe == Phe::Xanh ? 64 : 0);
    return static_cast<CauHinhCo>(ma);
}

enum class KetQuaVan
{
    DangChoi,
    DoThang,
    XanhThang,
    Hoa
};

struct NuocDi
{
    LoaiQuan loaiQuan = LoaiQuan::Tot;
    Phe phe = Phe::Do;
    ViTri tu;
    ViTri den;
    std::string quanBiAn;
};

class BoDieuKhienVan
{
public:
    BoDieuKhienVan(CheDoChoi cheDo = CheDoChoi::HaiNguoi,
        CauHinhCo cauHinh = CauHinhCo::TieuChuan);

    void batDauMoi(CheDoChoi cheDo, CauHinhCo cauHinh);
    void batDauTheCo(const BanCo& banCo, Phe luot);

    const BanCo& banCo() const;
    BanCo& banCo();
    Phe luot() const;
    ViTri conTro() const;
    const std::optional<ViTri>& dangChon() const;
    std::vector<ViTri> nuocDiHopLeDaChon() const;
    const std::vector<NuocDi>& lichSu() const;
    const ThongBaoVan& thongBaoVan() const;
    CheDoChoi cheDo() const;
    CauHinhCo cauHinh() const;
    const CauHinhChap& cauHinhChap() const;
    KetQuaVan ketQua() const;
    float thoiGianDo() const;
    float thoiGianXanh() const;
    bool daKetThuc() const;
    bool denLuotMay() const;
    const std::string& tenDo() const;
    const std::string& tenXanh() const;
    const std::string& tenVan() const;
    const std::string& ngayLuu() const;
    void datTenNguoiChoi(std::string tenDo, std::string tenXanh);
    void datThoiGianMoiBen(int giay);

    void diChuyenConTro(int deltaHang, int deltaCot);
    void datConTro(ViTri viTri);
    bool xacNhan();
    void boChon();
    void capNhatDongHo(float deltaGiay);
    bool thucHienNuocDi(ViTri tu, ViTri den);
    bool hoanNuoc();
    bool lamLai();
    bool coTheLamLai() const;
    void xinThua();
    void deNghiHoa(Phe phe);
    void tuChoiHoa();
    std::optional<Phe> pheDangDeNghiHoa() const;
    void chapNhanHoa();
    bool luu(const std::filesystem::path& duongDan, const std::string& tenVan, std::string& loi) const;
    bool luu(const std::filesystem::path& duongDan, std::string& loi) const;
    bool tai(const std::filesystem::path& duongDan, std::string& loi);

private:
    struct AnhTrangThai
    {
        BanCo banCo;
        KetQuaVan ketQua = KetQuaVan::DangChoi;
        Phe luot = Phe::Do;
        ViTri conTro{};
        std::optional<ViTri> dangChon;
        std::vector<NuocDi> lichSu;
        ThongBaoVan thongBaoVan;
        std::optional<Phe> pheDangDeNghiHoa;
        float thoiGianDo = 300.0f;
        float thoiGianXanh = 300.0f;
    };

    void capNhatSauNuocDi(Phe pheVuaDi);
    AnhTrangThai taoAnhTrangThai() const;
    void apDungAnhTrangThai(AnhTrangThai anh);
    void khoiPhucAnhTrangThai(bool luuChoLamLai);
    void phatThongBao(LoaiThongBao loai, Phe phe, LoaiQuan quan = LoaiQuan::Tot,
        LoaiQuan quanBiAn = LoaiQuan::Tot, ViTri viTri = {});

    BanCo banCo_;
    CheDoChoi cheDo_ = CheDoChoi::HaiNguoi;
    CauHinhCo cauHinh_ = CauHinhCo::TieuChuan;
    CauHinhChap cauHinhChap_{};
    KetQuaVan ketQua_ = KetQuaVan::DangChoi;
    Phe luot_ = Phe::Do;
    ViTri conTro_{ 9, 0 };
    std::optional<ViTri> dangChon_;
    std::vector<NuocDi> lichSu_;
    ThongBaoVan thongBaoVan_{};
    int theHeThongBao_ = 0;
    std::optional<Phe> pheDangDeNghiHoa_;
    float thoiGianDo_ = 300.0f;
    float thoiGianXanh_ = 300.0f;
    int giayMoiBen_ = 300;
    std::string tenDo_ = "NGƯỜI CHƠI ĐỎ";
    std::string tenXanh_ = "NGƯỜI CHƠI XANH";
    std::string tenVan_;
    std::string ngayLuu_;
    std::vector<AnhTrangThai> cacAnhTrangThai_;
    std::vector<AnhTrangThai> cacAnhLamLai_;
};
