#pragma once

enum class NgonNgu
{
    TiengViet,
    English
};

enum class KhoaChu
{
    TieuDe,
    VanMoi,
    TaiVan,
    CaiDat,
    Thoat,
    HaiNguoi,
    DauMay,
    CoTieuChuan,
    CoChap,
    MoTaCoChap,
    BatDau,
    QuayLai,
    NgonNgu,
    TiengViet,
    English,
    TenNguoiChoiDo,
    TenNguoiChoiXanh,
    LuuVan,
    DaLuu,
    LoiLuu,
    LoiTai,
    LichSu,
    AnLichSu,
    ChuaCoNuoc,
    LuotDo,
    LuotXanh,
    DangTinh,
    Chieu,
    ChieuHet,
    HetNuoc,
    HetGio,
    NuocSai,
    DaChon,
    DoThang,
    XanhThang,
    ChoiLai,
    VeMenu,
    HuongDan,
    MoCaiDat,
    PheChap,
    KhongTheTai,
    MoHuongDan,
    TieuDeCaiDat,
    TieuDeHuongDan,
    AmThanh,
    AmNhac,
    HieuUng,
    Bat,
    Tat,
    MacDinh,
    ApDung,
    MeoThanhTruot,
    TrangTruoc,
    TrangSau,
    MucTieu,
    MucTieuNoiDung,
    LuotVaBatQuan,
    LuotVaBatQuanNoiDung,
    BayQuanCo,
    XeMoTa,
    VoiMoTa,
    MaMoTa,
    PhaoMoTa,
    TuongMoTa,
    SiMoTa,
    TotMoTa,
    ChieuVaKetThuc,
    ChieuVaKetThucNoiDung,
    DieuKhien,
    DieuKhienNoiDung,
    LuuTaiLichSu,
    LuuTaiLichSuNoiDung,
    XinThua,
    CauHoa,
    HoanNuoc,
    MenuPhu,
    XacNhanXinThua,
    DeNghiHoa,
    ChapNhan,
    TuChoi,
    KhongTheHoan,
    DaHoan,
    Hoa,
    DaXinThua,
    CoVanLuu,
    ChuaCoVanLuu,
    TongQuan,
    LuatTungQuan,
    CachChoiNgan,
    DieuKhienNgan,
    ChonVanLuu,
    KhongCoTepLuu,
    DangTai,
    GoiYNuocDi,
    Trang
};

class BanDich
{
public:
    const char* lay(KhoaChu khoa) const;
    NgonNgu ngonNgu() const;
    void datNgonNgu(NgonNgu ngonNgu);
    void doiNgonNgu();

private:
    NgonNgu ngonNgu_ = NgonNgu::TiengViet;
};
