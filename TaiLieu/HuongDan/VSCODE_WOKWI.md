# Chạy Wokwi trực tiếp trong VS Code

Dự án dùng một file nguồn duy nhất là `sketch.ino`. PlatformIO biên dịch file này và Wokwi for VS Code chạy firmware vừa tạo với mạch trong `diagram.json`.

## 1. Extension cần có

- **PlatformIO IDE** (`platformio.platformio-ide`).
- **Wokwi Simulator** (`wokwi.wokwi-vscode`).
- **Live Preview** của Microsoft (`ms-vscode.live-server`) để mở `dashboard_3d.html`.

Máy hiện tại đã cài cả ba extension. Nếu VS Code hiện **Restricted Mode**, hãy bấm vào dòng đó và chọn **Trust** cho thư mục đồ án.

## 1.1. Mở đúng đường dẫn không dấu

Toolchain ESP32 trên Windows có thể lỗi khi đường dẫn chứa dấu tiếng Việt. Chạy script sau một lần:

```powershell
powershell -ExecutionPolicy Bypass -File .\SETUP_PROJECT.ps1
```

Script tạo Junction theo tài khoản Windows hiện tại tại:

`%USERPROFILE%\wokwi-nhom25`

Hãy dùng **File → Open Folder** và mở thư mục junction trên, sau đó có thể mở `Nhom25-Wokwi.code-workspace`. Đây chỉ là đường dẫn tắt trỏ tới thư mục đồ án hiện tại, không phải bản sao; sửa file ở một bên thì bên còn lại cũng thay đổi ngay.

## 2. Kích hoạt Wokwi lần đầu

1. Nhấn `F1` hoặc `Ctrl+Shift+P`.
2. Chạy lệnh **Wokwi: Request a New License**.
3. Cho phép VS Code mở trình duyệt, đăng nhập Wokwi và bấm **Get Your License**.
4. Cho phép trình duyệt gửi license trở lại VS Code.

Chỉ cần làm phần này một lần cho máy tính.

## 3. Build firmware

PlatformIO biên dịch thông qua `src/main.cpp`; file này chỉ include `sketch.ino`. Vì vậy toàn bộ mã nguồn chính vẫn chỉnh sửa tại `sketch.ino`.

Sau khi build và khởi động lại Wokwi, có thể kiểm tra toàn bộ MQTT publish/subscribe/reconnect bằng:

```powershell
node .\KiemThu\VERIFY_WEEK4_MQTT.js
```

Kết quả đạt phải có đủ bốn dòng `DAT 1/4` đến `DAT 4/4`.

1. Mở thư mục `%USERPROFILE%\wokwi-nhom25` trong VS Code, không chỉ mở riêng một file.
2. Nhấn biểu tượng PlatformIO hình đầu người ngoài hành tinh ở thanh bên trái.
3. Chọn **Project Tasks → esp32dev → General → Build**.
4. Chờ terminal báo `SUCCESS`.

Có thể dùng dấu tích ✓ của PlatformIO ở thanh trạng thái dưới cùng để build nhanh.

## 4. Chạy Wokwi trong VS Code

1. Sau khi build thành công, nhấn `F1`.
2. Chạy **Wokwi: Start Simulator**.
3. Tab mô phỏng sẽ dùng `diagram.json` và tự mở Serial Monitor.
4. Giữ tab mô phỏng đang hiển thị để Wi-Fi/MQTT tiếp tục chạy.

Mỗi khi sửa `sketch.ino`, hãy **Build lại trước**, sau đó Wokwi sẽ nạp lại firmware mới.

Nếu PlatformIO báo lỗi đường dẫn có ký tự lạ như `N\xe3m` hoặc `K?`, nghĩa là VS Code đang mở đường dẫn gốc có dấu. Đóng workspace đó và mở lại bằng `%USERPROFILE%\wokwi-nhom25`.

## 5. Mở dashboard 3D

1. Mở `dashboard_3d.html`.
2. Chọn **Show Preview** bằng Live Preview.
3. Khi Wokwi đang chạy và đã kết nối HiveMQ, dashboard sẽ hiện `MQTT ONLINE`.
4. Các nút **A → B · Vào** và **B → A · Ra** gửi lệnh MQTT thẳng tới ESP32 đang chạy trong Wokwi.

## Các file liên kết

- `sketch.ino`: code ESP32 duy nhất.
- `platformio.ini`: cấu hình build và thư viện.
- `wokwi.toml`: đường dẫn firmware cho Wokwi VS Code.
- `diagram.json`: mạch mô phỏng.
- `dashboard_3d.html`: giao diện điều khiển/giám sát.
