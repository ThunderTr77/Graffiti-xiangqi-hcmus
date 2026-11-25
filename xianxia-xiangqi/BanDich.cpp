#include "BanDich.h"

const char* BanDich::lay(KhoaChu khoa) const
{
    if (ngonNgu_ == NgonNgu::TiengViet)
    {
        switch (khoa)
        {
        case KhoaChu::TieuDe: return "TIÊN HIỆP CỜ TƯỚNG";
        case KhoaChu::VanMoi: return "Ván mới";
        case KhoaChu::TaiVan: return "Tải ván";
        case KhoaChu::CaiDat: return "Cài đặt";
        case KhoaChu::Thoat: return "Thoát";
        case KhoaChu::HaiNguoi: return "Hai người cùng máy";
        case KhoaChu::DauMay: return "Đấu với máy";
        case KhoaChu::CoTieuChuan: return "Cờ tiêu chuẩn";
        case KhoaChu::CoChap: return "Cờ chấp";
        case KhoaChu::MoTaCoChap: return "Phe Đỏ chấp Xe tại (9, 0)";
        case KhoaChu::BatDau: return "Bắt đầu";
        case KhoaChu::QuayLai: return "Quay lại";
        case KhoaChu::NgonNgu: return "Ngôn ngữ";
        case KhoaChu::TiengViet: return "Tiếng Việt";
        case KhoaChu::English: return "English";
        case KhoaChu::LuuVan: return "Lưu ván";
        case KhoaChu::DaLuu: return "Đã lưu ván";
        case KhoaChu::LoiLuu: return "Không thể lưu ván";
        case KhoaChu::LoiTai: return "Tệp lưu thiếu hoặc bị hỏng";
        case KhoaChu::LichSu: return "Lịch sử nước đi";
        case KhoaChu::AnLichSu: return "Ẩn lịch sử";
        case KhoaChu::ChuaCoNuoc: return "Chưa có nước đi";
        case KhoaChu::LuotDo: return "Lượt phe Đỏ";
        case KhoaChu::LuotXanh: return "Lượt phe Xanh";
        case KhoaChu::DangTinh: return "Máy đang tính nước...";
        case KhoaChu::Chieu: return "Chiếu!";
        case KhoaChu::ChieuHet: return "Chiếu hết";
        case KhoaChu::HetNuoc: return "Hết nước hợp lệ";
        case KhoaChu::HetGio: return "Hết giờ";
        case KhoaChu::NuocSai: return "Nước đi không hợp lệ";
        case KhoaChu::DaChon: return "Đã chọn quân";
        case KhoaChu::DoThang: return "Phe Đỏ thắng";
        case KhoaChu::XanhThang: return "Phe Xanh thắng";
        case KhoaChu::ChoiLai: return "Chơi lại";
        case KhoaChu::VeMenu: return "Về menu chính";
        case KhoaChu::HuongDan: return "WASD: con trỏ  Enter: chọn/đi  Esc: bỏ chọn  Q: thoát";
        case KhoaChu::MoCaiDat: return "F2: cài đặt  F5: lưu  H: lịch sử";
        case KhoaChu::PheChap: return "Bên chấp: Phe Đỏ | Quân chấp: Xe trái";
        case KhoaChu::KhongTheTai: return "Không thể tải ván; ván hiện tại được giữ nguyên";
        }
    }

    switch (khoa)
    {
    case KhoaChu::TieuDe: return "XIANXIA XIANGQI";
    case KhoaChu::VanMoi: return "New Game";
    case KhoaChu::TaiVan: return "Load Game";
    case KhoaChu::CaiDat: return "Settings";
    case KhoaChu::Thoat: return "Quit";
    case KhoaChu::HaiNguoi: return "Local Two Players";
    case KhoaChu::DauMay: return "Play vs Computer";
    case KhoaChu::CoTieuChuan: return "Standard Setup";
    case KhoaChu::CoChap: return "Handicap Setup";
    case KhoaChu::MoTaCoChap: return "Red starts without the rook at (9, 0)";
    case KhoaChu::BatDau: return "Start";
    case KhoaChu::QuayLai: return "Back";
    case KhoaChu::NgonNgu: return "Language";
    case KhoaChu::TiengViet: return "Tiếng Việt";
    case KhoaChu::English: return "English";
    case KhoaChu::LuuVan: return "Save Game";
    case KhoaChu::DaLuu: return "Game saved";
    case KhoaChu::LoiLuu: return "Could not save game";
    case KhoaChu::LoiTai: return "Save file is missing or corrupted";
    case KhoaChu::LichSu: return "Move History";
    case KhoaChu::AnLichSu: return "Hide History";
    case KhoaChu::ChuaCoNuoc: return "No moves yet";
    case KhoaChu::LuotDo: return "Red to move";
    case KhoaChu::LuotXanh: return "Teal to move";
    case KhoaChu::DangTinh: return "Computer is choosing a move...";
    case KhoaChu::Chieu: return "Check!";
    case KhoaChu::ChieuHet: return "Checkmate";
    case KhoaChu::HetNuoc: return "No legal moves";
    case KhoaChu::HetGio: return "Time expired";
    case KhoaChu::NuocSai: return "Invalid move";
    case KhoaChu::DaChon: return "Piece selected";
    case KhoaChu::DoThang: return "Red wins";
    case KhoaChu::XanhThang: return "Teal wins";
    case KhoaChu::ChoiLai: return "Play Again";
    case KhoaChu::VeMenu: return "Main Menu";
    case KhoaChu::HuongDan: return "WASD: cursor  Enter: select/move  Esc: cancel  Q: quit";
    case KhoaChu::MoCaiDat: return "F2: settings  F5: save  H: history";
    case KhoaChu::PheChap: return "Handicapped side: Red | Missing piece: left rook";
    case KhoaChu::KhongTheTai: return "Could not load; the current game is unchanged";
    }
    return "";
}

NgonNgu BanDich::ngonNgu() const
{
    return ngonNgu_;
}

void BanDich::datNgonNgu(NgonNgu ngonNgu)
{
    ngonNgu_ = ngonNgu;
}

void BanDich::doiNgonNgu()
{
    ngonNgu_ = ngonNgu_ == NgonNgu::TiengViet ? NgonNgu::English : NgonNgu::TiengViet;
}
