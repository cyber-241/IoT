# Báo cáo kiểm thử End-to-End - Nhóm 25, đề tài 52

Ngày kiểm thử: 24/10/2026

## Kiến trúc được kiểm thử

`Dashboard 3D ⇄ MQTT HiveMQ ⇄ ESP32/Wokwi ⇄ cảm biến và cơ cấu chấp hành`

Song song, Node-RED đăng ký cùng các topic MQTT để xử lý rule, log và cảnh báo.

## Kết quả

| Mã | Ca kiểm thử | Kết quả mong đợi | Kết quả thực tế | Đánh giá |
|---|---|---|---|---|
| TC01 | Mở dashboard khi Wokwi đang chạy | Dashboard hiện `MQTT ONLINE` và nhận trạng thái ESP32 | Nhận đúng số người, MAX, FSM và trạng thái barie | Đạt |
| TC02 | Nhấn `A → B · Vào` trên dashboard | ESP32 mô phỏng chuỗi PIR vào, tăng số người và mở barie | Số người `2 → 3`, tổng vào `2 → 3`, FSM `IN_CONFIRMED`, barie `90°` | Đạt |
| TC03 | Nhấn `B → A · Ra` trên dashboard | ESP32 mô phỏng chuỗi PIR ra và giảm số người | Số người `3 → 2`, tổng ra `0 → 1`, FSM `OUT_CONFIRMED`, barie `90°` | Đạt |
| TC04 | Đặt MAX bằng 2 khi hiện tại có 2 người | ESP32 cập nhật giới hạn và chuyển sang trạng thái đầy | Dashboard hiện `2 / 2` và `ĐÃ ĐẦY` | Đạt |
| TC05 | Thử khách vào khi đã đủ MAX | Không tăng số người; tăng lượt từ chối; barie giữ đóng; phát alert | Số người giữ `2`, lượt từ chối `0 → 1`, nhận `ENTRY_DENIED` và thông báo từ chối | Đạt |
| TC06 | Khôi phục MAX bằng 5 | Hệ thống trở lại an toàn | Dashboard hiện `2 / 5`, `AN TOÀN`; Node-RED phát thông báo trở lại an toàn | Đạt |

## Lỗi integration đã phát hiện và sửa

Telemetry từ ESP32 được gửi liên tục từng vài giây. Trước khi sửa, hàm render của dashboard luôn gán lại giá trị ô MAX, khiến số người dùng đang nhập có thể bị đổi về MAX cũ trước khi nhấn nút gửi.

Đã sửa `dashboard_3d.html` bằng cờ `maxInputDirty`: trong thời gian người dùng sửa ô MAX, telemetry vẫn cập nhật toàn bộ dashboard nhưng không ghi đè ô nhập. Sau khi gửi lệnh, ô nhập lại đồng bộ với trạng thái ESP32.

## Trạng thái sau kiểm thử

- Số người hiện tại: 2.
- Tổng lượt vào: 3.
- Tổng lượt ra: 1.
- Lượt vào bị từ chối: 1.
- MAX đã khôi phục: 5.
- Trạng thái cuối: `AN TOÀN`.

Minh chứng giao diện: `MinhChung/dashboard-e2e-da-kiem-thu.png`.

## Kiểm thử bổ sung tuần 4 và tuần 6

- ESP32/Wokwi đã tự reconnect MQTT và tiếp tục publish sau khi chủ động ngắt kết nối.
- Dashboard gửi command JSON có token và nhận telemetry phản hồi.
- Node-RED tự gắn token trước khi gửi command xuống ESP32.
- ESP32 từ chối command không có token hoặc sai token và phát `UNAUTHORIZED_COMMAND`.
- Chi tiết và log nằm trong `BAO_CAO_HOAN_THANH_TUAN_4_6.md`.

## Regression hệ thống tuần 9

- Đã chạy bộ regression tự động gồm 14 ca; kết quả **14/14 đạt**.
- Bổ sung kiểm thử timeout riêng cho PIR A và PIR B, xác nhận chuỗi không hoàn tất không làm thay đổi bộ đếm.
- Bổ sung bằng chứng reconnect `RECONNECT_TEST_OK` sau khi ESP32 kết nối lại broker.
- Script tự đưa hệ thống về `0/5`, toàn bộ bộ đếm bằng 0 và trạng thái an toàn sau kiểm thử.
- Chi tiết: `TaiLieu/BaoCao/BAO_CAO_HOAN_THANH_TUAN_9.md`; log: `MinhChung/minh_chung_tuan_9_regression.log`.
