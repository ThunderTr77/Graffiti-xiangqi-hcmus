# Graffiti Xianqi — Cờ tướng

Đồ án C++ với giao diện 2D phong cách graffiti, sử dụng raylib và Visual Studio. Game hỗ trợ tiếng Việt và tiếng Anh.

## Nhóm thực hiện

| Thành viên | MSSV |
| --- | --- |
| Trần Gia Sang | 25310031 |
| Trương Hoài Đức | 25310050 |
| Cao Thanh Danh | 25310004 |

**Giảng viên hướng dẫn:** Trương Toàn Thịnh.

## Chức năng

- Chơi hai người trên cùng máy hoặc đấu với máy; chọn mức độ AI.
- Cờ tiêu chuẩn, cấu hình chấp quân và các thế cờ.
- Gợi ý nước đi, lịch sử nước đi, hoàn tác và làm lại.
- Đồng hồ ván đấu, xin thua và đề nghị hòa.
- Chế độ tập trung giữ bàn cờ, hai khung người chơi và nút Cài đặt.
- Lưu ván theo tên, mở lại và xem lại diễn biến ván đấu.
- Đổi giao diện bàn cờ, lật bàn, chỉnh âm lượng nhạc và hiệu ứng.
- Màn kết quả thắng/thua/hòa với âm thanh riêng.

## Build và chạy trên Windows

Yêu cầu Visual Studio trên Windows với workload **Desktop development with C++**, MSVC hỗ trợ C++17 và Windows SDK. Project sử dụng toolset mặc định của bản Visual Studio đang mở; raylib được cung cấp trong `vendor/raylib`. Đã kiểm tra build bằng Visual Studio 2022; các phiên bản khác cần được kiểm tra thêm.

Project cấu hình compiler dùng UTF-8 để chữ tiếng Việt được biên dịch nhất quán giữa các máy. Không cần đổi system locale của Windows.

1. Clone repository, giữ nguyên các thư mục `asset`, `vendor` và mã nguồn.
2. Mở `graffiti-xianqi.sln` bằng Visual Studio.
3. Nhấn **F5** hoặc **Ctrl+F5** để build và chạy; solution có cấu hình x64.
4. Có thể chọn **Release | x64** để build bản tối ưu rồi chạy `x64/Release/graffiti-xianqi.exe` trong cây thư mục repository.

Sau khi build, thư mục `x64/Release` chứa EXE, `asset/`, `vendor/fonts/`, giấy phép và các DLL runtime MSVC được chép tự động từ Visual Studio. Để gửi bản chơi được, nén và gửi toàn bộ thư mục này. Máy nhận cần Windows 10/11 x64 và driver đồ họa hỗ trợ OpenGL 3.3. Để biên dịch từ GitHub, máy nhận cần workload Desktop development with C++ và Windows SDK.

Có thể build từ Developer PowerShell for VS 2022:

```powershell
msbuild graffiti-xianqi.sln /p:Configuration=Release /p:Platform=x64
.\x64\Release\graffiti-xianqi.exe
```

Giữ `asset/` và `vendor/fonts/` bên cạnh EXE khi chuyển bản build sang thư mục hoặc máy khác. Chọn **Release x64** để gửi bản chơi được. **Debug x64** dùng runtime chẩn đoán của Visual Studio để phát triển.

Để tìm lỗi khởi động trên máy khác, chọn **Debug | x64** và chạy bằng F5. Nếu cửa sổ treo, chọn **Debug → Break All**, sau đó mở **Debug → Windows → Call Stack**. Cấu hình Debug x64 tạo file PDB để hiển thị tên hàm và dòng mã.

## Cách chơi

Chọn chế độ tại menu, nhấp vào quân của mình rồi chọn ô đích hợp lệ. Dùng các nút trên giao diện để lưu ván, xin thua, cầu hòa, hoàn tác hoặc làm lại. Mở lịch sử nước đi từ menu phụ; cuộn chuột trên danh sách để xem các nước cũ. Trang hướng dẫn trong game trình bày luật và cách di chuyển của từng quân.

Trong **Cài đặt**, bật **Tập trung (F3)** hoặc nhấn **F3** ngay trong ván để chuyển qua lại giữa hai giao diện. Game ghi nhớ lựa chọn này cho lần chơi sau. Mỗi khung người chơi hiển thị ảnh đại diện, tên và đồng hồ. Viền màu đánh dấu bên đang đi. Ván không giới hạn thời gian hiện `--:--`.

Bấm **Cài đặt** ở góc trên bên phải trong chế độ tập trung hoặc nhấn **F2** để chỉnh ngay trong ván. Bạn vẫn có thể nhấn **F5** để lưu, **U/Y** để hoàn tác hoặc làm lại, **G** để gợi ý, **R** để xin thua và **O** để cầu hòa.

Nhấn **F6** ở menu chính hoặc trong ván để xem thử hiệu ứng Thắng, Thua hoặc Hòa. Nhấn **F6/Esc** để quay lại mà không thay đổi ván.

## Cấu trúc

| Đường dẫn | Nội dung |
| --- | --- |
| `graffiti-xianqi/` | Luật cờ, AI, điều khiển ván, giao diện, lưu trữ và âm thanh |
| `asset/game/` | Tài nguyên game, chia theo nút, nền, bàn cờ, quân cờ, giao diện, âm thanh và font |
| `vendor/raylib/` | Header và thư viện raylib |
| `graffiti-xianqi.sln` | Solution Visual Studio |

File build, dữ liệu làm việc, ảnh kiểm tra và bản phác không nằm trong bản cập nhật. Các file `KiemThuLuat.*` và `KiemThuGiaoDien.*` đã được gỡ khỏi dự án; bản build thành công không thay thế việc kiểm tra thủ công mọi chức năng.

## Giấy phép

Xem [LICENSE](LICENSE) cho mã nguồn. Font đi kèm có giấy phép riêng trong `asset/game/fonts` và `asset/game/fonts/candidates`. raylib và các tài nguyên bên thứ ba tuân theo giấy phép tương ứng; giấy phép mã nguồn không tự động cấp quyền sử dụng lại mọi hình ảnh hoặc âm thanh.
