#include "BanCo.h"
#include "BoDieuKhienVan.h"
#include "CacQuanCo.h"
#include "TrinhXemLai.h"

#include <cassert>
#include <filesystem>
#include <memory>
#include <string>

int main()
{
    BoDieuKhienVan vanTieuChuan;
    assert(vanTieuChuan.thucHienNuocDi({ 6, 0 }, { 5, 0 }));
    assert(vanTieuChuan.thucHienNuocDi({ 3, 0 }, { 4, 0 }));
    assert(vanTieuChuan.thucHienNuocDi({ 5, 0 }, { 4, 0 }));
    TrinhXemLai xemTieuChuan(vanTieuChuan);
    assert(xemTieuChuan.hopLe());
    assert(xemTieuChuan.soBuoc() == 3);
    xemTieuChuan.denBuoc(0);
    assert(xemTieuChuan.banCo().cacQuan().size() == 32);
    assert(xemTieuChuan.banCo().quanTai(6, 0)->phe() == Phe::Do);
    assert(xemTieuChuan.banCo().quanTai(3, 0)->phe() == Phe::Xanh);
    xemTieuChuan.denBuoc(3);
    assert(xemTieuChuan.banCo().cacQuan().size() == 31);
    assert(xemTieuChuan.banCo().quanTai(4, 0)->phe() == Phe::Do);

    BanCo theCo;
    theCo.xoaTatCa();
    theCo.themQuan(std::make_unique<Tuong>(Phe::Do, 9, 4));
    theCo.themQuan(std::make_unique<Xe>(Phe::Do, 5, 4));
    theCo.themQuan(std::make_unique<Tuong>(Phe::Xanh, 0, 4));
    theCo.themQuan(std::make_unique<Si>(Phe::Xanh, 0, 3));
    theCo.themQuan(std::make_unique<Si>(Phe::Xanh, 0, 5));

    BoDieuKhienVan van;
    van.batDauTheCo(theCo, Phe::Do);
    assert(van.thucHienNuocDi({ 5, 4 }, { 4, 4 }));

    TrinhXemLai xemLai(van);
    assert(xemLai.hopLe());
    assert(xemLai.soBuoc() == 1);
    xemLai.denBuoc(0);
    assert(xemLai.banCo().cacQuan().size() == 5);
    assert(xemLai.banCo().quanTai(5, 4) != nullptr);
    xemLai.denBuoc(1);
    assert(xemLai.banCo().quanTai(4, 4) != nullptr);

    const auto tep = std::filesystem::temp_directory_path() / "xianxia-replay-test.save";
    std::string loi;
    assert(van.luu(tep, loi));
    TrinhXemLai tuTep(tep, loi);
    std::filesystem::remove(tep);
    assert(tuTep.hopLe());
    assert(tuTep.soBuoc() == 1);
}
