# Xianxia Xiangqi — Cờ tướng

Đồ án C++ với giao diện 2D phong cách graffiti, sử dụng raylib và Visual Studio. Game hỗ trợ tiếng Việt và tiếng Anh.

## Tải về chơi trên Windows 10/11 (64-bit)

1. Tải [Xianxia-Xiangqi-Windows-x64.zip](https://github.com/ThunderTr77/Xianxia-xiangqi-hcmus/releases/download/v1.0.0/Xianxia-Xiangqi-Windows-x64.zip).
2. Nhấp chuột phải vào ZIP, chọn **Extract All** để giải nén toàn bộ vào một thư mục bạn có quyền ghi.
3. Mở **xianxia-xiangqi.exe** trong thư mục vừa giải nén. Giữ thư mục `asset` và các DLL bên cạnh EXE.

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
- Lưu ván theo tên, mở lại và xem lại diễn biến ván đấu.
- Đổi giao diện bàn cờ, lật bàn, chỉnh âm lượng nhạc và hiệu ứng.
- Màn kết quả thắng/thua/hòa với âm thanh riêng.

## Build và chạy trên Windows

Yêu cầu Visual Studio 2022, workload **Desktop development with C++**, toolset **MSVC v143** và Windows SDK. Mã nguồn dùng **C++17**; thư viện raylib được cung cấp trong `vendor/raylib`.

1. Clone repository, giữ nguyên các thư mục `asset`, `vendor` và mã nguồn.
2. Mở `xianxia-xiangqi.sln` bằng Visual Studio.
3. Chọn **Release | x64**, rồi **Build Solution**.
4. Chạy bằng Visual Studio hoặc mở `x64/Release/xianxia-xiangqi.exe` trong cây thư mục repository.

Có thể build từ Developer PowerShell for VS 2022:

```powershell
msbuild xianxia-xiangqi.sln /p:Configuration=Release /p:Platform=x64
.\x64\Release\xianxia-xiangqi.exe
```

Không tách riêng file EXE khỏi cây thư mục khi chạy: game cần tìm các ảnh, font và âm thanh trong `asset`. Cấu hình được kiểm tra cho bản cập nhật này là **Release x64**; không coi Win32 là cấu hình đã được xác minh.

## Cách chơi

Chọn chế độ tại menu, nhấp vào quân của mình rồi chọn ô đích hợp lệ. Dùng các nút trên giao diện để lưu ván, xin thua, cầu hòa, hoàn tác hoặc làm lại. Mở lịch sử nước đi từ menu phụ; cuộn chuột trên danh sách để xem các nước cũ. Trang hướng dẫn trong game trình bày luật và cách di chuyển của từng quân.

## Cấu trúc

| Đường dẫn | Nội dung |
| --- | --- |
| `xianxia-xiangqi/` | Luật cờ, AI, điều khiển ván, giao diện, lưu trữ và âm thanh |
| `asset/` | Các tài nguyên được chọn để chạy game |
| `vendor/raylib/` | Header và thư viện raylib |
| `xianxia-xiangqi.sln` | Solution Visual Studio |

File build, dữ liệu làm việc, ảnh kiểm tra và bản phác không nằm trong bản cập nhật. Các file `KiemThuLuat.*` và `KiemThuGiaoDien.*` đã được gỡ khỏi dự án; bản build thành công không thay thế việc kiểm tra thủ công mọi chức năng.

## Giấy phép

Xem [LICENSE](LICENSE) cho mã nguồn. Font đi kèm có giấy phép riêng trong `asset/fonts` và `asset/fonts/candidates`. raylib và các tài nguyên bên thứ ba tuân theo giấy phép tương ứng; giấy phép mã nguồn không tự động cấp quyền sử dụng lại mọi hình ảnh hoặc âm thanh.
