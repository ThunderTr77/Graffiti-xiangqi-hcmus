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
    if (argc > 1 && std::strcmp(argv[1], "--visual-test-en") == 0)
    {
        return Game3D{}.chay(true, true);
    }
    if (argc > 1 && std::strcmp(argv[1], "--menu-test") == 0)
    {
        return Game3D{}.chay(true, false, true);
    }
    if (argc > 1 && std::strcmp(argv[1], "--menu-test-en") == 0)
    {
        return Game3D{}.chay(true, true, true);
    }
    if (argc > 1 && std::strcmp(argv[1], "--result-test") == 0)
    {
        return Game3D{}.chay(true, false, false, true);
    }
    if (argc > 1 && std::strcmp(argv[1], "--result-test-en") == 0)
    {
        return Game3D{}.chay(true, true, false, true);
    }
    return Game3D{}.chay();
}
