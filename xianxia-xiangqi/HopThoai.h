#pragma once

#include "BanDich.h"

#include <raylib.h>

#include <cstddef>
#include <optional>
#include <string>
#include <vector>

class TaiNguyenGame;

class HopThoai
{
public:
    static void datTaiNguyen(const TaiNguyenGame* taiNguyen);
    // Returns nullopt while the dialog is open; otherwise the index of the button chosen. Esc returns the last index (Cancel).
    static std::optional<int> veXacNhan(Font tieuDe, Font noiDung, const BanDich& d, KhoaChu tieuDeKhoa,
        const std::string& noiDungText, const std::vector<KhoaChu>& nut, int& mucChon);
    // Text input. Returns nullopt while editing, true on confirm (name is not empty), false on Cancel or Esc.
    static std::optional<bool> veNhapTen(Font tieuDe, Font noiDung, const BanDich& d, KhoaChu tieuDeKhoa,
        std::string& ten, bool& dangChonMacDinh, std::size_t toiDaKyTu = 32);
};
