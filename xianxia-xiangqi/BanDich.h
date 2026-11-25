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
    KhongTheTai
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
