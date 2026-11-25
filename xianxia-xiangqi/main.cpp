#include "Game3D.h"
#include "KiemThuLuat.h"

#include <cstring>

int main(int argc, char** argv)
{
    if (argc > 1 && std::strcmp(argv[1], "--test") == 0)
    {
        return chayKiemThuLuat();
    }
    if (argc > 1 && std::strcmp(argv[1], "--visual-test") == 0)
    {
        return Game3D{}.chay(true);
    }
    return Game3D{}.chay();
}
