# Báo cáo hoàn thành tuần 4 và tuần 6

Ngày kiểm thử: 24/10/2026

## Tuần 4 - Network / Connectivity: 100%

### Hạng mục đã hoàn thành

- Thiết kế topic và payload MQTT trong `MQTT_TOPICS_VA_PAYLOAD.md`.
- ESP32 publish telemetry, event và alert.
- ESP32 subscribe command và xử lý command đã xác thực.
- Dashboard và Node-RED giao tiếp hai chiều qua HiveMQ.
- Firmware có retry Wi-Fi 10 giây và retry MQTT 5 giây theo cơ chế không chặn.
- Đã kiểm thử reconnect trực tiếp trên ESP32/Wokwi bằng command `test_mqtt_reconnect`.

### Kết quả kiểm thử tự động

| Mã | Phép thử | Kết quả |
|---|---|---|
| W4-01 | Kết nối broker và Subscribe `data/event/alert` | Đạt |
| W4-02 | Publish command có token và nhận telemetry từ ESP32 | Đạt |
| W4-03 | Gửi command chuỗi thuần không có token | ESP32 từ chối và phát `UNAUTHORIZED_COMMAND` |
| W4-04 | Yêu cầu ESP32 ngắt MQTT, chờ tự reconnect và publish lại | Đạt; telemetry tiếp tục với `uptime_ms` tăng từ 26355 lên 30388 |

Log gốc: `MinhChung/minh_chung_tuan_4_mqtt.log`.

## Tuần 6 - Application / Platform: 100%

### Hạng mục đã hoàn thành

- Dashboard 3D hiển thị telemetry, trạng thái PIR/FSM/barie và nhật ký realtime.
- Dashboard gửi lệnh get status, reset, MAX, buzzer và mô phỏng vào/ra.
- Node-RED gửi command xuống ESP32 qua node `Attach Command Token`.
- Dashboard hiển thị `DEMO TOKEN ACTIVE`, mô tả token command của môi trường mô phỏng chứ không phải đăng nhập production.
- Command dùng JSON gồm `token`, `command` và `source`.
- ESP32 chỉ thi hành command có token đúng; command sai token bị từ chối và phát alert.
- Đã ghi rõ giới hạn: token là phân quyền cơ bản cho mô phỏng; production cần broker riêng, TLS và ACL.

### Kết quả kiểm thử tự động

| Mã | Phép thử | Kết quả |
|---|---|---|
| W6-01 | Dashboard gửi command có token | ESP32 chấp nhận và trả telemetry |
| W6-02 | Node-RED tự gắn token rồi gửi `get_status` | ESP32 chấp nhận và trả telemetry |
| W6-03 | Gửi `reset` với token sai | ESP32 từ chối và phát `UNAUTHORIZED_COMMAND` |

Log gốc: `MinhChung/minh_chung_tuan_6_auth.log`.

Minh chứng giao diện: `MinhChung/minh-chung-tuan-6-dashboard-auth.png`.

## Kết luận

Tuần 4 và tuần 6 đã đáp ứng đủ nội dung 6 giờ và deliverable bắt buộc trong phạm vi đồ án mô phỏng, không sử dụng phần cứng vật lý.
