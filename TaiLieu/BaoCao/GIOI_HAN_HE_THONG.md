# Giới hạn và giả định của hệ thống

## 1. Mô hình cảm biến

- Hai PIR đại diện cho hai vùng phát hiện A và B ở hai phía cửa.
- PIR là cảm biến hồng ngoại thụ động và phát hiện chuyển động trong vùng rộng; đây không phải cảm biến cắt tia hẹp.
- FSM giả định một người hoàn tất chuỗi A→B hoặc B→A trong 8 giây.
- Hai người đi sát nhau, đi ngược chiều đồng thời hoặc đứng lâu giữa hai vùng có thể tạo chuỗi không xác định. Khi đó FSM chờ cảm biến nhả hoặc reset theo timeout để tránh đếm lặp.

## 2. Quy tắc barie

- Khi còn chỗ, A kích hoạt trước sẽ mở barie và chờ B xác nhận lượt vào.
- Khi cửa hàng đầy, A kích hoạt được xem là một lần yêu cầu vào bị từ chối; barie giữ đóng và không cần chờ B.
- Khi `current = 0`, B kích hoạt không làm giảm bộ đếm và barie giữ đóng.
- Nếu quản trị viên hạ MAX thấp hơn số người hiện có, hệ thống chuyển sang `qua_tai` nhưng không tự thay đổi bộ đếm.

## 3. MQTT và bảo mật

- HiveMQ Public Broker phục vụ mô phỏng; hệ thống dùng prefix riêng để giảm nguy cơ trùng topic.
- Token nằm trong source của dashboard nên chỉ giúp tránh command gửi nhầm. Token không thay thế đăng nhập, ACL hoặc chứng chỉ TLS trong hệ thống thật.
- Telemetry và device status được retained; MQTT Last Will báo `offline` khi ESP32 mất kết nối bất thường.
- Node-RED lưu event log trong memory, do đó log runtime mất khi Node-RED khởi động lại. Các log minh chứng quan trọng được lưu riêng trong thư mục `MinhChung`.

## 4. Phạm vi mô phỏng

- Wokwi mô phỏng GPIO, Wi-Fi, MQTT và actuator; không đánh giá sai số cảm biến hay nhiễu môi trường thật.
- Dashboard 3D minh họa luồng người và trạng thái cửa, không phải mô hình hình học chính xác của cửa hàng.
- Nếu triển khai thật nên dùng cảm biến cắt tia IR/ToF hoặc camera, broker riêng, MQTT TLS, ACL và cơ chế lưu trữ lâu dài.
