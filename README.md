# Đồ án IoT – Nhóm 25, đề tài 52

Hệ thống mô phỏng đếm khách vào/ra, giới hạn sức chứa và từ chối lượt vào khi cửa hàng đầy. Toàn bộ bài chạy bằng ESP32/Wokwi, MQTT, Node-RED và dashboard trình duyệt; không yêu cầu phần cứng thật.

## Các thành phần chính

- `sketch.ino`, `src/`, `platformio.ini`: firmware ESP32.
- `diagram.json`, `wokwi.toml`, `libraries.txt`: mạch và cấu hình Wokwi.
- `START_NODE_RED.ps1`, `nodered_flow.json`: middleware Node-RED.
- `dashboard_3d.html`: dashboard chính.
- `dashboard.html`: dashboard 2D dự phòng, dùng cùng command JSON có token.
- `BOM.html`, `SoDoKienTruc.html`: BOM và kiến trúc bốn tầng.
- `KiemThu`: script kiểm thử MQTT, xác thực command và regression.
- `MinhChung`: ảnh và log kết quả kiểm thử.
- `TaiLieu`: đề bài, đặc tả, hướng dẫn, tiến độ và slide.

## Chuẩn bị máy lần đầu

Yêu cầu: VS Code, Node.js, PlatformIO IDE và Wokwi Simulator.

Chạy script sau trong PowerShell:

```powershell
powershell -ExecutionPolicy Bypass -File .\SETUP_PROJECT.ps1
```

Script sẽ:

1. Cài Node-RED 5.0.9 và MQTT.js vào `.node-red-runtime` nếu chưa có.
2. Tạo junction không dấu tại `%USERPROFILE%\wokwi-nhom25` để tránh lỗi linker ESP32 trên Windows khi đường dẫn dự án có dấu tiếng Việt.
3. In đường dẫn cần mở bằng VS Code.

Junction chỉ là đường dẫn khác trỏ tới đúng thư mục dự án hiện tại, không phải bản sao code.

## Chạy hệ thống

1. Mở `%USERPROFILE%\wokwi-nhom25` hoặc mở `Nhom25-Wokwi.code-workspace` từ đường dẫn junction.
2. Build firmware bằng PlatformIO.
3. Chạy `Wokwi: Start Simulator` trong Command Palette.
4. Chạy Node-RED:

   ```powershell
   powershell -ExecutionPolicy Bypass -File .\START_NODE_RED.ps1
   ```

5. Mở `dashboard_3d.html` bằng Live Preview/Live Server.
6. Kiểm tra dashboard hiển thị `MQTT + ESP32 online`.

Prefix MQTT riêng của đồ án: `huit/2026/nhom25/detai52/store/`.

## Tiết kiệm năng lượng ESP32

Firmware chủ động bật Wi-Fi Modem-sleep bằng `WiFi.setSleep(WIFI_PS_MIN_MODEM)`.
Chế độ này giảm thời gian hoạt động của khối thu/phát Wi-Fi giữa các chu kỳ beacon
nhưng vẫn duy trì kết nối MQTT, vòng lặp đọc PIR và máy trạng thái xác định hướng.

Khi khởi động, LCD hiển thị ngắn trạng thái `PowerSave: MODEM`; Wokwi Terminal in
`WiFi Power Save: BAT THANH CONG` và `Power mode: WIFI_PS_MIN_MODEM`. Telemetry
trên topic `store/data` cũng có hai trường `power_save` và `power_mode` để làm
minh chứng khi demo.

Nhấn **Benchmark Power Save** trên dashboard để chạy phép thử A/B không chặn:
8 giây `WIFI_PS_NONE`, rồi 8 giây `WIFI_PS_MIN_MODEM`. Wokwi Terminal và topic
`store/benchmark` sẽ hiển thị độ trễ loop, heap, RSSI và số mẫu mất Wi-Fi/MQTT
trước–sau. Wokwi không mô phỏng dòng điện của bo mạch, vì vậy kết quả không đưa
ra số mA giả; muốn đo dòng thực phải dùng ESP32 và đồng hồ đo nguồn/phân tích công
suất ngoài mô phỏng.

## Kiểm thử cuối

Khi Wokwi và Node-RED đang chạy:

```powershell
node .\KiemThu\VERIFY_WEEK9_REGRESSION.js
```

Kết quả đạt phải có `TONG KET: DAT 14/14, KHONG DAT 0/14`.

## Bản trình chiếu

- Bản dùng để nộp và trình bày: `TaiLieu/Slide/Nhom25_IoT.pptx`.
- Ghi chú 30 slide: `TaiLieu/Slide/GHI_CHU_THUYET_TRINH_30_SLIDE.md`.
- File PowerPoint đã chứa speaker notes; file Markdown dùng để đối chiếu và chỉnh sửa nội dung.

## Lưu ý về PIR

Hai PIR trong mô phỏng đại diện cho hai vùng phát hiện A và B ở hai phía cửa. Thứ tự A→B xác nhận lượt vào; B→A xác nhận lượt ra. PIR là cảm biến hồng ngoại thụ động nhưng có vùng phát hiện rộng, nên mô hình này minh họa thuật toán xác định hướng và không thay thế hoàn toàn cảm biến cắt tia IR trong triển khai thực tế.
