#pragma once

#include <filesystem>
#include <optional>

namespace DuongDanTaiNguyen
{
// Tra ve thu muc goc du an, noi chua thu muc asset/.
std::filesystem::path layThuMucTaiNguyen();
std::optional<std::filesystem::path> timThuMucTaiNguyen() noexcept;
}
