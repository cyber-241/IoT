# Node-RED - Nhóm 25, đề tài 52

## Chạy Node-RED

1. Lần đầu trên máy mới, chạy `powershell -ExecutionPolicy Bypass -File .\SETUP_PROJECT.ps1` để cài Node-RED 5.0.9 và MQTT.js.
2. Mở thư mục đồ án trong VS Code.
3. Mở Terminal > New Terminal.
4. Chạy:

   ```powershell
   powershell -ExecutionPolicy Bypass -File .\START_NODE_RED.ps1
   ```

5. Mở <http://127.0.0.1:1880>.

Node-RED nạp trực tiếp file `nodered_flow.json`. Không cần Import lại sau mỗi lần mở.

## Thứ tự chạy cả hệ thống

1. Chạy mô phỏng Wokwi trong VS Code.
2. Chạy Node-RED bằng lệnh trên.
3. Mở giao diện Node-RED tại <http://127.0.0.1:1880>.
4. Kiểm tra ba node MQTT nhận dữ liệu hiện trạng thái `connected`.
5. Nhấn nút Inject `Lấy trạng thái` để gửi lệnh `get_status` tới ESP32.

## Tự kiểm tra MQTT hai chiều

Khi Node-RED đang chạy, mở thêm một Terminal và chạy:

```powershell
node .\KiemThu\VERIFY_NODE_RED.js
```

Kết quả đạt phải có hai dòng bắt đầu bằng `DAT:`. Bài kiểm tra sẽ kiểm tra cả lệnh từ Node-RED đi ra và dữ liệu MQTT đi vào Node-RED.

Sau khi Wokwi đã chạy firmware mới, kiểm tra quyền điều khiển đầy đủ bằng:

```powershell
node .\KiemThu\VERIFY_WEEK6_AUTH.js
```

Kết quả đạt phải có `DAT 1/3`, `DAT 2/3` và `DAT 3/3`.

## Topic MQTT

| Chiều | Topic | Nội dung |
|---|---|---|
| ESP32 → Node-RED | `huit/2026/nhom25/detai52/store/data` | Số người, tổng vào/ra, MAX, trạng thái |
| ESP32 → Node-RED | `huit/2026/nhom25/detai52/store/event` | Sự kiện vào, ra hoặc bị từ chối |
| ESP32 → Node-RED | `huit/2026/nhom25/detai52/store/alert` | Cảnh báo đầy/quá tải |
| ESP32 → Node-RED | `huit/2026/nhom25/detai52/store/device/status` | Trạng thái online/offline bằng MQTT Last Will |
| Node-RED → ESP32 | `huit/2026/nhom25/detai52/store/command` | JSON có token chứa `get_status`, `reset`, `set_max:N`, `buzzer_on`, `buzzer_off` |
| ESP32 → ứng dụng | `huit/2026/nhom25/detai52/store/command/response` | Kết quả thực thi command |
| Node-RED → hệ khác | `huit/2026/nhom25/detai52/store/notification` | Thông báo tự động |

## Dừng Node-RED

Quay lại Terminal đang chạy Node-RED và nhấn `Ctrl+C`.

Node-RED tự gắn token mô phỏng bằng node `Attach Command Token`. ESP32 sẽ từ chối command không có token hoặc sai token.
