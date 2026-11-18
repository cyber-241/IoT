# Nhóm 25 - Đề tài 52

## 1. Thành phần mô phỏng

- ESP32 DevKit V1.
- PIR A ở phía ngoài cửa, nối GPIO 18.
- PIR B ở phía trong cửa, nối GPIO 19.
- LCD 20x4 I2C, LED xanh, LED đỏ, buzzer và servo barie ở GPIO 13.
- MQTT HiveMQ, Node-RED và dashboard 3D.

Hai PIR trong `diagram.json` đã được đặt:

- `delayTime = 0.5` giây.
- `inhibitTime = 0.1` giây.
- `retrigger = 0`.

## 2. Chạy trên Wokwi

1. Tạo hoặc mở project ESP32 trên Wokwi.
2. Chép nội dung `sketch.ino`, `diagram.json` và `libraries.txt` vào các tab cùng tên trên Wokwi.
3. Kiểm tra Library Manager có `LiquidCrystal I2C`, `PubSubClient`, `ArduinoJson` và `ESP32Servo`.
4. Bấm Start Simulation.
5. Chờ Serial Monitor báo Wi-Fi và MQTT đã kết nối.

Nếu muốn chạy hoàn toàn trong VS Code, xem `VSCODE_WOKWI.md`. Dự án đã có sẵn `platformio.ini` và `wokwi.toml`; PlatformIO build trực tiếp file `sketch.ino`, sau đó lệnh **Wokwi: Start Simulator** chạy mạch trong `diagram.json`.

## 3. Kịch bản demo bắt buộc

### Khách đi vào

1. Bấm PIR A và chọn **Simulate Motion**.
2. Khi còn chỗ, barie mở; trong vòng 8 giây bấm PIR B và chọn **Simulate Motion**.
3. Kết quả: Serial hiển thị `A -> B`, tổng vào và số người hiện tại tăng 1. Khi cả hai PIR tắt, barie đóng lại.

### Khách đi ra

1. Bấm PIR B trước.
2. Barie mở; trong vòng 8 giây bấm PIR A.
3. Kết quả: Serial hiển thị `B -> A`, tổng ra tăng 1 và số người hiện tại giảm 1. Khi hai PIR tắt, barie đóng.

### Tình huống lỗi

- Chỉ kích hoạt A hoặc B: sau 8 giây hệ thống timeout, không đếm và đóng barie.
- Kích hoạt đồng thời A và B khi đang IDLE: hệ thống chờ hai cảm biến nhả rồi mới nhận chuỗi mới.
- Phát hiện đi ra khi số người hiện tại bằng 0: hệ thống bỏ qua, không tạo số âm.

### Tình huống đủ MAX và từ chối khách

1. Đặt MAX bằng 2 từ dashboard.
2. Chạy hai lượt A -> B: hệ thống đạt `2 / 2`, trạng thái `ĐÃ ĐẦY`, LED đỏ bật và barie đóng.
3. Kích hoạt PIR A lần thứ ba. Không cần kích hoạt PIR B.
4. Kết quả đúng: barie vẫn đóng, số người hiện tại vẫn là 2, tổng lượt vào không tăng, `Lượt vào bị từ chối` tăng 1 và còi/MQTT alert được kích hoạt.
5. Để cho khách ra, kích hoạt B rồi A. Barie mở cho chiều ra, số người giảm còn 1 và hệ thống lại nhận khách vào.

Trạng thái `QUÁ TẢI` chỉ còn dùng cho trường hợp quản trị viên hạ MAX xuống thấp hơn số người đang có, không phải để cho người thứ ba đi vào.

## 4. Chạy giao diện 3D trong VS Code

1. Mở đường dẫn không dấu `C:\Users\Admin\wokwi-nhom25` bằng VS Code. Đây là Junction trỏ tới đúng thư mục đồ án, không tạo bản sao code.
2. Nếu góc dưới trái đang hiện **Restricted Mode**, bấm vào đó và chọn **Trust** cho thư mục đồ án.
3. Cài extension **Live Preview** của Microsoft (có dấu xác minh màu xanh). Không cài Five Server đang có nhãn `retired`.
4. Mở `dashboard_3d.html`, nhấn chuột phải và chọn **Show Preview**, hoặc nhấn biểu tượng Preview ở góc trên phải.
5. Giữ mô phỏng Wokwi đang chạy để dashboard nhận dữ liệu MQTT.

Dashboard 3D tự kết nối:

- Broker: `wss://broker.hivemq.com:8884/mqtt`
- Telemetry: `nhom25/store/data`
- Sự kiện vào/ra/từ chối: `nhom25/store/event`
- Cảnh báo: `nhom25/store/alert`
- Điều khiển: `nhom25/store/command`

Hai nút **A -> B - Vào** và **B -> A - Ra** gửi lệnh MQTT trực tiếp tới ESP32 trên Wokwi. Firmware tạo chuỗi PIR ảo tương đương, điều khiển servo/LCD/còi, cập nhật số đếm rồi gửi kết quả trở lại dashboard. Vì vậy phải giữ Wokwi ở trạng thái đang chạy và góc phải dashboard phải hiện `MQTT online`.

Khi nhập giới hạn mới vào ô **MAX**, dashboard giữ nguyên số đang nhập trong lúc telemetry tiếp tục cập nhật. Nhấn **Đặt MAX** để gửi lệnh `set_max:N` về ESP32.

Dashboard và Node-RED gửi command dưới dạng JSON có token mô phỏng. Góc điều khiển của dashboard hiển thị `OPERATOR · AUTH OK`; command dạng chuỗi thuần hoặc sai token sẽ bị ESP32 từ chối.

Lưu ý: lệnh từ dashboard không thể làm chính hình cảm biến PIR trên trang Wokwi đổi màu, nhưng Serial Monitor, LCD, servo, LED, còi và toàn bộ kết quả đếm vẫn hoạt động giống chuỗi PIR thật.

## 5. Import Node-RED

1. Mở Node-RED.
2. Chọn Menu -> Import -> Clipboard.
3. Dán toàn bộ nội dung `nodered_flow.json`.
4. Chọn Import và Deploy.

Flow nhận topic `nhom25/store/event`, phân biệt sự kiện `IN`, `OUT`, `DENIED`, theo dõi `gate_open` và cảnh báo khi số lượt bị từ chối tăng.
