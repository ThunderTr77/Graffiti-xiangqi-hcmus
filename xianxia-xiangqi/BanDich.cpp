#include "BanDich.h"

const char* BanDich::lay(KhoaChu khoa) const
{
    if (ngonNgu_ == NgonNgu::TiengViet)
    {
        switch (khoa)
        {
        case KhoaChu::TieuDe: return "Cờ Tướng";
        case KhoaChu::VanMoi: return "Ván mới";
        case KhoaChu::TaiVan: return "Tải ván";
        case KhoaChu::CaiDat: return "Cài đặt";
        case KhoaChu::GioiThieu: return "Giới thiệu";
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
        case KhoaChu::TenNguoiChoiDo: return "Tên người chơi Đỏ";
        case KhoaChu::TenNguoiChoiXanh: return "Tên người chơi Xanh";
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
        case KhoaChu::MoHuongDan: return "Hướng dẫn";
        case KhoaChu::TieuDeCaiDat: return "CÀI ĐẶT";
        case KhoaChu::TieuDeHuongDan: return "HƯỚNG DẪN";
        case KhoaChu::AmThanh: return "ÂM THANH";
        case KhoaChu::AmNhac: return "Âm nhạc";
        case KhoaChu::HieuUng: return "Hiệu ứng";
        case KhoaChu::Bat: return "BẬT";
        case KhoaChu::Tat: return "TẮT";
        case KhoaChu::MacDinh: return "Mặc định";
        case KhoaChu::ApDung: return "Áp dụng";
        case KhoaChu::MeoThanhTruot: return "Chuột: nhấp/kéo  |  Phím: Trái/Phải, Home/End";
        case KhoaChu::TrangTruoc: return "Trang trước";
        case KhoaChu::TrangSau: return "Trang sau";
        case KhoaChu::MucTieu: return "Cách chơi nhanh";
        case KhoaChu::MucTieuNoiDung: return "Chiếu hết Tướng đối phương, hoặc buộc đối phương không còn nước đi hợp lệ.";
        case KhoaChu::LuotVaBatQuan: return "Lượt đi và bắt quân";
        case KhoaChu::LuotVaBatQuanNoiDung: return "Hai phe luân phiên đi một quân. Đi vào ô có quân đối phương để bắt quân đó; không được để Tướng mình bị chiếu.";
        case KhoaChu::BayQuanCo: return "Bảy loại quân";
        case KhoaChu::XeMoTa: return "Xe: đi ngang/dọc, không nhảy qua quân.";
        case KhoaChu::VoiMoTa: return "Tượng: đi chéo 2 ô, không qua sông, có thể bị chặn mắt Tượng.";
        case KhoaChu::MaMoTa: return "Mã: đi hình chữ L; bị chặn nếu ô chân Mã có quân.";
        case KhoaChu::PhaoMoTa: return "Pháo: đi như Xe; khi bắt phải nhảy qua đúng một quân.";
        case KhoaChu::TuongMoTa: return "Tướng: đi 1 ô trong cung; hai Tướng không được nhìn thẳng nhau.";
        case KhoaChu::SiMoTa: return "Sĩ: đi chéo 1 ô và luôn ở trong cung.";
        case KhoaChu::TotMoTa: return "Tốt: tiến 1 ô; qua sông được đi ngang, không được lùi.";
        case KhoaChu::ChieuVaKetThuc: return "Chiếu và kết thúc";
        case KhoaChu::ChieuVaKetThucNoiDung: return "Khi bị chiếu, bạn phải đỡ chiếu ngay. Chiếu hết, hết nước hợp lệ hoặc hết giờ sẽ kết thúc ván.";
        case KhoaChu::DieuKhien: return "Điều khiển";
        case KhoaChu::DieuKhienNoiDung: return "Chuột: chọn quân/ô đến và các nút hành động. Bàn phím: WASD + Enter; U hoàn tác, R xin thua, O cầu hòa, Esc đóng.";
        case KhoaChu::LuuTaiLichSu: return "Lưu, tải và lịch sử";
        case KhoaChu::LuuTaiLichSuNoiDung: return "Mở nút ba chấm để Lưu, xem Lịch sử, Hướng dẫn hoặc Cài đặt. F5 lưu nhanh; H bật/tắt lịch sử.";
        case KhoaChu::XinThua: return "XIN THUA";
        case KhoaChu::CauHoa: return "CẦU HÒA";
        case KhoaChu::HoanNuoc: return "HOÀN TÁC";
        case KhoaChu::MenuPhu: return "Tùy chọn";
        case KhoaChu::XacNhanXinThua: return "Xác nhận đầu hàng ván này?";
        case KhoaChu::DeNghiHoa: return "Đối thủ có chấp nhận hòa?";
        case KhoaChu::ChapNhan: return "Chấp nhận";
        case KhoaChu::TuChoi: return "Từ chối";
        case KhoaChu::KhongTheHoan: return "Chưa có nước để hoàn tác";
        case KhoaChu::DaHoan: return "Đã hoàn tác nước đi";
        case KhoaChu::Hoa: return "Ván đấu hòa";
        case KhoaChu::DaXinThua: return "Đầu hàng";
        case KhoaChu::CoVanLuu: return "Có ván đã lưu";
        case KhoaChu::ChuaCoVanLuu: return "Chưa có ván lưu";
        case KhoaChu::TongQuan: return "Bắt đầu chơi";
        case KhoaChu::LuatTungQuan: return "Luật từng quân";
        case KhoaChu::CachChoiNgan: return "1. Chọn quân thuộc phe đang đến lượt.\n2. Chấm xanh là điểm có thể đi; vòng đỏ là quân có thể bắt.\n3. Chọn giao điểm đích để thực hiện nước đi.\n4. Bảo vệ Tướng và chiếu hết Tướng đối phương để thắng.";
        case KhoaChu::DieuKhienNgan: return "Chuột: chọn quân rồi chọn điểm đến; rê chuột để xem tên quân.\nWASD: di chuyển con trỏ | Enter: chọn hoặc xác nhận.\nGợi ý: bật/tắt dấu nước đi | U: hoàn tác | H: lịch sử.\nF5: lưu | R: xin thua | O: cầu hòa | Esc: quay lại.";
        case KhoaChu::ChonVanLuu: return "CHỌN VÁN ĐÃ LƯU";
        case KhoaChu::KhongCoTepLuu: return "Chưa có tệp lưu nào";
        case KhoaChu::DangTai: return "ĐANG TẢI...";
        case KhoaChu::GoiYNuocDi: return "GỢI Ý";
        case KhoaChu::Trang: return "Trang";
        case KhoaChu::NhomThucHien: return "Nhóm thực hiện";
        case KhoaChu::GiangVienHuongDan: return "Giảng viên hướng dẫn";
        case KhoaChu::ThanhVien: return "Thành viên";
        }
    }

    switch (khoa)
    {
    case KhoaChu::TieuDe: return "Xiangqi";
    case KhoaChu::VanMoi: return "New Game";
    case KhoaChu::TaiVan: return "Load Game";
    case KhoaChu::CaiDat: return "Settings";
    case KhoaChu::GioiThieu: return "About";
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
    case KhoaChu::TenNguoiChoiDo: return "Red player name";
    case KhoaChu::TenNguoiChoiXanh: return "Teal player name";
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
    case KhoaChu::MoHuongDan: return "Guide";
    case KhoaChu::TieuDeCaiDat: return "SETTINGS";
    case KhoaChu::TieuDeHuongDan: return "GUIDE";
    case KhoaChu::AmThanh: return "AUDIO";
    case KhoaChu::AmNhac: return "Music";
    case KhoaChu::HieuUng: return "Effects";
    case KhoaChu::Bat: return "ON";
    case KhoaChu::Tat: return "OFF";
    case KhoaChu::MacDinh: return "Default";
    case KhoaChu::ApDung: return "Apply";
    case KhoaChu::MeoThanhTruot: return "Mouse: click/drag  |  Keys: Left/Right, Home/End";
    case KhoaChu::TrangTruoc: return "Previous";
    case KhoaChu::TrangSau: return "Next";
    case KhoaChu::MucTieu: return "Quick start";
    case KhoaChu::MucTieuNoiDung: return "Checkmate the opposing General, or leave the opponent with no legal move.";
    case KhoaChu::LuotVaBatQuan: return "Turns and captures";
    case KhoaChu::LuotVaBatQuanNoiDung: return "Players alternate one move. Move onto an enemy piece to capture it; your own General may never remain in check.";
    case KhoaChu::BayQuanCo: return "The seven pieces";
    case KhoaChu::XeMoTa: return "Rook: moves any distance orthogonally; cannot jump.";
    case KhoaChu::VoiMoTa: return "Elephant: moves two points diagonally, stays on its side, and its eye can be blocked.";
    case KhoaChu::MaMoTa: return "Horse: moves in an L; a piece beside it can block the leg.";
    case KhoaChu::PhaoMoTa: return "Cannon: moves like a Rook; captures by jumping exactly one screen.";
    case KhoaChu::TuongMoTa: return "General: moves one point inside the palace; Generals may not face each other.";
    case KhoaChu::SiMoTa: return "Advisor: moves one point diagonally and stays inside the palace.";
    case KhoaChu::TotMoTa: return "Soldier: moves forward; after crossing the river it may move sideways, never backward.";
    case KhoaChu::ChieuVaKetThuc: return "Check and game end";
    case KhoaChu::ChieuVaKetThucNoiDung: return "A check must be answered immediately. Checkmate, no legal moves, or time expiry ends the game.";
    case KhoaChu::DieuKhien: return "Controls";
    case KhoaChu::DieuKhienNoiDung: return "Mouse: select pieces, destinations, and actions. Keyboard: WASD + Enter; U undo, R resign, O offer draw, Esc closes.";
    case KhoaChu::LuuTaiLichSu: return "Save, load, and history";
    case KhoaChu::LuuTaiLichSuNoiDung: return "Open the three-dot menu for Save, History, Guide, or Settings. F5 saves quickly; H toggles move history.";
    case KhoaChu::XinThua: return "RESIGN";
    case KhoaChu::CauHoa: return "OFFER DRAW";
    case KhoaChu::HoanNuoc: return "UNDO";
    case KhoaChu::MenuPhu: return "More";
    case KhoaChu::XacNhanXinThua: return "Resign this game?";
    case KhoaChu::DeNghiHoa: return "Does the opponent accept the draw?";
    case KhoaChu::ChapNhan: return "Accept";
    case KhoaChu::TuChoi: return "Decline";
    case KhoaChu::KhongTheHoan: return "There is no move to undo";
    case KhoaChu::DaHoan: return "Move undone";
    case KhoaChu::Hoa: return "Draw";
    case KhoaChu::DaXinThua: return "Resignation";
    case KhoaChu::CoVanLuu: return "Saved game available";
    case KhoaChu::ChuaCoVanLuu: return "No saved game";
    case KhoaChu::TongQuan: return "Getting started";
    case KhoaChu::LuatTungQuan: return "Piece rules";
    case KhoaChu::CachChoiNgan: return "1. Select a piece belonging to the side whose turn it is.\n2. Green dots are legal destinations; red rings are capturable pieces.\n3. Select a destination intersection to make the move.\n4. Protect your General and checkmate the opposing General to win.";
    case KhoaChu::DieuKhienNgan: return "Mouse: select a piece, then a destination; hover to see its name.\nWASD: move cursor | Enter: select or confirm.\nMoves: toggle move hints | U: undo | H: history.\nF5: save | R: resign | O: offer draw | Esc: back.";
    case KhoaChu::ChonVanLuu: return "SELECT SAVED GAME";
    case KhoaChu::KhongCoTepLuu: return "No save files found";
    case KhoaChu::DangTai: return "LOADING...";
    case KhoaChu::GoiYNuocDi: return "MOVES";
    case KhoaChu::Trang: return "Page";
    case KhoaChu::NhomThucHien: return "Development team";
    case KhoaChu::GiangVienHuongDan: return "Supervisor";
    case KhoaChu::ThanhVien: return "Members";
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
