# Checklist demo cuối – Nhóm 25

## Trước khi trình bày

- [ ] Chạy `SETUP_PROJECT.ps1` trên máy trình bày ít nhất một lần.
- [ ] Mở VS Code bằng `%USERPROFILE%\wokwi-nhom25`.
- [ ] PlatformIO build báo `SUCCESS`.
- [ ] Wokwi chạy và Serial Monitor báo Wi-Fi/MQTT thành công.
- [ ] Node-RED mở tại `http://127.0.0.1:1880` và các MQTT node báo connected.
- [ ] Dashboard 3D hiển thị `MQTT + ESP32 online`.
- [ ] Đặt hệ thống về `0/5`, trạng thái an toàn.

## Trình tự demo đề xuất

1. Giới thiệu PIR A ngoài cửa, PIR B trong cửa và kiến trúc bốn tầng.
2. Kích hoạt A→B: `current` và tổng vào tăng, servo mở, LCD/dashboard cập nhật.
3. Kích hoạt B→A: `current` giảm nhưng không âm.
4. Đặt MAX = 2 và chạy đủ hai lượt vào: LED đỏ báo đầy, barie đóng.
5. Kích hoạt A lần nữa: `current` không tăng, `denied` tăng, buzzer/alert hoạt động.
6. Cho một người ra B→A: hệ thống trở lại an toàn và cho phép vào.
7. Chạy timeout A hoặc B để chứng minh chuỗi không hoàn tất không làm thay đổi bộ đếm.
8. Gửi command sai token hoặc chuỗi thuần để chứng minh ESP32 từ chối.
9. Chạy kiểm thử reconnect MQTT nếu còn thời gian.

## Sau demo

- [ ] Reset hệ thống về `0/5`.
- [ ] Lưu log regression mới vào `MinhChung`.
- [ ] Kiểm tra slide không bị cắt tiêu đề hoặc nội dung.
- [ ] Mỗi thành viên chuẩn bị giải thích phần mình phụ trách và một hạn chế của hệ thống.

## Câu hỏi Q&A cần chuẩn bị

- Vì sao dùng hai cảm biến và cần thứ tự A/B?
- PIR khác cảm biến cắt tia IR như thế nào?
- Tại sao dashboard và Node-RED không giao tiếp qua MQTTX?
- Điều gì xảy ra khi mạng hoặc broker mất kết nối?
- Hệ thống ngăn số người âm và từ chối lượt vào khi đầy như thế nào?
- Token hiện tại có phải cơ chế bảo mật production không?
- Nếu hai người đi đồng thời thì hệ thống có giới hạn gì?
