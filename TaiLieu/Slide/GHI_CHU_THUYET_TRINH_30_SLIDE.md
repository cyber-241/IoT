# Ghi chú thuyết trình 30 slide – Nhóm 25 (Đề tài 52)

Bản văn nói tự nhiên, đã phân tích sâu và rõ bản chất cho các slide trọng tâm (Slide 8–22), đồng bộ 100% với speaker notes trong `TaiLieu/Slide/Nhom25_DeTai52.pptx`.

## Slide 1: Trang bìa và thông tin nhóm

Dạ em xin chào thầy và các bạn. Tụi em là Nhóm 25, gồm hai thành viên là Nguyễn Bảo Hân và Tô Khiết Lâm.

Hôm nay nhóm em xin báo cáo đề tài số 52: Hệ thống đếm khách vào ra và giới hạn số người trong cửa hàng bán lẻ thông minh. Sau đây em xin bắt đầu phần trình bày của nhóm.

## Slide 2: Bối cảnh thực tế và lý do chọn đề tài

Trong thực tế, các cửa hàng cần nắm được số khách đang có mặt để tránh quá tải và điều phối nhân viên kịp thời. Nếu để nhân viên tự đếm thủ công thì rất dễ nhầm khi khách đi qua liên tục và tốn nhân lực.

Vì vậy, nhóm xây dựng hệ thống IoT tự động nhận biết chiều khách vào hoặc ra ngay tại cửa. Khi cửa hàng đủ người, hệ thống tự động cảnh báo và chặn lượt vào mới, đồng thời cập nhật số liệu tức thời lên màn hình quản lý từ xa.

## Slide 3: Mục tiêu tổng quát và phạm vi đồ án

Đồ án đặt ra bốn mục tiêu chính. Thứ nhất là đếm hai chiều vào và ra nhờ đặt hai cảm biến chuyển động PIR nối tiếp nhau ở hai phía cửa.

Thứ hai là tự động giới hạn số người tối đa. Người quản lý có thể chỉnh giới hạn này từ xa và bo mạch ESP32 sẽ áp dụng ngay tại cửa.

Thứ ba và thứ tư là mô phỏng trọn vẹn mạch trên phần mềm Wokwi mà không cần làm mạch thật, đồng thời kết nối hai chiều qua giao thức MQTT giữa ESP32, Node-RED và giao diện giám sát 3D.

## Slide 4: Lựa chọn công cụ và nền tảng kỹ thuật

Để triển khai đồng bộ, nhóm chọn bốn nhóm công cụ chính. Về lập trình mạch, tụi em viết code trên VS Code, biên dịch bằng PlatformIO rồi nạp trực tiếp vào mạch ESP32 mô phỏng trên Wokwi.

Về truyền dữ liệu, cả hệ thống giao tiếp qua máy chủ trung gian HiveMQ bằng giao thức MQTT: ESP32 và Node-RED kết nối cổng 1883, còn giao diện web trên trình duyệt kết nối bảo mật qua cổng 8884.

Ở tầng xử lý trung gian, Node-RED lo phần kiểm tra dữ liệu, ghi nhật ký và chạy 5 quy tắc cảnh báo. Cuối cùng là giao diện giám sát 3D viết bằng web giúp theo dõi và bấm điều khiển trực quan.

## Slide 5: Phân tích chi tiết bài toán quản lý mật độ khách

Về bài toán đếm người, nhóm quy ước cảm biến PIR A đặt ngoài cửa và PIR B đặt trong cửa. Khách đi qua A trước rồi tới B là đi vào; ngược lại đi qua B rồi tới A là đi ra.

Hệ thống lưu 3 số liệu chính: tổng lượt vào, tổng lượt ra và số khách hiện tại. Số khách hiện tại luôn bằng tổng vào trừ tổng ra và được bảo vệ để không bao giờ bị âm.

Khi số khách chạm mức tối đa, cần chắn barie sẽ giữ đóng, còi và đèn đỏ báo hiệu, đồng thời ghi nhận thêm một lượt bị từ chối. Mọi thay đổi đều hiển thị ngay tại màn hình LCD ở cửa và đồng bộ lên mạng.

## Slide 6: Đếm hai chiều bằng hai cảm biến PIR

Cảm biến PIR phát hiện chuyển động dựa trên thân nhiệt của người đi qua. Khi có người, chân tín hiệu sẽ lên mức cao; khi hết người sẽ trở về mức thấp.

Một cảm biến đơn lẻ không thể biết người đi vào hay đi ra. Do đó nhóm đặt nối tiếp hai cảm biến: PIR A ở ngoài cửa nối chân GPIO 18 và PIR B ở trong cửa nối chân GPIO 19, rồi dựa vào thứ tự kích hoạt để suy ra chiều đi.

Nhóm cũng lưu ý một giới hạn thực tế: vùng quét của PIR khá rộng, không hẹp như cảm biến cắt tia. Mô hình này giúp chứng minh đúng thuật toán nhận diện hướng, còn khi lắp ngoài cửa thật nên cân nhắc cảm biến cắt tia để tránh nhiễu khi nhiều người đi sát nhau.

## Slide 7: Sơ đồ máy trạng thái và thuật toán khử nhiễu

Để tránh đếm nhầm hoặc bị kẹt, chương trình dùng máy trạng thái gồm 7 bước rất rõ ràng. Bình thường hệ thống ở trạng thái chờ.

Khi cảm biến A hoặc B báo trước, mạch sẽ chờ cảm biến còn lại trong tối đa 8 giây. Nếu đủ chuỗi A sang B thì chốt lượt vào; đủ B sang A thì chốt lượt ra. Nếu quá 8 giây mà không thấy cảm biến thứ hai thì hệ thống tự hủy, không đếm.

Ngoài ra mạch còn lọc nhiễu tín hiệu 40 mili-giây để bỏ qua xung giả, có trạng thái từ chối khi cửa hàng đầy, và tự đặt lại sau 6 giây nếu hai cảm biến cùng bị giữ quá lâu.

## Slide 8: Tình huống 1 – Đếm lượt khách vào cửa hàng

Tình huống sử dụng thứ nhất là đếm lượt khách đi từ ngoài vào trong cửa hàng. Trình tự đi theo 4 bước: cảm biến kích hoạt, kiểm tra điều kiện sức chứa, phản hồi tại cửa và gửi dữ liệu lên mạng.

Khi khách đứng vào vùng cảm biến PIR A ở ngoài cửa, ESP32 không đếm ngay mà kiểm tra trước xem số người hiện tại có nhỏ hơn mức tối đa hay không. Nếu còn chỗ, động cơ servo mở cần chắn lên 90 độ và chuyển sang trạng thái chờ cảm biến B.

Khi khách bước qua PIR B trong vòng 8 giây, hệ thống mới chốt một lượt vào: tăng tổng lượt vào và số người hiện tại lên 1, phát tiếng bíp xác nhận, cập nhật màn hình LCD, đèn LED và gửi dữ liệu qua MQTT. Khi cả hai cảm biến đều nhả về mức thấp thì cần chắn tự đóng lại 0 độ. Còn nếu ngay lúc thấy A mà cửa hàng đã đầy thì hệ thống chặn ngay, không mở cửa.

## Slide 9: Phân tích kỹ thuật thuật toán vào tại thiết bị

Slide này phân tích sâu cách thuật toán lượt vào hoạt động bên trong ESP32. Ban đầu hai cảm biến đều ở mức nghỉ và cần chắn đóng ở góc 0 độ.

Khi PIR A lên mức cao, mạch phải chờ tín hiệu giữ ổn định đủ 40 mili-giây để lọc nhiễu giả rồi mới kiểm tra sức chứa và mở cần chắn 90 độ. Lý do chưa cộng số người ở bước này là vì khách có thể chỉ đi ngang trước cửa rồi quay đi.

Trong suốt thời gian 8 giây chờ PIR B, chương trình dùng cách so sánh mốc thời gian chứ không dừng cứng vòng lặp, nên Wi-Fi, MQTT, còi và màn hình vẫn chạy bình thường. Nếu quá 8 giây không thấy B thì mạch tự đóng cần chắn, hủy lượt và giữ nguyên bộ đếm.

## Slide 10: Tình huống 2 – Đếm lượt khách ra khỏi cửa hàng

Tình huống sử dụng thứ hai là đếm lượt khách đi từ trong cửa hàng ra bên ngoài, ngược lại hoàn toàn với chiều vào.

Khách đi qua cảm biến PIR B ở trong cửa trước, ESP32 kiểm tra thấy bên trong đang có người (lớn hơn 0) thì mở cần chắn lên 90 độ và chờ cảm biến PIR A trong tối đa 8 giây. Khi thấy A thì chốt một lượt ra: tăng tổng lượt ra thêm 1 và giảm số người hiện tại đi 1.

Điểm quan trọng là lượt ra không bao giờ bị chặn dù cửa hàng đang đầy hay quá tải, vì khách ra giúp giảm tải và đưa cửa hàng trở lại trạng thái an toàn. Ngược lại, nếu cửa hàng đang trống bằng 0 người thì mạch bỏ qua luôn, giữ cần chắn đóng và không giảm bộ đếm.

## Slide 11: Phân tích kỹ thuật thuật toán ra và chống số âm

Về mặt kỹ thuật của thuật toán ra và bảo vệ chống số người âm: khi PIR B ổn định ở mức cao và số người lớn hơn 0, mạch ghi nhận mốc thời gian và chuyển sang chờ PIR A trong 8 giây. Nếu hết 8 giây không thấy A thì tự hủy lượt và đóng cần chắn.

Cơ chế chống số âm được nhóm cài ở hai lớp ngay trên ESP32: lớp thứ nhất chặn ngay từ lúc thấy PIR B khi số người bằng 0 (không mở barie và gửi cảnh báo bỏ qua); lớp thứ hai kiểm tra lại một lần nữa ngay trong hàm trừ số người, bảo đảm bộ đếm không bao giờ xuống dưới 0 dù có nhiễu hay thao tác sai.

Khi lượt ra hoàn tất, còi phát tiếng bíp trầm hơn tiếng vào để dễ phân biệt, màn hình LCD và đèn báo cập nhật ngay, cần chắn đóng về 0 độ, đồng thời sự kiện đi ra được gửi lên HiveMQ để Node-RED và giao diện 3D đồng bộ.

## Slide 12: Tình huống 3 – Đạt giới hạn và từ chối lượt vào

Tình huống sử dụng thứ ba là khi cửa hàng đã đạt giới hạn sức chứa tối đa. Lúc này đèn đỏ sáng, đèn xanh tắt, màn hình LCD hiện trạng thái đầy và cần chắn giữ chặt ở góc đóng 0 độ.

Nếu có thêm khách kích hoạt PIR A muốn vào, ESP32 chuyển thẳng sang trạng thái từ chối mà không cần chờ PIR B: giữ nguyên barie đóng, không tăng tổng lượt vào hay số người hiện tại, mà chỉ tăng bộ đếm lượt bị từ chối lên 1, bật còi hú cảnh báo nhiều nhịp và gửi sự kiện từ chối lên mạng.

Nhóm cũng phân biệt rõ hai khái niệm để không bị nhầm: trạng thái Đầy là khi số khách vừa bằng giới hạn; còn trạng thái Quá tải chỉ xảy ra khi người quản lý chủ động hạ mức giới hạn từ xa xuống thấp hơn số khách đang có mặt trong cửa hàng.

## Slide 13: Node-RED, 5 quy tắc tự động và điều khiển từ xa

Slide này trình bày luồng xử lý Node-RED thực tế đã triển khai. Trên sơ đồ có 4 nhóm màu rất rõ để thầy và các bạn dễ theo dõi:

- Khối màu tím là các khối MQTT kết nối với HiveMQ (đều hiện chấm xanh connected). Bên trái có 5 khối nhận dữ liệu từ ESP32 gồm: Store Data (số liệu trạng thái), Store Alert (cảnh báo), Person Event (sự kiện vào/ra/từ chối), ESP32 Online Status (trạng thái online/offline) và Command Response (phản hồi lệnh). Bên phải có 2 khối gửi ngược lên HiveMQ là Pub Notification (phát thông báo cảnh báo) và Send Command (gửi lệnh xuống ESP32).

- Khối màu cam là 6 khối Function viết code xử lý: Parse & Format kiểm tra JSON hợp lệ và tính phần trăm sức chứa; Alert Format gắn thêm giờ vào cảnh báo; Format IN / OUT Event đổi sự kiện vào/ra/từ chối sang tiếng Việt; Automation Rules chạy 5 quy tắc tự động (80%, đầy, từ chối, quá tải, trở lại an toàn) và nhớ trạng thái trước để không gửi lặp mỗi 2 giây; Event Logger lưu 50 sự kiện gần nhất; còn Attach Command Token ở dưới tự gắn mã xác thực (token) trước khi gửi lệnh.

- Khối màu xanh dương ở góc dưới bên trái là 3 khối Inject phát lệnh điều khiển: bấm tay Reset Counter (đặt lại bộ đếm), Get Status (lấy trạng thái) và khối Kiem tra dinh ky 30s tự hỏi trạng thái mỗi 30 giây.

- Khối màu xanh lá bên phải là 5 khối Debug dùng để theo dõi trực tiếp dữ liệu sau xử lý gồm: Gauge Data, Chart Data, Status Text, Notifications và Event Log.

## Slide 14: Tình huống 4 – Giao diện giám sát 3D và điều khiển từ xa

Tình huống sử dụng thứ tư là giao diện giám sát 3D cho người quản lý. Giao diện chạy trên trình duyệt web và kết nối trực tiếp vào máy chủ HiveMQ qua cổng bảo mật 8884.

Toàn bộ số liệu, đèn báo hai cảm biến PIR, trạng thái máy trạng thái và góc mở của cần chắn 3D đều chạy theo dữ liệu thật do ESP32 gửi lên, không phải hoạt ảnh tự chạy giả. Cụm nút mô phỏng khách vào và khách ra được đặt ngay trên khung 3D để vừa bấm vừa quan sát trực tiếp.

Giao diện còn có nhiều xử lý thực tế: kết hợp tin báo tự động của MQTT với bộ đếm 8 giây để phân biệt mất mạng máy chủ hay ESP32 bị tắt; giữ nguyên số đang gõ vào ô giới hạn để dữ liệu 2 giây không ghi đè; và có nút bật tắt loa ngay thanh tiêu đề để chủ động âm thanh khi trình diễn.

## Slide 15: Bảng danh sách phần cứng mô phỏng

Slide này liệt kê 7 thành phần phần cứng mô phỏng trên Wokwi (mục 1 đến 7), được phân nhóm bằng 3 màu nhãn ở cột Tầng IoT:

- Nhãn xanh dương (Edge + Network – mục 1): ESP32 DevKit C V4 (01 bo mạch) là trung tâm xử lý, vừa chạy FSM đếm hai chiều, kiểm soát MAX, điều khiển thiết bị tại cửa vừa kết nối Wi-Fi/MQTT.

- Nhãn xanh lá (Sensing, Local display, Status output, Protection – mục 2, 3, 4, 7): gồm 02 PIR Motion Sensor (PIR A ở GPIO 18 ngoài cửa, PIR B ở GPIO 19 trong cửa, mức active HIGH để phân biệt A→B vào và B→A ra); 01 LCD2004 I2C (SDA GPIO 21, SCL GPIO 22) hiển thị 4 dòng số liệu mà chỉ tốn 2 chân; 02 LED xanh và LED đỏ (GPIO 4/5) báo an toàn hay đầy/quá tải; cùng 02 Điện trở 220 Ω mắc nối tiếp để hạn dòng bảo vệ LED.

- Nhãn cam (Alert output, Access control – mục 5, 6): gồm 01 Piezo Buzzer (GPIO 15) phát bíp xác nhận thao tác và còi hú khi đầy/từ chối/quá tải; và 01 Servo barie (GPIO 13, đóng 0° – mở 90°) mở khi còn chỗ và giữ đóng khi đạt MAX.

## Slide 16: Bảng danh sách phần mềm và dịch vụ

Slide này liệt kê 5 nhóm phần mềm và dịch vụ (mục 8 đến 12) giúp toàn hệ thống kết nối thành một khối hoàn chỉnh, phân theo 3 màu nhãn ở cột Tầng IoT:

- Nhãn xanh dương (Build + Simulation, MQTT broker, Middleware – mục 8, 9, 10): VS Code + PlatformIO + Wokwi Simulator dùng để biên dịch mã C++ ra firmware.bin và chạy mô phỏng mạch trực tiếp; HiveMQ Public Broker (broker.hivemq.com) trung chuyển bản tin MQTT qua TCP 1883 cho ESP32/Node-RED và WSS 8884/mqtt cho trình duyệt; Node-RED 5.0.9 đảm nhiệm tầng Middleware (parse JSON, ghi log, chạy 5 quy tắc cảnh báo và gắn token cho command).

- Nhãn cam (Web application – mục 11): Dashboard 3D xây dựng bằng HTML/CSS/JavaScript kết hợp Three.js (dựng mô hình 3D) và MQTT.js (kết nối WebSocket bảo mật), hiển thị realtime số người, PIR, FSM, barie và gửi lệnh reset, đặt MAX, thử còi, mô phỏng vào/ra.

- Nhãn xanh lá (Libraries + QA – mục 12): 4 thư viện firmware (LiquidCrystal_I2C, PubSubClient, ArduinoJson, ESP32Servo) phục vụ giao tiếp ngoại vi/MQTT/JSON/servo, cùng Node.js chạy bộ kiểm thử tự động regression đạt 14/14 ca.

## Slide 17: Kiến trúc hệ thống IoT 4 tầng

Slide này trình bày kiến trúc IoT 4 tầng của hệ thống. Mỗi cột tầng có một màu viền trên đầu riêng kèm các đường mũi tên truyền dữ liệu:

- Cột viền xanh ngọc – Tầng 1 (Sensing & Physical Edge): gồm Hai cảm biến PIR (GPIO 18, 19), ESP32 và FSM (debounce 40 ms, timeout 8000 ms, chống số âm, chặn khi đầy) và Thiết bị tại cửa (LCD2004, LED xanh/đỏ, buzzer, servo 0°/90°). Logic đếm và khóa cửa nằm ngay tại đây nên rớt mạng cửa vẫn chạy an toàn.

- Cột viền xanh dương – Tầng 2 (Network & Connectivity): Wi-Fi mô phỏng Wokwi-GUEST, HiveMQ Public Broker (TCP 1883 và WSS 8884/mqtt) và MQTT hai chiều dùng prefix riêng huit/2026/nhom25/detai52/store/.

- Cột viền tím – Tầng 3 (Middleware & Automation): Node-RED 5.0.9 parse JSON, chạy Năm quy tắc tự động (80%, đầy, từ chối, quá tải, trở lại an toàn), ghi log và gắn token nhom25-demo-52 cho lệnh.

- Cột viền vàng cam – Tầng 4 (Application & User Interface): Dashboard 3D (Three.js + MQTT.js) giám sát realtime và gửi lệnh điều khiển từ xa. Ô nét đứt màu vàng giữa Tầng 3 và Tầng 4 nhấn mạnh Node-RED và Dashboard là 2 MQTT client song song cùng nối HiveMQ.

- Các mũi tên & khung dưới cùng (Luồng dữ liệu thực tế): màu xanh dương là Uplink (ESP32 → HiveMQ → Node-RED & Dashboard); màu hồng đỏ là Downlink (Dashboard/Node-RED → HiveMQ → ESP32 có token); màu xanh ngọc là Phản hồi tại cửa (ESP32 → LCD, LED, buzzer, servo).

## Slide 18: Sơ đồ nguyên lý và cấu hình chân

Slide này tổng hợp sơ đồ nguyên lý và bảng cấu hình 8 chân GPIO trên ESP32, tách rõ theo từng mục trên slide:

- Đầu vào (Input): PIR A OUT → GPIO18 (đặt ngoài cửa) và PIR B OUT → GPIO19 (đặt trong cửa), cùng hoạt động ở mức kích hoạt HIGH.

- Hiển thị (Display): LCD2004 I²C có địa chỉ giao tiếp 0x27 (lưu ý 0x27 là địa chỉ I²C, không phải số chân GPIO), nối dây dữ liệu SDA → GPIO21 và dây xung nhịp SCL → GPIO22.

- Chấp hành (Output): Servo PWM → GPIO13; Buzzer → GPIO15; LED xanh → GPIO4 và LED đỏ → GPIO5, mỗi LED đều nối qua điện trở 220 Ω hạn dòng.

- Khác biệt nguồn Wokwi và Đấu lab: Trên Wokwi, PIR và LCD cấp 3.3 V còn servo dùng đường 5 V của mô phỏng. Khi đấu lab thật, servo ưu tiên nguồn 5 V ngoài ≥ 1 A, tất cả GND phải nối chung và phải kiểm tra mức kéo lên I²C trước khi cấp LCD 5 V.

- Lưu ý cuối slide: Mạch nhóm 25 không dùng IC 74HC595 vì ESP32 đã dư chân; tài liệu mẫu chỉ được tham khảo về cách trình bày.

## Slide 19: Bảng nối chân chi tiết khi lắp mạch thực tế

Slide này trình bày bảng nối chân lab chi tiết gồm 5 cột (Khối, ESP32, Chân module, Tín hiệu, Ghi chú đấu lab) để cắm dây đúng khi triển khai mạch thật:

- Hai dòng PIR A & PIR B (GPIO18, GPIO19 – chân OUT – Digital input): PIR A đặt ngoài cửa, PIR B đặt sau theo chiều vào để nhận chuỗi A→B. Module thật như HC-SR501 thường cấp VCC 5 V nhưng chân OUT ~3.3 V và phải nối GND chung.

- Hai dòng LCD2004 I²C (GPIO21 – SDA I²C data, GPIO22 – SCL I²C clock): địa chỉ 0x27. Trên Wokwi cấp 3.3 V, còn khi đấu lab phải kiểm tra mạch backpack thực tế; nếu điện trở pull-up kéo hai đường I²C lên 5 V thì phải dùng level shifter để hạ về 3.3 V cho ESP32.

- Dòng Servo rào (GPIO13 – PWM – Control) & Buzzer (GPIO15 – Signal/+ – Tone output): Servo khuyến nghị nguồn 5 V ngoài ≥ 1 A và bắt buộc nối GND chung; Buzzer thật nếu tải dòng cao hoặc tải cảm cần thêm transistor hoặc MOSFET driver để bảo vệ chân GPIO.

- Hai dòng LED xanh (GPIO4 – An toàn) & LED đỏ (GPIO5 – Đầy/cảnh báo): chân Anode (A) nối qua điện trở 220 Ω, chân Cathode về GND; dòng ước tính lần lượt khoảng 5.0 mA và 5.9 mA, rất an toàn.

## Slide 20: Sơ đồ ghép chân của hệ thống

Slide này là sơ đồ ghép chân trực quan, chia rõ theo vị trí khối, màu mũi tên và hai thanh nguồn bên dưới:

- Khối trung tâm nền xanh dương nhạt (ESP32 DEVKIT V4): đảm nhiệm 4 vai trò chính — đọc PIR chạy FSM hướng đi, đếm người & giới hạn MAX, publish/subscribe MQTT và bật Wi-Fi power save MIN_MODEM.

- Cột bên trái (3 khối): PIR A · NGOÀI CỬA (OUT → GPIO18) và PIR B · TRONG CỬA (OUT → GPIO19) nối vào ESP32 bằng mũi tên màu cam (tín hiệu cảm biến đầu vào). Phía dưới là LCD2004 I²C (SDA → GPIO21, SCL → GPIO22, địa chỉ 0x27) nối bằng mũi tên màu xanh ngọc — dù vẽ bên trái cho cân đối nhưng chức năng là ngõ ra hiển thị.

- Cột bên phải (3 khối chấp hành đầu ra): ĐÈN TRẠNG THÁI (GPIO4/5 qua 220 Ω → LED xanh/đỏ, mũi tên xanh lá), BUZZER (GPIO15 → signal, mũi tên đỏ, ghi chú thêm driver nếu tải dòng cao) và SERVO RÀO CHẮN (GPIO13 → PWM, mũi tên cam; nguồn V+ lấy từ 5 V ngoài ≥ 1 A).

- Hai thanh ngang bên dưới: Thanh nền vàng nhạt (5 V NGOÀI) nhắc cấp nguồn riêng đủ dòng cho động cơ servo vì GPIO13 chỉ phát xung điều khiển; thanh nền xanh lá nhạt (GND CHUNG TOÀN HỆ THỐNG) nhắc tất cả các khối bắt buộc nối chung dây mát để có cùng mốc 0 V.

## Slide 21: Đặc tính điện và nguồn cấp

Slide này gồm bảng Đặc tính điện (8 hạng mục) ở trên và 2 hộp màu tóm tắt ở dưới:

- Nhóm vi điều khiển & cảm biến/LCD: ESP32 chạy logic 3.3 V (khuyến nghị nguồn ≥ 500 mA dự phòng xung dòng Wi-Fi, GPIO không chịu 5 V); PIR A/B cho ngõ ra OUT ~3.3 V (HC-SR501 lab thường cấp VCC 5 V); LCD2004 I²C dùng 3.3 V trên Wokwi, còn cấp 5 V ngoài lab cần level shifter nếu SDA/SCL bị kéo lên 5 V.

- Nhóm chấp hành & báo hiệu: Servo SG90-class (4.8–5 V) có dòng đỉnh/stall cao nên cần nguồn ngoài ≥ 1 A, tụ 470 µF và GND chung; LED đỏ và LED xanh qua 220 Ω tính theo định luật Ohm I = (3.3 − V_LED)/220 cho dòng khoảng 5.9 mA và 5.0 mA nên không được bỏ điện trở hạn dòng; Buzzer mức tín hiệu 3.3 V, tải lớn cần transistor/MOSFET.

- Dòng Wi-Fi power save (WIFI_PS_MIN_MODEM): cho bộ thu phát RF nghỉ giữa các kỳ DTIM để tiết kiệm năng lượng nhưng MQTT vẫn chạy liên tục, kèm benchmark A/B không khóa loop.

- Hai hộp màu bên dưới: Hộp nền xanh nhạt (NGÂN SÁCH NGUỒN LAB) khuyến nghị nguồn 5 V / 2 A cho toàn mô hình (tách nhánh 5 V cho servo, ESP32 tạo 3.3 V cho logic, thêm tụ 470 µF gần servo và 100 nF gần module logic). Hộp nền hồng nhạt (GIỚI HẠN CỦA MÔ PHỎNG) nêu rõ Wokwi kiểm tra thuật toán, thứ tự sự kiện và MQTT, không thay thế phép đo dòng thật hay mô-men servo trên phần cứng thật.

## Slide 22: Cấu hình chân và tham số chương trình

Slide này chốt toàn bộ cấu hình chân và tham số firmware đang chạy trong sketch.ino, chia theo 4 nhóm chính trên slide:

- Nhóm chân GPIO & tham số PIR: PIR A = 18, PIR B = 19, LCD SDA/SCL = 21/22, LED xanh/đỏ = 4/5, buzzer = 15, servo = 13. Hai PIR active HIGH, lọc nhiễu debounce = 40 ms, chờ hoàn tất chuỗi sequence timeout = 8000 ms và tự phục hồi kẹt cảm biến clear timeout = 6000 ms.

- Nhóm Servo barie: đóng ở 0° và mở ở 90°; rào chỉ mở khi chưa đạt MAX (lượt vào) hoặc khi có người đi ra (lượt ra luôn được mở để giảm mật độ).

- Nhóm truyền thông MQTT: gửi Telemetry mỗi 2000 ms, tự kết nối lại MQTT retry = 5000 ms, và tăng buffer MQTT từ mặc định 256 byte lên 768 byte để chứa đủ payload trạng thái, barie, thông tin nguồn và kết quả benchmark mà không bị lỗi cắt gói.

- Nhóm Wi-Fi power save & Benchmark: bật sẵn WIFI_PS_MIN_MODEM và đưa trạng thái vào telemetry. Lệnh benchmark_power_save chạy không chặn gồm 8 giây WIFI_PS_NONE rồi 8 giây WIFI_PS_MIN_MODEM (FSM/PIR/MQTT vẫn hoạt động bình thường) và xuất kết quả ra Wokwi Terminal lẫn topic .../store/benchmark.

## Slide 23: Mạch mô phỏng hoàn chỉnh trên Wokwi

Từ slide này trở đi là các ảnh minh chứng chạy thực tế trên mạch mô phỏng Wokwi.

Đây là trạng thái ban đầu khi mới khởi động: phía trên là hai cảm biến PIR, bên trái là ESP32 cùng hai đèn LED và còi, bên phải là servo barie và phía dưới là màn hình LCD.

Màn hình đang hiện 0 lượt vào, 0 lượt ra, số người hiện tại là 0 trên 5, trạng thái an toàn, đèn xanh sáng và cần chắn đang đóng.

## Slide 24: Minh chứng tình huống 1 – Khách vào (A → B)

Đây là minh chứng tình huống 1 sau khi có một người đi vào theo đúng thứ tự cảm biến A rồi tới cảm biến B.

Trên màn hình LCD, số khách vào tăng lên 1, khách ra bằng 0, số người hiện tại là 1 trên 5 và trạng thái vẫn là an toàn với đèn xanh sáng.

Đồng thời sự kiện đi vào đã được gửi lên Node-RED để ghi nhật ký và hiển thị hoạt ảnh người bước vào trên giao diện 3D.

## Slide 25: Minh chứng tình huống 2 – Khách ra (B → A)

Tiếp theo là minh chứng tình huống 2 khi khách đi ra theo thứ tự ngược lại từ B sang A.

Màn hình LCD cập nhật khách vào vẫn là 1, khách ra tăng lên 1 và số người hiện tại giảm về 0 trên 5. Kết quả khớp đúng công thức vào trừ ra.

Nếu lúc đang 0 người mà kích hoạt đi ra thêm lần nữa thì hệ thống sẽ bỏ qua, bảo đảm không bao giờ bị âm.

## Slide 26: Minh chứng tình huống 3 – Đạt giới hạn và từ chối vào

Đây là minh chứng tình huống 3 khi cửa hàng chạm đúng giới hạn 5 trên 5 người, với tổng 6 lượt vào và 1 lượt ra.

Lúc này đèn đỏ bật sáng, đèn xanh tắt và cần chắn giữ đóng. Khi có thêm một khách muốn đi vào, hệ thống lập tức từ chối: không tăng số người mà hiện dòng ĐẦY – TỪ CHỐI: 1 ở cuối màn hình LCD, đồng thời hú còi và gửi cảnh báo lên giao diện 3D.

Chỉ cần có 1 người đi ra thì số khách giảm còn 4 và hệ thống tự trở lại trạng thái an toàn.

## Slide 27: Phân công nhiệm vụ – Nguyễn Bảo Hân

Về phân công công việc trong nhóm, hai thành viên chia đều khối lượng 50 – 50.

Bạn Nguyễn Bảo Hân phụ trách tầng thiết bị nhúng và kết nối mạng: dựng mạch mô phỏng trên Wokwi, lập trình thuật toán đếm hai chiều, lọc nhiễu, chặn cửa khi đầy trên ESP32, cấu hình kết nối MQTT tự phục hồi và chạy kiểm thử mạch.

## Slide 28: Phân công nhiệm vụ – Tô Khiết Lâm

Bạn Tô Khiết Lâm phụ trách tầng xử lý trung gian và giao diện ứng dụng.

Cụ thể gồm cấu hình luồng xử lý Node-RED với 5 quy tắc cảnh báo và mã xác thực lệnh, xây dựng giao diện giám sát 3D trực quan, chạy kiểm thử toàn luồng hai chiều và tổng hợp tài liệu, slide báo cáo.

## Slide 29: Lộ trình thực hiện 10 tuần

Đây là lộ trình 10 tuần nhóm đã bám sát để hoàn thiện đồ án.

Hai tuần đầu phân tích bài toán và dựng mạch Wokwi. Tuần 3 đến tuần 6 hoàn thiện thuật toán đếm trên ESP32, kết nối MQTT, Node-RED, giao diện 3D và cơ chế mã xác thực.

Tuần 7 đến tuần 9 bổ sung đầy đủ 5 quy tắc tự động, xử lý tình huống bất thường và vượt qua toàn bộ 14 ca kiểm thử tự động. Tuần 10 chốt tài liệu, slide và chạy thử kịch bản demo.

## Slide 30: Lời cảm ơn và chuyển sang demo

Phần trình bày của Nhóm 25 đến đây là kết thúc.

Em xin cảm ơn thầy và các bạn đã lắng nghe. Sau đây nhóm em xin phép chuyển sang phần chạy demo trực tiếp hệ thống và rất mong nhận được góp ý, câu hỏi từ thầy và các bạn ạ.
