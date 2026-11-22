# MQTT Topic Map và Payload - Nhóm 25

Broker mô phỏng: `broker.hivemq.com`

- ESP32/Node-RED dùng MQTT TCP cổng `1883`.
- Dashboard trình duyệt dùng MQTT over WebSocket Secure tại `wss://broker.hivemq.com:8884/mqtt`.
- Prefix topic riêng của đồ án: `huit/2026/nhom25/detai52/store/`.

## Uplink: ESP32 gửi dữ liệu

| Topic | Kiểu payload | Mục đích |
|---|---|---|
| `huit/2026/nhom25/detai52/store/data` | JSON, retained | Telemetry đầy đủ theo chu kỳ và sau khi trạng thái thay đổi |
| `huit/2026/nhom25/detai52/store/event` | JSON | Sự kiện `IN`, `OUT` hoặc `DENIED` |
| `huit/2026/nhom25/detai52/store/alert` | UTF-8 | Cảnh báo đầy, quá tải, command sai token và kiểm thử reconnect |
| `huit/2026/nhom25/detai52/store/device/status` | UTF-8, retained | `online` khi ESP32 kết nối; MQTT Last Will phát `offline` khi mất kết nối |
| `huit/2026/nhom25/detai52/store/command/response` | JSON | Xác nhận command thành công hoặc thất bại |
| `huit/2026/nhom25/detai52/store/benchmark` | JSON, retained | Kết quả A/B `WIFI_PS_NONE` và `WIFI_PS_MIN_MODEM` |

Payload mẫu của `data`:

```json
{
  "current": 2,
  "in": 3,
  "out": 1,
  "denied": 1,
  "max": 5,
  "status": "an_toan",
  "sensor_a": false,
  "sensor_b": false,
  "fsm": "IDLE",
  "gate_open": false,
  "gate_angle": 0,
  "power_save": true,
  "power_mode": "WIFI_PS_MIN_MODEM",
  "uptime_ms": 120000
}
```

- `power_save`: kết quả firmware cấu hình Wi-Fi power-save thành công hay không.
- `power_mode`: chế độ nguồn đang được Arduino-ESP32 áp dụng. Đồ án chọn
  `WIFI_PS_MIN_MODEM` để tiết kiệm năng lượng mà vẫn duy trì MQTT và đọc PIR.

Payload mẫu của `event`:

```json
{
  "direction": "IN",
  "current": 3,
  "in": 4,
  "out": 1,
  "denied": 1,
  "max": 5,
  "status": "an_toan",
  "gate_open": true,
  "uptime_ms": 125000
}
```

## Downlink: Dashboard/Node-RED gửi command

Topic: `huit/2026/nhom25/detai52/store/command`

Mọi command hợp lệ phải là JSON có token mô phỏng:

```json
{
  "token": "nhom25-demo-52",
  "command": "get_status",
  "source": "dashboard-3d"
}
```

Các giá trị `command`:

| Command | Tác dụng |
|---|---|
| `get_status` | Yêu cầu ESP32 publish telemetry ngay |
| `benchmark_power_save` | Chạy benchmark không chặn: 8 giây không power-save và 8 giây `MIN_MODEM` |
| `reset` | Đặt lại toàn bộ bộ đếm |
| `set_max:N` | Đặt sức chứa từ 1 đến 100 |
| `buzzer_on` | Thử còi |
| `buzzer_off` | Tắt còi |
| `simulate_in` | Mô phỏng chuỗi PIR A→B |
| `simulate_out` | Mô phỏng chuỗi PIR B→A |
| `simulate_timeout_a` | Kiểm thử chỉ PIR A tác động; FSM phải timeout và không tăng/giảm bộ đếm |
| `simulate_timeout_b` | Kiểm thử chỉ PIR B tác động; FSM phải timeout và không tăng/giảm bộ đếm |
| `test_mqtt_reconnect` | Chủ động ngắt MQTT; sau khi kết nối lại ESP32 phát alert `RECONNECT_TEST_OK` và tiếp tục telemetry |

Command dạng chuỗi thuần hoặc JSON sai token bị ESP32 từ chối và phát alert `UNAUTHORIZED_COMMAND`.

Payload phản hồi command:

```json
{
  "command": "set_max:5",
  "success": true,
  "message": "Da cap nhat MAX",
  "uptime_ms": 126000
}
```

Dashboard sử dụng `device/status` kết hợp thời điểm nhận telemetry gần nhất để phân biệt kết nối tới broker và trạng thái thực của ESP32/Wokwi.

## Phạm vi bảo mật

Token trên là kiểm soát quyền cơ bản phục vụ mô phỏng và minh chứng phân quyền. Token nằm trong source nên không phải bí mật production. Nếu triển khai thật cần broker riêng, tài khoản MQTT, ACL theo topic và TLS/certificate.

