# Hướng dẫn bảo trì bộ slide Nhóm 25

Cập nhật ngày 28/11/2026. Bản chính dùng trình bày: `TaiLieu/Slide/Nhom25_IoT.pptx`, gồm 30 slide. Ghi chú chi tiết: `GHI_CHU_THUYET_TRINH_30_SLIDE.md`.

## Thông tin thống nhất

- Nguyễn Bảo Hân và Tô Khiết Lâm. Chủ đồ án xác nhận tên Tô Khiết Lâm ngày 28/11/2026, dù PDF phân công ghi khác.
- ESP32 DevKit C V4 theo `diagram.json`. Hai PIR active HIGH: A ngoài cửa GPIO18, B trong cửa GPIO19. A→B vào, B→A ra.
- Debounce 40 ms, sequence timeout 8000 ms, clear timeout 6000 ms.
- LCD2004 I²C 0x27: SDA21, SCL22. LED xanh4, đỏ5 qua 220 Ω. Buzzer15, servo13.
- Servo đóng 0°, mở 90°. Đầy hoặc quá tải thì từ chối lượt vào, vẫn cho phép đi ra. Hạ MAX dưới current có thể tạo quá tải.
- HiveMQ TCP1883 cho ESP32/Node-RED, WSS8884/mqtt cho dashboard. MQTTX là công cụ kiểm thử tùy chọn.
- Node-RED xử lý JSON, logging, năm quy tắc và lệnh có token. Dashboard kết nối cùng broker.
- Wi-Fi power save: WIFI_PS_MIN_MODEM, không gọi là CPU light-sleep. Benchmark 8 giây NONE và 8 giây MIN_MODEM kiểm tra phần mềm. Wokwi không đo dòng điện thật.
- Mô phỏng không yêu cầu chế tạo phần cứng. Nguồn lab là đề xuất, cần kiểm tra module khi triển khai thật.

## Bố cục 30 slide hiện tại

1. Trang bìa và thông tin nhóm
2. BỐI CẢNH THỰC TẾ VÀ LÝ DO CHỌN ĐỀ TÀI
3. MỤC TIÊU TỔNG QUÁT VÀ PHẠM VI ĐỒ ÁN
4. LỰA CHỌN CÔNG CỤ VÀ NỀN TẢNG KỸ THUẬT CHUẨN HÓA
5. PHÂN TÍCH CHI TIẾT BÀI TOÁN QUẢN LÝ MẬT ĐỘ KHÁCH
6. ĐẾM HAI CHIỀU BẰNG HAI CẢM BIẾN PIR
7. SƠ ĐỒ MÁY TRẠNG THÁI FSM VÀ THUẬT TOÁN KHỬ NHIỄU
8. USE CASE 1 - ĐẾM LƯỢT KHÁCH VÀO CỬA HÀNG
9. PHÂN TÍCH KỸ THUẬT THUẬT TOÁN VÀO TẠI TẦNG THIẾT BỊ
10. USE CASE 2 - ĐẾM LƯỢT KHÁCH RA KHỎI CỬA HÀNG
11. PHÂN TÍCH KỸ THUẬT THUẬT TOÁN RA VÀ XỬ LÝ GIỚI HẠN ÂM
12. USE CASE 3 - ĐẠT GIỚI HẠN VÀ TỪ CHỐI LƯỢT VÀO
13. NODE-RED, QUY TẮC TỰ ĐỘNG VÀ ĐIỀU KHIỂN DOWNLINK
14. USE CASE 4 - DASHBOARD 3D VÀ ĐIỀU KHIỂN TỪ XA
15. BOM phần cứng mô phỏng
16. BOM phần mềm và dịch vụ
17. Kiến trúc IoT bốn tầng
18. SƠ ĐỒ NGUYÊN LÝ VÀ BẢNG CẤU HÌNH CHÂN WIRING DIAGRAM
19. BẢNG NỐI CHÂN LAB CHI TIẾT
20. SƠ ĐỒ GHÉP CHÂN CỦA HỆ THỐNG
21. ĐẶC TÍNH ĐIỆN VÀ NGÂN SÁCH NGUỒN
22. CẤU HÌNH CHÂN VÀ THAM SỐ FIRMWARE
23. MẠCH MÔ PHỎNG HOÀN CHỈNH: 2 PIR + SERVO
24. TÌNH HUỐNG 1: KHÁCH VÀO THEO CHUỖI A→B
25. TÌNH HUỐNG 2: KHÁCH RA THEO CHUỖI B→A
26. TÌNH HUỐNG 3: ĐẠT GIỚI HẠN VÀ TỪ CHỐI LƯỢT VÀO
27. PHÂN CÔNG CHI TIẾT NHIỆM VỤ - LẬP TRÌNH THIẾT BỊ
28. PHÂN CÔNG CHI TIẾT NHIỆM VỤ - XỬ LÝ MÁY CHỦ
29. LỘ TRÌNH CHI TIẾT 10 TUẦN
30. XIN TRÂN TRỌNG CẢM ƠN!

## Cập nhật và nguồn ảnh

- Slide 13: flow Node-RED toàn cảnh, các MQTT node kết nối HiveMQ. Nguồn: `MinhChung/node-red-flow-toan-canh.png`.
- Slide 14: Dashboard nhận telemetry, MQTT và ESP32 online. Nguồn: `MinhChung/dashboard-3d-toan-canh.png`.
- Slide 15–16: BOM đúng tỷ lệ, board DevKit C V4. Chụp lại từ `BOM.html?view=hardware` và `BOM.html?view=software` khi đổi linh kiện.
- Slide 19–21: bảng nối chân lab, sơ đồ ghép chân và đặc tính điện. Nguồn: `PhanCung_Lab_DacTinhDien.html`, đối chiếu `sketch.ino` và `diagram.json`.
- Slide 23–26: minh chứng Wokwi với hai PIR và servo, các ca vào/ra/từ chối.
- Ghi chú slide 28 đã sửa tên file lặp. Speaker notes trong PPT và bản Markdown cùng 30 mục.
- Số trang trang trí giữ nguyên theo yêu cầu của chủ đồ án.

## Trước buổi báo cáo

Mở PPT bằng PowerPoint trên máy trình chiếu. Khởi động Wokwi, Node-RED và dashboard, chạy thử kịch bản demo. Phân biệt log regression đã lưu với kết quả chạy mới. Báo cáo Word đã có file, người phụ trách cần chốt bản cuối và video. Chưa ghi toàn đồ án 100% trước khi nghiệm thu các phần này.
