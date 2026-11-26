#include "Game3D.h"
#include "KiemThuLuat.h"
#include "KiemThuGiaoDien.h"

#include <cstring>

int main(int argc, char** argv)
{
    if (argc > 1 && std::strcmp(argv[1], "--test") == 0)
    {
        return chayKiemThuLuat();
    }
    if (argc > 1 && std::strcmp(argv[1], "--ui-test") == 0)
    {
        return chayKiemThuGiaoDien();
    }
    if (argc > 1 && std::strcmp(argv[1], "--visual-test") == 0)
    {
        return Game3D{}.chay(true);
    }
    if (argc > 1 && std::strcmp(argv[1], "--visual-test-en") == 0)
    {
        return Game3D{}.chay(true, true);
    }
    if (argc > 1 && std::strcmp(argv[1], "--narrow-visual-test") == 0)
    {
        return Game3D{}.chay(true, false, false, false, false, false, 0, 420, 800);
    }
    if (argc > 1 && std::strcmp(argv[1], "--mode-narrow-test") == 0)
    {
        return Game3D{}.chay(true, false, false, false, false, false, 0, 420, 800, true);
    }
    if (argc > 1 && std::strcmp(argv[1], "--save-browser-test") == 0)
    {
        return Game3D{}.chay(true, false, false, false, false, false, 0, 0, 0, false, true);
    }
    if (argc > 1 && std::strcmp(argv[1], "--moves-test") == 0)
    {
        return Game3D{}.chay(true, false, false, false, false, false, 0, 0, 0, false, false, true);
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
    if (argc > 1 && std::strcmp(argv[1], "--settings-test") == 0)
    {
        return Game3D{}.chay(true, false, false, false, true);
    }
    if (argc > 1 && std::strcmp(argv[1], "--settings-test-en") == 0)
    {
        return Game3D{}.chay(true, true, false, false, true);
    }
    if (argc > 1 && std::strcmp(argv[1], "--guide-test") == 0)
    {
        return Game3D{}.chay(true, false, false, false, false, true);
    }
    if (argc > 1 && std::strcmp(argv[1], "--guide-test-en") == 0)
    {
        return Game3D{}.chay(true, true, false, false, false, true);
    }
    if (argc > 1 && std::strcmp(argv[1], "--guide-compact-test") == 0)
    {
        return Game3D{}.chay(true, false, false, false, false, true, 0, 1082, 523);
    }
    if (argc > 1 && std::strcmp(argv[1], "--guide-pieces-test") == 0)
    {
        return Game3D{}.chay(true, false, false, false, false, true, 1);
    }
    if (argc > 1 && std::strcmp(argv[1], "--guide-end-test") == 0)
    {
        return Game3D{}.chay(true, false, false, false, false, true, 2);
    }
    if (argc > 1 && std::strcmp(argv[1], "--guide-controls-test") == 0)
    {
        return Game3D{}.chay(true, false, false, false, false, true, 3);
    }
    return Game3D{}.chay();
}
