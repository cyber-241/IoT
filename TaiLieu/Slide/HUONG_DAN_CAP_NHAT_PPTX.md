# Hướng dẫn cập nhật `Nhom25_IoT.pptx`

Ngày đối chiếu: 26/10/2026  
Phạm vi: 27 slide, đối chiếu với firmware, `diagram.json`, Node-RED, dashboard 3D và regression tuần 9.

## 1. Thông tin chuẩn phải dùng thống nhất

- Cảm biến: **02 PIR Motion Sensor**, không phải nút bấm, IR receiver hay cảm biến tiệm cận.
- Vị trí: PIR A ở ngoài cửa, GPIO 18; PIR B ở trong cửa, GPIO 19.
- Mức kích hoạt: PIR active **HIGH**. Trạng thái nghỉ là LOW.
- Hướng vào: A→B. Hướng ra: B→A.
- Debounce: 40 ms. Timeout chuỗi: 8000 ms. Timeout cảm biến bị giữ: 6000 ms.
- Servo barie: GPIO 13; đóng 0°, mở 90°.
- LCD2004 I2C: SDA GPIO 21, SCL GPIO 22.
- LED xanh GPIO 4, LED đỏ GPIO 5, mỗi LED có điện trở 220 Ω.
- Buzzer: GPIO 15.
- Broker: HiveMQ Public tại `broker.hivemq.com`.
- ESP32 và Node-RED dùng MQTT TCP 1883. Dashboard dùng WSS 8884/mqtt.
- Prefix MQTT: `huit/2026/nhom25/detai52/store/`.
- Uplink chính: `data`, `event`, `alert`. Downlink: `command`. Node-RED phát thêm `notification`.
- Ứng dụng chính: **Dashboard 3D**, không phải MQTTX, Blynk hoặc Home Assistant.
- Middleware: **Node-RED 5.0.9** với 5 quy tắc tự động.
- Không có Telegram Bot trong phiên bản hiện tại.
- Command hợp lệ là JSON có token `nhom25-demo-52`.
- Kết quả kiểm thử tuần 9: **14/14 ca đạt**.
- Tiến độ hiện tại: tuần 1–9 hoàn thành; toàn đồ án khoảng 93%; tuần 10 đang hoàn thiện slide, báo cáo, video và Q&A.

## 2. Sửa chung toàn bộ PowerPoint

1. **Số trang đang sai hàng loạt.** Slide 2 hiện ghi 4, slide 3 ghi 2, slide 4–26 phần lớn ghi 5, slide 27 ghi 15. Đổi thành 1–27 theo đúng thứ tự hoặc xóa toàn bộ số trang nếu không cần.
2. Tìm và thay toàn bộ các từ/cụm sau:
   - `Cảm biến IR`, `cảm biến tiệm cận`, `nút bấm` → `cảm biến PIR`.
   - `mức cao xuống mức thấp`, `bị ngắt mức thấp` → `ngõ ra chuyển lên HIGH`.
   - `2000 millisecond` → `8000 ms`.
   - `Mosquitto` → `HiveMQ Public Broker`.
   - `MQTTX`, `Blynk`, `Home Assistant`, `Telegram Bot` → xóa khỏi mô tả triển khai; thay bằng `Dashboard 3D` và `Node-RED`.
   - `Arduino IDE` → `VS Code + PlatformIO`.
3. Không dùng cụm “vượt MAX do khách tiếp tục vào”. Firmware hiện **từ chối ngay khi đạt MAX**, giữ barie đóng và tăng biến `denied`. Trạng thái `qua_tai` chỉ có thể xuất hiện khi người quản lý hạ MAX xuống thấp hơn số người hiện tại.
4. Không mô tả Node-RED nằm giữa dashboard và HiveMQ. Node-RED và dashboard là hai MQTT client song song cùng kết nối HiveMQ.
5. Thay tất cả hình Wokwi còn hai nút bấm bằng ảnh phiên bản có **2 PIR + servo**.

## 3. Hướng dẫn theo từng slide

### Slide 1 – Trang bìa

- Giữ tên đề tài, trường, giảng viên và hai thành viên.
- Xóa dấu chấm đơn nằm dưới dòng “Giảng viên hướng dẫn”.
- Có thể đổi “Báo cáo chủ đề” thành “BÁO CÁO ĐỒ ÁN INTERNET OF THINGS”.
- Kiểm tra số trang là 1.

### Slide 2 – Bối cảnh và lý do chọn đề tài

- Nội dung cơ bản đúng.
- Đổi câu cuối thành: “Dữ liệu realtime giúp người quản lý theo dõi mật độ và phản ứng ngay khi cửa hàng đạt giới hạn.”
- Không khẳng định hệ thống có chức năng phân tích hiệu quả kinh doanh vì đồ án chưa triển khai phần analytics.
- Đổi số trang thành 2.

### Slide 3 – Mục tiêu và phạm vi

- Mục 1: thay “cặp cảm biến tiệm cận” bằng “hai cảm biến PIR đặt nối tiếp tại cửa”.
- Mục 2: thay “ngưỡng tối đa được cấu hình trên máy chủ” bằng “MAX được cấu hình từ dashboard/Node-RED và áp dụng trên ESP32”.
- Mục 3: ghi rõ “mô phỏng trong VS Code bằng PlatformIO và Wokwi Simulator”.
- Mục 4: ghi rõ “MQTT hai chiều qua HiveMQ Public Broker”.
- Thêm dòng nhỏ: “Không yêu cầu chế tạo phần cứng vật lý”.
- Đổi số trang thành 3.

### Slide 4 – Công cụ và nền tảng

- Thay toàn bộ nội dung bằng bốn nhóm:
  1. VS Code + PlatformIO + Wokwi Simulator: build và chạy ESP32 mô phỏng.
  2. HiveMQ Public Broker: MQTT TCP 1883 và WSS 8884/mqtt.
  3. Node-RED 5.0.9: parse dữ liệu, log, 5 quy tắc tự động và command auth.
  4. Dashboard 3D: HTML/CSS/JavaScript, Three.js và MQTT.js.
- Xóa MQTTX và Telegram Bot.
- Đổi số trang thành 4.

### Slide 5 – Phân tích bài toán

- Dòng cảnh báo tại chỗ: đổi “khi vượt ngưỡng” thành “khi đạt MAX hoặc phát hiện quá tải do hạ MAX”.
- Dòng đồng bộ từ xa: bổ sung dữ liệu gồm `current`, `in`, `out`, `denied`, `max`, PIR, FSM và barie.
- Thêm yêu cầu: “Không cho current nhỏ hơn 0; từ chối lượt vào khi current ≥ MAX.”
- Đổi số trang thành 5.

### Slide 6 – Nguyên lý hai PIR

- Tiêu đề nên dùng: “ĐẾM HAI CHIỀU BẰNG HAI CẢM BIẾN PIR”.
- Sửa nội dung:
  - PIR A đặt ngoài cửa, PIR B đặt trong cửa.
  - PIR không phát hiện hướng độc lập; hướng được suy ra từ thứ tự kích hoạt.
  - PIR chuyển OUT lên HIGH khi mô phỏng chuyển động.
  - A→B xác nhận vào; B→A xác nhận ra.
- Xóa mô tả chuyển từ HIGH xuống LOW.
- Đổi số trang thành 6.

### Slide 7 – FSM và khử nhiễu

- Thay toàn bộ tên trạng thái cũ bằng trạng thái thật:
  - `IDLE`: A=LOW và B=LOW.
  - `A_FIRST`: A kích hoạt trước, chờ B.
  - `B_FIRST`: B kích hoạt trước, chờ A.
  - `IN_CONFIRMED`, `OUT_CONFIRMED`: xác nhận hướng hợp lệ.
  - `ENTRY_DENIED`: đã đầy, từ chối lượt vào.
  - `BOTH_BLOCKED`: hai PIR cùng bị giữ.
- Thông số đúng: debounce 40 ms, sequence timeout 8000 ms, clear timeout 6000 ms.
- Xóa toàn bộ “2000 millisecond” và mô tả trạng thái nghỉ HIGH.
- Đổi số trang thành 7.

### Slide 8 – Use Case khách vào

- Đổi “cảm biến bị ngắt” thành “PIR chuyển HIGH”.
- Trình tự đúng: A HIGH → B HIGH → xác nhận IN → nhả cả hai PIR → IDLE.
- Bổ sung điều kiện trước khi mở barie: `current < MAX`.
- Kết quả: `total_in + 1`, `current + 1`, publish event `IN` và telemetry.
- Nếu `current >= MAX`: không đếm vào; chuyển `ENTRY_DENIED`.
- Đổi số trang thành 8.

### Slide 9 – Thuật toán vào

- Trạng thái ban đầu: hai PIR LOW.
- Khi A HIGH và còn chỗ: servo mở 90°, FSM chuyển `A_FIRST`.
- Khi B HIGH trong 8000 ms: xác nhận lượt vào.
- Nếu B không kích hoạt: đóng barie, hủy chuỗi, bộ đếm không đổi.
- Sau sự kiện: LCD/LED cập nhật và ESP32 publish `event` + `data`.
- Đổi số trang thành 9.

### Slide 10 – Use Case khách ra

- Đổi “bị ngắt” thành “chuyển HIGH”.
- Trình tự đúng: B HIGH → A HIGH → xác nhận OUT.
- Kết quả: `total_out + 1`; `current - 1` nếu current > 0.
- Nếu cửa hàng đang rỗng: bỏ qua lệnh ra và phát `SIMULATION_OUT_IGNORED` khi dùng mô phỏng từ xa.
- Đổi số trang thành 10.

### Slide 11 – Thuật toán ra và giới hạn âm

- Trạng thái nghỉ LOW, không phải HIGH.
- Timeout là 8000 ms.
- Đổi “máy chủ Mosquitto” thành “HiveMQ Public Broker”.
- Ghi rõ ESP32 publish event `OUT` và telemetry JSON.
- Giữ ý `current` không bao giờ nhỏ hơn 0.
- Đổi số trang thành 11.

### Slide 12 – Đạt giới hạn và từ chối lượt vào

- Đổi tiêu đề thành: “USE CASE 3 – ĐẠT GIỚI HẠN VÀ TỪ CHỐI LƯỢT VÀO”.
- Điều kiện chính: `current == MAX`.
- Phản hồi tại cửa: LED đỏ sáng, LCD báo đầy, servo giữ 0°, buzzer cảnh báo khi có người tiếp tục kích hoạt PIR A.
- Khi từ chối: `current` không tăng, `denied + 1`, event `DENIED`, alert `ENTRY_DENIED`.
- Node-RED phát thông báo đầy hoặc từ chối lên topic `notification`.
- Dashboard 3D hiển thị realtime.
- Xóa Telegram Bot.
- Có thể thêm dòng phụ: `qua_tai` chỉ xảy ra khi hạ MAX thấp hơn current.
- Đổi số trang thành 12.

### Slide 13 – Node-RED và downlink

- Nội dung cũ mô tả Node-RED tự sinh lệnh cảnh báo xuống ESP32 là không đúng với flow hiện tại.
- Thay bằng:
  - Subscribe `data`, `event`, `alert`.
  - Parse JSON và ghi log sự kiện.
  - Năm rule: cảnh báo 80%, đầy, denied tăng, quá tải, trở lại an toàn.
  - Publish thông báo lên `huit/2026/nhom25/detai52/store/notification`.
  - Các lệnh xuống ESP32 được đóng gói JSON và gắn token `nhom25-demo-52`.
- Xóa Blynk.
- Đổi số trang thành 13.

### Slide 14 – Dashboard 3D và điều khiển từ xa

- Đổi tiêu đề thành: “USE CASE 4 – DASHBOARD 3D VÀ ĐIỀU KHIỂN TỪ XA”.
- Tác nhân: người quản lý sử dụng trình duyệt.
- Giám sát: current, tổng vào/ra, denied, MAX, PIR A/B, FSM, barie, trạng thái MQTT và cảnh báo.
- Lệnh: `get_status`, `reset`, `set_max:N`, `buzzer_on`, `buzzer_off`, `simulate_in`, `simulate_out`.
- Kết nối: MQTT WebSocket bảo mật `wss://broker.hivemq.com:8884/mqtt`.
- Command phải có token; ESP32 từ chối JSON sai định dạng hoặc sai token.
- Xóa Blynk và Home Assistant.
- Đổi số trang thành 14.

### Slide 15 – BOM phần cứng

- Xóa ảnh bảng cũ.
- Mở `BOM.html?view=hardware` bằng Live Server, chụp toàn bộ phần “BOM phần cứng mô phỏng” và dán vào slide. Chế độ này tự ẩn bảng phần mềm để ảnh không bị lẫn nội dung.
- Ảnh phải thấy đủ 7 mục: ESP32, 2 PIR, LCD, 2 LED, buzzer, servo, 2 điện trở.
- Đổi số trang thành 15.

### Slide 16 – BOM phần mềm

- Xóa ảnh bảng cũ có MQTTX và Telegram.
- Mở `BOM.html?view=software` bằng Live Server, chụp toàn bộ phần “BOM phần mềm và dịch vụ” và dán vào slide. Chế độ này tự ẩn bảng phần cứng để không phải căn cuộn.
- Ảnh phải có VS Code/PlatformIO/Wokwi, HiveMQ, Node-RED, Dashboard 3D, thư viện và bộ regression.
- Đổi số trang thành 16.

### Slide 17 – Kiến trúc 4 tầng

- Xóa ảnh kiến trúc cũ.
- Mở `SoDoKienTruc.html`, chụp toàn bộ sơ đồ mới và dán vào slide.
- Phải nhìn rõ hai luồng:
  - ESP32 → HiveMQ → Node-RED + Dashboard.
  - Dashboard/Node-RED → HiveMQ → ESP32.
- Xóa MQTTX và Telegram khỏi hình.
- Đổi số trang thành 17.

### Slide 18 – Wiring diagram

- Đổi mọi chữ “IR” thành “PIR”.
- Danh sách chân đầy đủ:
  - PIR A OUT → GPIO 18.
  - PIR B OUT → GPIO 19.
  - LCD SDA → GPIO 21, SCL → GPIO 22.
  - LED xanh → GPIO 4 qua 220 Ω.
  - LED đỏ → GPIO 5 qua 220 Ω.
  - Buzzer → GPIO 15.
  - Servo PWM → GPIO 13; servo dùng 5V và GND.
- Không ghi “chế độ ngắt” nếu code hiện tại đọc bằng `digitalRead` + debounce.
- Đổi số trang thành 18.

### Slide 19 – Bảng cấu hình chân và tham số

- Slide 19 hiện lặp gần như toàn bộ slide 18. Nên đổi tiêu đề thành “CẤU HÌNH CHÂN VÀ THAM SỐ FIRMWARE”.
- Giữ bảng GPIO ở nửa trái.
- Nửa phải ghi:
  - Sensor active level: HIGH.
  - Debounce: 40 ms.
  - Sequence timeout: 8000 ms.
  - Clear timeout: 6000 ms.
  - Servo closed/open: 0°/90°.
  - Publish interval: 2000 ms.
  - MQTT retry: 5000 ms.
- Đổi số trang thành 19.

### Slide 20 – Mạch hoàn chỉnh

- Hình hiện tại vẫn dùng hai nút bấm và thiếu servo. Phải thay hoàn toàn.
- Chụp Wokwi for VS Code ở trạng thái khởi động sạch: 2 PIR, servo, LCD, LED, buzzer; LCD `0/5`, `AN TOÀN`.
- Có thể ghi chú nhỏ “Firmware build bằng PlatformIO”.
- Đổi số trang thành 20.

### Slide 21 – Tình huống khách vào

- Hình hiện tại dùng nút bấm, phải thay.
- Trên dashboard nhấn “A → B · Vào” hoặc kích PIR A rồi PIR B trên Wokwi.
- Chụp trạng thái cho thấy total_in tăng, current tăng và FSM `IN_CONFIRMED`; servo mở 90° trong chuỗi.
- Tiêu đề nên thêm “A→B”.
- Đổi số trang thành 21.

### Slide 22 – Tình huống khách ra

- Hình hiện tại dùng nút bấm, phải thay.
- Bảo đảm current > 0, sau đó nhấn “B → A · Ra”.
- Chụp trạng thái total_out tăng, current giảm và FSM `OUT_CONFIRMED`.
- Tiêu đề nên thêm “B→A”.
- Đổi số trang thành 22.

### Slide 23 – Đầy và từ chối lượt vào

- Đổi tiêu đề thành: “TÌNH HUỐNG 3 – ĐẠT GIỚI HẠN VÀ TỪ CHỐI LƯỢT VÀO”.
- Không dùng hình `Hiện tại 5` nhưng `Khách vào 6` như bản cũ để minh họa quá tải.
- Cách tạo minh chứng đúng:
  1. Đặt MAX=2.
  2. Mô phỏng hai lượt vào để current=2/2.
  3. Mô phỏng thêm một lượt vào.
  4. Chụp current vẫn 2, denied tăng 1, barie đóng, LCD/LED báo đầy và có alert `ENTRY_DENIED`.
- Nên dùng ảnh dashboard 3D và Wokwi đặt cạnh nhau để thể hiện E2E.
- Đổi số trang thành 23.

### Slide 24 – Phân công Nguyễn Bảo Hân

- Đổi “Arduino IDE” thành “VS Code + PlatformIO”.
- Đổi mô tả cảm biến chung thành “2 PIR và FSM A→B/B→A”.
- Bổ sung servo barie và logic từ chối khi đầy.
- Phần mạng ghi HiveMQ Public, topic/payload, reconnect và command token.
- Có thể thêm: phụ trách kiểm thử firmware/build và regression timeout/reconnect.
- Đổi số trang thành 24.

### Slide 25 – Phân công Tô Khiết Lâm

- Đổi “cài đặt HiveMQ Broker” thành “cấu hình kết nối HiveMQ Public Broker”.
- Thay MQTTX bằng “thiết kế Dashboard 3D bằng HTML/CSS/JavaScript, Three.js và MQTT.js”.
- Xóa nhiệm vụ Telegram Bot.
- Thay bằng: xây dựng Node-RED flow, 5 rule tự động, notification, event logger và command auth.
- Bổ sung kiểm thử dashboard/Node-RED và chuẩn hóa báo cáo/minh chứng E2E.
- Đổi số trang thành 25.

### Slide 26 – Lộ trình 10 tuần

- Tuần 1–2: giữ, thêm “2 PIR + servo”.
- Tuần 3–4: đổi Mosquitto thành HiveMQ; ghi MQTT hai chiều và reconnect.
- Tuần 5–6: đổi Blynk/Telegram thành Node-RED + Dashboard 3D + token command.
- Tuần 7–8: rule bất thường, từ chối khi đầy và E2E hai chiều.
- Tuần 9: build thành công, regression 14/14, tài liệu hoàn thành.
- Tuần 10: cập nhật slide, báo cáo cuối, video demo, rehearsal và Q&A.
- Có thể thêm thanh tiến độ “Hiện tại: 93%”.
- Đổi số trang thành 26.

### Slide 27 – Kết thúc

- Giữ “XIN TRÂN TRỌNG CẢM ƠN!”.
- Đổi số trang thành 27.
- Có thể thêm một dòng nhỏ: “Nhóm 25 · Đề tài 52”.

## 4. Danh sách ảnh phải chụp lại

1. `BOM.html?view=hardware` phần cứng cho slide 15.
2. `BOM.html?view=software` phần mềm cho slide 16.
3. `SoDoKienTruc.html` cho slide 17.
4. Wokwi hoàn chỉnh có 2 PIR + servo cho slide 20.
5. Luồng A→B cho slide 21.
6. Luồng B→A cho slide 22.
7. Trạng thái đầy và `ENTRY_DENIED` trên Wokwi + dashboard cho slide 23.
8. Node-RED flow đang kết nối HiveMQ, nếu muốn thêm minh chứng vào slide 13.
9. Dashboard 3D realtime, nếu muốn thêm minh chứng vào slide 14.

## 5. Checklist cuối trước khi nộp

- Không còn từ IR, nút bấm, tiệm cận, active LOW hoặc timeout 2000 ms.
- Không còn Mosquitto, MQTTX, Blynk, Home Assistant hoặc Telegram Bot trong phần “đã triển khai”.
- Tất cả ảnh mạch có 2 PIR và servo.
- Số trang đúng 1–27.
- Slide 12 và 23 mô tả “đầy và từ chối”, không mô tả khách vẫn được vào vượt MAX.
- Slide 13 và 14 phản ánh đúng Node-RED + Dashboard 3D + token command.
- Slide 26 ghi regression 14/14 và tiến độ 93%.
