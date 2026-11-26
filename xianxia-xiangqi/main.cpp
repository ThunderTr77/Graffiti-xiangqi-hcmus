#include "UngDung.h"
#include "KiemThuLuat.h"
#include "KiemThuGiaoDien.h"

int main(int argc, char** argv)
{
    const TuyChonUngDung tuyChon = phanTichTuyChon(argc, argv);
    if (tuyChon.cheDo == CheDoChay::KiemThuLuat) return chayKiemThuLuat();
    if (tuyChon.cheDo == CheDoChay::KiemThuGiaoDien) return chayKiemThuGiaoDien();
    return UngDung{ tuyChon }.chay();
}
