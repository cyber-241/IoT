# MQTT Topic Map và Payload - Nhóm 25

Broker mô phỏng: `broker.hivemq.com`

- ESP32/Node-RED dùng MQTT TCP cổng `1883`.
- Dashboard trình duyệt dùng MQTT over WebSocket Secure tại `wss://broker.hivemq.com:8884/mqtt`.
- Prefix topic: `nhom25/store/`.

## Uplink: ESP32 gửi dữ liệu

| Topic | Kiểu payload | Mục đích |
|---|---|---|
| `nhom25/store/data` | JSON | Telemetry đầy đủ theo chu kỳ và sau khi trạng thái thay đổi |
| `nhom25/store/event` | JSON | Sự kiện `IN`, `OUT` hoặc `DENIED` |
| `nhom25/store/alert` | UTF-8 | Cảnh báo đầy, quá tải, command sai token và kiểm thử reconnect |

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
  "uptime_ms": 120000
}
```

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

Topic: `nhom25/store/command`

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

## Phạm vi bảo mật

Token trên là kiểm soát quyền cơ bản phục vụ mô phỏng và minh chứng phân quyền. Token nằm trong source nên không phải bí mật production. Nếu triển khai thật cần broker riêng, tài khoản MQTT, ACL theo topic và TLS/certificate.

