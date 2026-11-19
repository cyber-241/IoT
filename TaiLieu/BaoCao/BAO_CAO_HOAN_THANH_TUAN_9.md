# Báo cáo hoàn thành tuần 9 - System Test và Documentation

**Nhóm:** 25  
**Đề tài:** 52 - Đếm khách vào/ra và giới hạn số người  
**Ngày regression 14/14:** 24/10/2026

**Ngày build và rà soát cuối:** 19/11/2026
**Phạm vi:** mô phỏng, không chế tạo phần cứng vật lý

## 1. Mục tiêu tuần 9

- Kiểm thử hồi quy toàn hệ thống sau khi tích hợp Wokwi, MQTT, Node-RED và dashboard.
- Kiểm tra các trường hợp bình thường, biên, bất thường và bảo mật lệnh điều khiển.
- Xác nhận firmware vẫn build thành công.
- Chuẩn hóa tài liệu vận hành, topic/payload và minh chứng kiểm thử.
- Đưa hệ thống về trạng thái sạch sau kiểm thử để sẵn sàng demo.

## 2. Môi trường kiểm thử

| Thành phần | Cấu hình |
|---|---|
| Thiết bị mô phỏng | ESP32 trên Wokwi for VS Code |
| Cảm biến | 2 PIR: A ngoài cửa, B trong cửa |
| Cơ cấu chấp hành | LCD2004, LED đỏ/xanh, buzzer, servo barie |
| Broker | HiveMQ Public, MQTT TCP cổng 1883 |
| Middleware | Node-RED 5.0.9 tại `127.0.0.1:1880` |
| Ứng dụng | Dashboard 3D tại `127.0.0.1:4173/dashboard_3d.html` |
| Firmware build | PlatformIO, board `esp32dev`, Arduino framework |

## 3. Kết quả build firmware

- Kết quả: **SUCCESS**.
- RAM: **49.112 / 327.680 byte (15,0%)**.
- Flash: **1.069.558 / 1.310.720 byte (81,6%)**.
- Firmware đã chuyển sang `JsonDocument` của ArduinoJson 7. Các cảnh báo build còn lại đến từ thư viện `LiquidCrystal_I2C` và `ESP32Servo`, không phải logic của đồ án và không làm thất bại build.

## 4. Kết quả regression

Script: `KiemThu/VERIFY_WEEK9_REGRESSION.js`  
Log gốc: `MinhChung/minh_chung_tuan_9_regression.log`

| Mã | Nội dung kiểm thử | Kết quả |
|---|---|---|
| TC01 | Kết nối HiveMQ và subscribe data/event/alert/notification/command-response/device-status | Đạt |
| TC02 | Reset toàn bộ bộ đếm, MAX=5, trạng thái an toàn | Đạt |
| TC03 | Không cho giảm số người khi cửa hàng đang rỗng | Đạt |
| TC04 | Chỉ PIR A tác động: FSM timeout, không thay đổi bộ đếm | Đạt |
| TC05 | Chỉ PIR B tác động: FSM timeout, không thay đổi bộ đếm | Đạt |
| TC06 | Chuỗi A→B: tăng một lượt vào | Đạt |
| TC07 | Chuỗi B→A: tăng một lượt ra, giảm người hiện tại | Đạt |
| TC08 | Thay đổi MAX từ xa | Đạt |
| TC09 | Đếm đến đúng MAX và chuyển trạng thái đầy | Đạt |
| TC10 | Từ chối lượt vào khi đầy, giữ barie đóng | Đạt |
| TC11 | Tăng lại MAX và trở về trạng thái an toàn | Đạt |
| TC12 | Từ chối command không phải JSON và command sai token | Đạt |
| TC13 | Node-RED gắn token cho command và tạo cảnh báo 4/5 | Đạt |
| TC14 | ESP32 tự reconnect MQTT và tiếp tục publish | Đạt |

**Tổng kết:** **14/14 ca đạt, 0 ca không đạt.**

Sau lần regression trên, namespace MQTT đã được đổi sang prefix riêng `huit/2026/nhom25/detai52/store/`. Các script kiểm thử đã được đồng bộ; firmware build lại thành công và phép thử Node-RED hai chiều bằng payload tổng hợp đã đạt. Trước buổi demo, chạy lại `VERIFY_WEEK9_REGRESSION.js` khi Wokwi đang mở để tạo log mới theo namespace này.

## 5. Lỗi phát hiện và xử lý trong tuần 9

Trong lần chạy đầu, ca reconnect đôi lúc không nhận được thông báo bắt đầu kiểm thử vì firmware publish alert QoS 0 rồi ngắt MQTT ngay. Đây là vấn đề về khả năng quan sát kết quả kiểm thử, không phải lỗi đếm người.

Đã bổ sung cờ `reconnectTestPending`. Sau khi ESP32 kết nối lại broker thành công, firmware phát:

```text
RECONNECT_TEST_OK: ESP32 da ket noi lai MQTT va tiep tuc publish.
```

Nhờ đó ca kiểm thử chỉ đạt khi có bằng chứng kết nối lại thực sự, thay vì suy luận từ telemetry thông thường.

Đồng thời bổ sung hai lệnh kiểm thử timeout:

- `simulate_timeout_a`: chỉ kích hoạt PIR A trong thời gian ngắn.
- `simulate_timeout_b`: chỉ kích hoạt PIR B trong thời gian ngắn.

Sau 8 giây, FSM phải trở về `IDLE` và không thay đổi `current`, `in`, `out`.

## 6. Trạng thái sau kiểm thử

Script tự động dọn dữ liệu sau khi hoàn tất:

- Hiện tại: **0 người**.
- Tổng vào: **0**.
- Tổng ra: **0**.
- Lượt bị từ chối: **0**.
- MAX: **5**.
- Trạng thái: **AN TOÀN**.

## 7. Tài liệu đã chuẩn hóa

- `MQTT_TOPICS_VA_PAYLOAD.md`: topic, payload, token và toàn bộ command.
- `HUONG_DAN_MO_PHONG.md`: hướng dẫn chạy mô phỏng.
- `NODE_RED_HUONG_DAN.md`: hướng dẫn khởi động và kiểm tra Node-RED.
- `VSCODE_WOKWI.md`: hướng dẫn build/chạy Wokwi trong VS Code.
- `BAO_CAO_KIEM_THU_E2E.md`: kiểm thử tích hợp hai chiều.
- `MinhChung/minh_chung_tuan_9_regression.log`: log regression thực tế.

## 8. Kết luận

Tuần 9 đã hoàn thành **100%** trong phạm vi đồ án mô phỏng. Firmware build thành công, 14/14 ca regression đạt, tài liệu vận hành và giao tiếp đã có, hệ thống được trả về trạng thái sạch và sẵn sàng cho tuần 10.
