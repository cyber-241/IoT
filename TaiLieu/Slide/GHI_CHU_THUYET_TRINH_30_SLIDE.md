# Phân tích chi tiết nội dung 30 slide – Nhóm 25, đề tài 52

Cập nhật ngày 28/11/2026. Đồng bộ với speaker notes trong `Nhom25_IoT.pptx`. Tên Tô Khiết Lâm được chủ đồ án xác nhận. Các ảnh chụp thể hiện trạng thái tại thời điểm chụp, không thay thế kết quả kiểm thử.

## Slide 1 – Trang bìa

Dạ em xin chào thầy và các bạn. Tụi em là Nhóm 25. Hôm nay nhóm em xin phép báo cáo về Chủ đề 52: "Hệ thống đếm khách vào/ra và giới hạn số người" áp dụng trong mô hình Smart Retail. Nhóm em gồm hai thành viên là Nguyễn Bảo Hân và Tô Khiết Lâm. Sau đây em xin bắt đầu phần trình bày của nhóm.

## Slide 2 – Bối cảnh thực tế và lý do chọn đề tài

Trong thực tế, một cửa hàng cần biết số người đang có mặt để bảo đảm an toàn, tránh quá đông và hỗ trợ nhân viên điều phối khách. Nếu dùng nhân viên để đếm thủ công, kết quả có thể sai khi nhiều người đi qua liên tục hoặc khi nhân viên phải thực hiện nhiều nhiệm vụ cùng lúc.
Giải pháp được đề xuất là tự động nhận biết hướng di chuyển tại cửa. Mỗi lượt vào làm tăng số người hiện tại, còn mỗi lượt ra làm giảm số người hiện tại. Khi đạt mức tối đa, hệ thống phát cảnh báo và ngăn lượt vào mới. Dữ liệu được cập nhật liên tục nên người quản lý không cần đứng trực tiếp tại cửa mà vẫn có thể theo dõi trên Dashboard.
Giá trị của đề tài không chỉ nằm ở bộ đếm. Hệ thống còn phản hồi tại cửa bằng LCD, LED, buzzer và servo barie, đồng thời gửi dữ liệu qua MQTT tới Node-RED và Dashboard 3D. Vì vậy, đề tài thể hiện được đặc trưng của IoT: thu thập tín hiệu, xử lý tại thiết bị, truyền dữ liệu và điều khiển từ xa.

## Slide 3 – Mục tiêu tổng quát và phạm vi đồ án

Mục tiêu đầu tiên là đếm hai chiều bằng hai cảm biến PIR. Một cảm biến riêng lẻ chỉ cho biết có chuyển động, còn hai cảm biến đặt nối tiếp cho phép suy ra hướng dựa trên thứ tự kích hoạt. A rồi B được xác định là khách vào, B rồi A được xác định là khách ra.

Mục tiêu thứ hai là giới hạn sức chứa thông qua biến MAX. MAX thể hiện số người tối đa được phép có mặt. Giá trị này có thể được thay đổi từ Dashboard 3D hoặc Node-RED. ESP32 nhận giá trị mới, so sánh với current và cập nhật trạng thái an toàn, đầy hoặc quá tải.

Mục tiêu thứ ba là xây dựng toàn bộ tầng thiết bị trên Wokwi bằng ESP32, hai PIR, LCD, hai LED, buzzer và servo. Firmware được phát triển bằng VS Code và PlatformIO. Đồ án không chế tạo phần cứng thật nên Wokwi là môi trường kiểm tra chính.

Mục tiêu cuối là kết nối MQTT hai chiều. ESP32 gửi telemetry, event và alert lên broker. Dashboard hoặc Node-RED gửi command xuống ESP32. Phạm vi tập trung vào một cửa ra vào, một bộ điều khiển ESP32 và một giới hạn sức chứa dùng chung.

## Slide 4 – Công cụ và nền tảng kỹ thuật

VS Code là môi trường chỉnh sửa mã nguồn. PlatformIO quản lý cấu hình board ESP32, thư viện và quá trình biên dịch. Sau khi build, PlatformIO tạo `firmware.bin` và `firmware.elf`; Wokwi for VS Code dùng hai file này để chạy mạch mô phỏng. Như vậy, Wokwi không chỉ hiển thị hình linh kiện mà thực sự thực thi firmware đã biên dịch.

HiveMQ Public Broker đảm nhiệm việc trung chuyển MQTT. ESP32 và Node-RED dùng kết nối TCP tại cổng 1883. Dashboard chạy trong trình duyệt nên dùng MQTT over WebSocket bảo mật tại cổng 8884 với đường dẫn `/mqtt`. Các client không gửi dữ liệu trực tiếp cho nhau mà publish hoặc subscribe qua broker.

Node-RED 5.0.9 là tầng middleware. Nó nhận JSON từ ESP32, chuẩn hóa dữ liệu, lưu trạng thái, ghi nhật ký và chạy năm quy tắc tự động. Dashboard 3D được xây dựng bằng HTML, CSS và JavaScript. Three.js dựng mô hình cửa hàng, còn MQTT.js tạo kết nối MQTT WebSocket.

## Slide 5 – Bài toán quản lý mật độ khách

PIR A được quy ước đặt ngoài cửa và PIR B đặt trong cửa. Vị trí này quyết định cách hiểu thứ tự tín hiệu. Khi A kích hoạt trước B, chuyển động có hướng từ ngoài vào trong. Khi B kích hoạt trước A, chuyển động có hướng từ trong ra ngoài. Nếu chỉ một PIR kích hoạt rồi hết thời gian chờ, hệ thống không xác nhận lượt vào hoặc ra.

Ba biến chính gồm `total_in`, `total_out` và `current_people`. `total_in` lưu tổng số lượt vào đã được chấp nhận. `total_out` lưu tổng số lượt ra hợp lệ. `current_people` thể hiện số người đang có mặt và về ý nghĩa bằng tổng vào trừ tổng ra. Firmware có điều kiện bảo vệ để current không giảm xuống dưới 0.

Biến MAX quy định sức chứa. Khi current nhỏ hơn MAX, hệ thống có thể cho phép lượt vào. Khi current bằng MAX, một yêu cầu vào mới bị từ chối, servo giữ đóng và biến denied tăng. Nếu người quản lý hạ MAX xuống thấp hơn current, trạng thái chuyển thành quá tải.

Mỗi thay đổi được phản hồi tại cửa và trên mạng. LCD hiển thị số liệu, LED thể hiện trạng thái, buzzer phát âm báo và servo mô phỏng barie. ESP32 đồng thời publish dữ liệu MQTT để Node-RED và Dashboard cập nhật.

## Slide 6 – Đếm hai chiều bằng hai cảm biến PIR

PIR là cảm biến hồng ngoại thụ động, dùng để phát hiện sự thay đổi bức xạ hồng ngoại do vật thể có nhiệt độ như cơ thể người chuyển động trong vùng quan sát. Trong Wokwi, hành vi này được mô phỏng bằng nút “Simulate motion”. Khi có chuyển động, chân OUT lên HIGH; khi kết thúc, chân OUT trở về LOW.

Một PIR không thể xác định hướng vì tín hiệu HIGH giống nhau dù người đi vào hay đi ra. Vì vậy, hệ thống dùng hai PIR bố trí nối tiếp. PIR A nối GPIO 18 và đại diện phía ngoài. PIR B nối GPIO 19 và đại diện phía trong. Thứ tự xuất hiện của hai cạnh tín hiệu tạo thành thông tin hướng.

Firmware không tăng bộ đếm ngay khi cảm biến đầu tiên kích hoạt. Nó chuyển sang trạng thái chờ cảm biến thứ hai. Chỉ chuỗi A rồi B trong thời gian cho phép mới tạo sự kiện IN; chuỗi B rồi A mới tạo sự kiện OUT. Cách này hạn chế việc một người đứng gần một PIR bị tính nhầm là đã đi qua cửa.

Giới hạn mô phỏng: PIR phát hiện chuyển động trong vùng rộng, không phải cảm biến cắt tia. Vì vậy mô hình A→B/B→A minh họa thuật toán xác định hướng; triển khai thật cần hiệu chỉnh vị trí, thời gian giữ mức HIGH và chống kích hoạt chéo.

PIR phát hiện thay đổi bức xạ hồng ngoại do chuyển động, không phải cặp cảm biến thu phát chắn tia. Hai vùng phát hiện phải tách đủ rõ để suy ra thứ tự. Mô phỏng kiểm tra FSM với các chuỗi kích hoạt có kiểm soát. Hệ thống chưa xác nhận độ chính xác ngoài thực tế khi nhiều người đi sát nhau hoặc đi ngược chiều đồng thời.

## Slide 7 – FSM và khử nhiễu

FSM tổ chức quá trình xử lý thành các trạng thái rõ ràng. IDLE là trạng thái chờ, khi hai PIR không tạo một chuỗi đang xử lý. A_FIRST nghĩa là PIR A đã kích hoạt trước và firmware đang chờ PIR B. B_FIRST có ý nghĩa ngược lại.

Nếu đang ở A_FIRST và B kích hoạt trong 8.000 ms, FSM xác nhận IN_CONFIRMED. Nếu đang ở B_FIRST và A kích hoạt đúng thời gian, FSM xác nhận OUT_CONFIRMED. Nếu hết thời gian nhưng cảm biến thứ hai không xuất hiện, chuỗi bị hủy và hệ thống trở về IDLE mà không thay đổi bộ đếm.

ENTRY_DENIED biểu diễn trường hợp chuỗi vào xảy ra khi cửa hàng đã đầy. Hệ thống ghi nhận lượt bị từ chối thay vì tăng current. BOTH_BLOCKED xử lý khi hai cảm biến cùng bị giữ ở trạng thái hoạt động, tránh FSM bị kẹt vô thời hạn.

Debounce 40 ms yêu cầu tín hiệu ổn định đủ lâu trước khi công nhận thay đổi. Sequence timeout 8 giây giới hạn thời gian giữa hai cảm biến. Clear timeout 6 giây buộc hệ thống phục hồi nếu tín hiệu không trở về trạng thái bình thường. Ba tham số này giúp hệ thống vừa phản hồi nhanh vừa tránh đếm lặp hoặc đếm sai.

## Slide 8 – Use Case khách vào

Use case bắt đầu khi một khách di chuyển từ ngoài vào trong cửa hàng. Trạng thái ban đầu là FSM ở IDLE, hai PIR ở LOW và barie đóng. Khi khách đi vào vùng của PIR A, A chuyển HIGH và firmware ghi nhận A là cảm biến đầu tiên.

Trước khi mở barie, ESP32 kiểm tra current có nhỏ hơn MAX hay không. Nếu còn chỗ, servo mở từ 0 độ lên 90 độ và FSM chuyển sang A_FIRST. Khách tiếp tục di chuyển qua PIR B. Khi B kích hoạt trong thời gian cho phép, chuỗi A rồi B được xác nhận là một lượt vào hợp lệ.

Sau khi xác nhận, `total_in` tăng một và `current_people` tăng một. LCD cùng LED được cập nhật, buzzer phát tiếng xác nhận và ESP32 publish event IN. Telemetry mới chứa current, in, out, denied, max, trạng thái cảm biến, FSM và barie.

Khi hai PIR trở về LOW, servo đóng và FSM quay lại IDLE. Nếu current đã bằng MAX ngay khi A phát hiện chuyển động, hệ thống không mở barie mà chuyển sang xử lý từ chối.

## Slide 9 – Thuật toán vào tại thiết bị

Servo bắt đầu ở góc 0 độ, tương ứng với barie đóng. Khi PIR A lên HIGH, firmware không phản ứng ngay với một xung ngắn mà kiểm tra debounce. Sau khi tín hiệu ổn định, firmware kiểm tra điều kiện sức chứa.

Nếu `current_people < MAX_PEOPLE`, servo được điều khiển tới 90 độ. Thời điểm A kích hoạt được lưu để tính timeout. FSM chuyển sang A_FIRST và vòng lặp chính tiếp tục xử lý MQTT, LCD, buzzer và các nhiệm vụ khác trong lúc chờ B. Thuật toán không dùng một lệnh delay dài để chặn chương trình.

Nếu B kích hoạt trước khi đủ 8 giây, hàm xử lý lượt vào tăng hai biến total_in và current_people. Hệ thống phát tiếng bíp ngắn, cập nhật màn hình và publish sự kiện. Nếu B không xuất hiện, firmware đóng servo, hủy chuỗi và giữ nguyên toàn bộ số liệu.

Việc chỉ tăng bộ đếm sau khi hoàn thành chuỗi là điểm quan trọng. PIR A đơn lẻ mới thể hiện ý định hoặc chuyển động gần cửa, chưa đủ bằng chứng rằng người đó đã đi vào bên trong.

## Slide 10 – Use Case khách ra

Use case khách ra sử dụng thứ tự ngược lại. Người đang ở bên trong sẽ đi qua PIR B trước, sau đó đi qua PIR A ở phía ngoài. Khi B kích hoạt, FSM chuyển sang B_FIRST và bắt đầu chờ A.

Nếu A xuất hiện trong 8 giây, hệ thống xác nhận sự kiện OUT. `total_out` tăng một. `current_people` giảm một nếu giá trị hiện tại lớn hơn 0. ESP32 gửi event OUT và telemetry mới lên broker.

Việc ra khỏi cửa không bị giới hạn bởi MAX. Ngay cả khi cửa hàng đầy hoặc đang ở trạng thái quá tải, sự kiện OUT vẫn cần được chấp nhận vì nó làm giảm mật độ. Sau khi current giảm xuống dưới MAX, hệ thống chuyển từ đầy hoặc quá tải về trạng thái an toàn.

Nếu current đang bằng 0 nhưng người dùng vẫn mô phỏng B rồi A, firmware không cho phép current giảm tiếp. Điều kiện này bảo vệ dữ liệu trước thao tác mô phỏng sai hoặc tín hiệu bất thường.

## Slide 11 – Thuật toán ra và chống số âm

Khi PIR B chuyển HIGH ổn định, firmware lưu thời điểm bắt đầu và chuyển sang B_FIRST. Trong trạng thái này, PIR A phải kích hoạt trong khoảng sequence timeout. Nếu timeout xảy ra trước, chuỗi bị hủy và hệ thống quay về IDLE.

Khi chuỗi B rồi A hợp lệ, firmware kiểm tra current trước khi giảm. Nếu current bằng 0, sự kiện không làm thay đổi số liệu vì không thể có số người âm. Nếu current lớn hơn 0, total_out tăng và current giảm.

Sau khi dữ liệu thay đổi, LCD hiển thị lại tổng vào, tổng ra và số người hiện tại. LED xanh hoặc đỏ được cập nhật theo quan hệ giữa current và MAX. Servo trở về góc 0 độ sau khi sự kiện kết thúc.

Event OUT mô tả loại sự kiện, current, MAX và các số liệu liên quan. Telemetry sau đó giúp Node-RED cùng Dashboard có cùng trạng thái với ESP32. Điều này cho thấy việc bảo vệ số âm được thực hiện tại tầng thiết bị, không phụ thuộc vào giao diện.

## Slide 12 – Đạt giới hạn và từ chối lượt vào

Điều kiện đầy xảy ra khi `current_people == MAX_PEOPLE`. Lúc này LED đỏ sáng, LED xanh tắt, LCD báo đầy và servo giữ ở góc đóng. Khi PIR A tiếp tục phát hiện một người muốn vào, firmware không mở barie.

Nếu chuỗi vào được tạo, hệ thống xử lý thành sự kiện DENIED. `denied_entries` tăng một, nhưng `total_in` và `current_people` không tăng vì người đó chưa được chấp nhận vào. Buzzer phát âm cảnh báo thay cho tiếng bíp xác nhận.

ESP32 publish alert ENTRY_DENIED và event DENIED. Node-RED nhận dữ liệu để tạo notification, còn Dashboard hiển thị số lượt bị từ chối và trạng thái đầy. Cách xử lý này đáp ứng yêu cầu “giới hạn số người” thay vì chỉ cảnh báo sau khi đã vượt mức.

Trạng thái quá tải được phân biệt với trạng thái đầy. Firmware không tự cho current vượt MAX qua một lượt vào. Quá tải chỉ có thể xuất hiện khi MAX bị hạ xuống thấp hơn current đang có, ví dụ current bằng 5 nhưng MAX được đổi thành 3.

## Slide 13 – Node-RED, quy tắc tự động và downlink

Node-RED subscribe ba nhóm topic. Topic data chứa telemetry đầy đủ. Topic event chứa các sự kiện IN, OUT hoặc DENIED. Topic alert chứa cảnh báo như ENTRY_DENIED hoặc thông báo quá tải.

Flow parse JSON và lưu các trường current, total_in, total_out, denied, max, status, gate_open cùng thời gian cập nhật. Dữ liệu đã chuẩn hóa được dùng cho logging và các quy tắc tự động.

Năm quy tắc gồm: cảnh báo khi current đạt từ 80 phần trăm sức chứa nhưng chưa đầy; thông báo khi trạng thái chuyển sang đầy; thông báo khi denied tăng; cảnh báo khẩn cấp khi current lớn hơn MAX; và thông báo khi trạng thái trở lại an toàn. Flow theo dõi trạng thái trước đó để tránh phát lặp cùng một notification liên tục.

Ở chiều downlink, Node-RED publish command tới topic điều khiển. Command được đóng gói dưới dạng JSON và có token `nhom25-demo-52`. ESP32 parse JSON, kiểm tra token rồi mới thực hiện get_status, reset, set_max, buzzer hoặc mô phỏng vào/ra. Lệnh sai định dạng hoặc sai token bị từ chối.

Ảnh minh chứng chụp toàn bộ flow Node-RED ngày 28/11/2026, các MQTT node báo connected tới HiveMQ. Flow gồm các nhánh data, alert, event, device/status và command/response. Nhánh điều khiển gắn token trước khi publish command. Ảnh này minh chứng cấu trúc flow và kết nối broker, không thay thế kiểm thử E2E với Wokwi. Nguồn ảnh: MinhChung/node-red-flow-toan-canh.png.

## Slide 14 – Dashboard 3D và điều khiển từ xa

Slide trình bày giao diện giám sát 3D sau khi hoàn thiện. Dashboard không chỉ là hình minh họa độc lập mà là một MQTT client: nó nhận bản tin telemetry từ ESP32, hiển thị số khách hiện tại, tổng lượt vào, tổng lượt ra, trạng thái hai PIR, trạng thái máy trạng thái FSM và tình trạng rào chắn.

Cụm nút mô phỏng A sang B và B sang A đã được chuyển vào ngay vùng animation. Cách bố trí này giúp người trình bày vừa quan sát người di chuyển, PIR đổi trạng thái và rào chắn mở/đóng, vừa thao tác mà không phải cuộn lên xuống.

Các lệnh điều khiển gồm get_status, reset, set_max, bật/tắt còi và benchmark_power_save. Rào chắn trên dashboard chỉ thay đổi khi nhận gate_open hoặc gate_angle từ telemetry của ESP32. Nhờ đó hình ảnh 3D phản ánh trạng thái thật của firmware thay vì chạy độc lập. Nhật ký bên dưới lưu các lệnh và phản hồi để truy vết khi demo.

Ảnh toàn cảnh chụp giao diện hiện tại ngày 28/11/2026. Dashboard nhận telemetry và hiển thị MQTT + ESP32 ONLINE. Bộ đếm trong ảnh là trạng thái tại lúc chụp, không phải kết quả đo độ chính xác hay benchmark điện năng. Minh chứng kiểm thử E2E trước đó nằm trong MinhChung/dashboard-e2e-da-kiem-thu.png và log regression. Nguồn ảnh mới: MinhChung/dashboard-3d-toan-canh.png.

## Slide 15 – BOM phần cứng mô phỏng

BOM là viết tắt của Bill of Materials, nghĩa là bảng kê các thành phần cần dùng để xây dựng hệ thống. Bảng này cho biết mỗi linh kiện có bao nhiêu cái, nối vào đâu và đảm nhiệm chức năng gì. Trong đồ án của nhóm, đây là danh sách phần cứng được mô phỏng trên Wokwi. Các cột lần lượt là số thứ tự, tên thành phần, tầng IoT mà thành phần tham gia, số lượng hoặc cấu hình và vai trò trong hệ thống.

ESP32 DevKit C V4 là bo mạch điều khiển trung tâm. Nhóm dùng một bo để đọc tín hiệu cảm biến, chạy thuật toán nhận biết hướng đi, lưu bộ đếm và kiểm tra giới hạn MAX. Sau khi xử lý, ESP32 điều khiển màn hình, đèn, còi và rào chắn. Bo mạch còn có Wi-Fi để gửi dữ liệu MQTT và nhận lệnh từ xa. Vì vậy ESP32 tham gia cả phần xử lý tại thiết bị và phần kết nối mạng.

Hai PIR Motion Sensor là đầu vào của thuật toán. PIR A đại diện vị trí ngoài cửa, nối GPIO18. PIR B đại diện vị trí trong cửa, nối GPIO19. PIR phát hiện chuyển động và đưa chân OUT lên HIGH khi được kích hoạt. Mỗi PIR riêng lẻ chỉ báo có chuyển động, không tự cho biết người đi vào hay đi ra. ESP32 suy ra hướng bằng thứ tự kích hoạt: A trước rồi B là đi vào, B trước rồi A là đi ra. Hai vùng phát hiện cần đủ tách biệt để tạo được thứ tự rõ ràng. Trên Wokwi, nhóm kích hoạt các cảm biến theo chuỗi để kiểm tra thuật toán.

LCD2004 I²C là màn hình có 20 ký tự trên mỗi dòng và tổng cộng 4 dòng. Màn hình trình bày tổng lượt vào, tổng lượt ra, số người hiện tại so với MAX và trạng thái an toàn, đầy hoặc quá tải. I²C là cách truyền dữ liệu bằng hai đường tín hiệu: SDA ở GPIO21 mang dữ liệu và SCL ở GPIO22 tạo nhịp truyền. Nhờ có màn hình tại cửa, người đứng gần mô hình vẫn xem được kết quả mà không cần mở dashboard.

Hai LED cung cấp tín hiệu nhìn nhanh. LED xanh nối GPIO4 cho biết số người đang dưới giới hạn. LED đỏ nối GPIO5 báo trạng thái đầy, quá tải hoặc cảnh báo từ chối lượt vào. Mỗi LED có một điện trở 220 Ω mắc nối tiếp để giới hạn dòng chạy qua LED. Buzzer nối GPIO15 tạo âm báo khi có tình huống cần chú ý. Buzzer bổ sung cảnh báo bằng âm thanh cho thông tin trên đèn và LCD.

Servo nối chân điều khiển GPIO13 và đóng vai trò rào chắn. Firmware quy ước 0° là đóng, 90° là mở. Khi có người muốn vào và còn chỗ, ESP32 mở rào để thực hiện chuỗi vào. Khi đã đầy, rào giữ đóng và hệ thống ghi nhận lượt bị từ chối. Lượt đi ra vẫn được cho phép. Các góc này là quy ước điều khiển của mô hình, không phải kết luận về cơ cấu cửa vật lý ngoài thực tế.

Nhìn theo luồng xử lý, hai PIR cung cấp tín hiệu, ESP32 quyết định, còn LCD, LED, buzzer và servo thể hiện kết quả. Bảng BOM giúp kiểm tra mô hình đã có đủ thành phần cho cả việc đếm người lẫn kiểm soát sức chứa. Nguồn đối chiếu: diagram.json, sketch.ino và BOM.html. Tài liệu PIR mô phỏng: https://docs.wokwi.com/parts/wokwi-pir-motion-sensor.

## Slide 16 – BOM phần mềm và dịch vụ

BOM phần mềm và dịch vụ liệt kê các công cụ cần thiết để chương trình thiết bị, kết nối mạng, xử lý trung gian và giao diện có thể hoạt động cùng nhau. Khác với bảng linh kiện, số lượng ở đây không phải số module cần mua. Điều cần xác định là từng phần mềm dùng làm gì, kết nối với phần nào và thuộc tầng nào của hệ thống IoT.

VS Code là môi trường viết và chỉnh sửa mã nguồn. PlatformIO quản lý cấu hình bo mạch, các thư viện và quá trình biên dịch chương trình C++ thành firmware. Wokwi Simulator chạy firmware đó trên ESP32 cùng các linh kiện mô phỏng. Ba công cụ này phối hợp theo thứ tự: chỉnh sửa mã nguồn, build firmware rồi chạy mô phỏng. Sau khi đổi chương trình, cần build lại để Wokwi chạy đúng bản firmware mới.

HiveMQ Public Broker là nơi trung chuyển bản tin MQTT. ESP32, Node-RED và dashboard đều là các MQTT client kết nối tới broker. Bên gửi publish bản tin vào một topic, bên nhận subscribe topic đó để nhận dữ liệu. Ví dụ, ESP32 gửi số người hiện tại lên topic data. Node-RED và dashboard cùng đăng ký topic này nên đều nhận được dữ liệu. Broker chuyển bản tin theo topic, còn thuật toán đếm người và điều kiện mở rào nằm trong firmware. ESP32 và Node-RED dùng kết nối TCP cổng 1883. Dashboard chạy trong trình duyệt nên dùng MQTT qua WebSocket bảo mật, cổng 8884 với đường dẫn /mqtt.

Node-RED 5.0.9 là tầng xử lý trung gian. Flow đọc dữ liệu JSON từ MQTT, chuyển thành các trường dễ xử lý, ghi nhật ký và kiểm tra năm tình huống: sắp đầy ở ngưỡng 80%, đầy, tăng lượt bị từ chối, quá tải và trở lại an toàn. Node-RED phát notification để ứng dụng nhận cảnh báo. Ở chiều điều khiển, flow gắn token demo vào command trước khi gửi tới ESP32. Token giúp firmware kiểm tra lệnh theo cơ chế của đồ án. Đây là cơ chế xác thực minh họa, chưa tương đương bảo mật triển khai thực tế trên broker riêng có phân quyền.

Dashboard 3D là tầng ứng dụng cho người sử dụng. HTML tạo cấu trúc trang, CSS định dạng giao diện và JavaScript xử lý thao tác cùng dữ liệu nhận được. Three.js dựng mô hình cửa hàng, người và rào chắn. MQTT.js kết nối trình duyệt với broker để nhận telemetry và gửi command. Dashboard thể hiện số khách, trạng thái PIR, FSM và góc rào do ESP32 công bố. Người dùng có thể đặt MAX, reset, thử còi hoặc yêu cầu mô phỏng vào/ra.

Các thư viện giúp firmware làm việc với thiết bị và dữ liệu: LiquidCrystal_I2C điều khiển LCD, PubSubClient thực hiện MQTT, ArduinoJson tạo hoặc đọc payload JSON và ESP32Servo phát tín hiệu điều khiển servo. Node.js chạy các script kiểm thử tự động. Minh chứng regression đã lưu gồm 14 ca kiểm thử đạt. Con số này mô tả kết quả của lần chạy đã ghi log, không có nghĩa mọi lần sửa mã nguồn sau đó đều tự động được xác nhận đạt.

Bảng cho thấy hệ thống cần đủ chương trình thiết bị, broker, middleware và ứng dụng. Khi demo, phải chạy các thành phần liên quan để thấy luồng dữ liệu và điều khiển hoàn chỉnh. Nguồn đối chiếu: platformio.ini, nodered_flow.json, dashboard_3d.html, MQTT_TOPICS_VA_PAYLOAD.md và MinhChung/minh_chung_tuan_9_regression.log.

## Slide 17 – Kiến trúc IoT bốn tầng

Tầng 1 là Sensing và Physical Edge. Hai PIR cung cấp dữ liệu chuyển động. ESP32 xử lý thứ tự cảm biến bằng FSM, quản lý bộ đếm và điều khiển LCD, LED, buzzer cùng servo. Logic giới hạn được đặt tại tầng này để hệ thống tại cửa vẫn hoạt động khi mất mạng.

Tầng 2 là Network và Connectivity. ESP32 kết nối Wi-Fi Wokwi-GUEST và truyền MQTT qua HiveMQ Public Broker. Uplink gồm data, event và alert. Downlink gồm command có token.

Tầng 3 là Middleware và Automation. Node-RED nhận message, parse payload, chuẩn hóa trạng thái, ghi log, chạy năm quy tắc và publish notification. Node-RED cũng gửi lệnh xuống ESP32.

Tầng 4 là Application và User Interface. Dashboard 3D hiển thị current, tổng vào/ra, denied, MAX, cảm biến, FSM, barie và cảnh báo. Người quản lý có thể gửi lệnh từ xa.

Luồng uplink đi từ ESP32 qua HiveMQ tới Node-RED và Dashboard. Luồng downlink đi từ Dashboard hoặc Node-RED qua HiveMQ về ESP32. Phản hồi tại cửa được ESP32 thể hiện trên các thiết bị chấp hành.

## Slide 18 – Sơ đồ nguyên lý và cấu hình chân

Slide tổng hợp cách ghép các khối của hệ thống và các chân phải thống nhất giữa sơ đồ với chương trình. Có thể chia các kết nối thành ba nhóm: đầu vào cảm biến, đầu ra hiển thị hoặc chấp hành và đường cấp nguồn. GPIO là chân vào/ra có thể lập trình của ESP32. Số GPIO trong code phải đúng với số chân nối trong diagram.json, nếu không chương trình sẽ đọc hoặc điều khiển sai vị trí.

Ở nhóm đầu vào, chân OUT của PIR A nối GPIO18 và OUT của PIR B nối GPIO19. OUT là chân tín hiệu, cho biết cảm biến có đang phát hiện chuyển động hay không. Hai cảm biến active HIGH nên chương trình hiểu HIGH là đang kích hoạt và LOW là nghỉ. PIR A đặt phía ngoài, PIR B phía trong để thứ tự A rồi B thể hiện chiều vào, thứ tự B rồi A thể hiện chiều ra.

Ở nhóm hiển thị, LCD2004 dùng giao tiếp I²C. SDA nối GPIO21 là đường dữ liệu, SCL nối GPIO22 là đường nhịp. Địa chỉ 0x27 giúp thư viện xác định thiết bị LCD trên bus. Địa chỉ I²C không phải số chân GPIO. LED xanh nối GPIO4 và LED đỏ nối GPIO5, mỗi LED qua điện trở 220 Ω. Buzzer nhận tín hiệu ở GPIO15, còn servo nhận xung điều khiển ở GPIO13.

Cần phân biệt điện áp cấp nguồn và điện áp tín hiệu. Trong diagram.json hiện tại, PIR và LCD lấy nguồn 3,3 V, servo lấy đường 5 V của mô phỏng. Khi chuyển sang lắp lab, phải kiểm tra đúng module đang dùng. Với module PIR kiểu HC-SR501, bảng đề xuất nguồn 5 V, nhưng chân OUT phải phù hợp mức logic 3,3 V của ESP32. LCD có backpack I²C cấp 5 V có thể kéo SDA và SCL lên 5 V, nên cần kiểm tra hoặc dùng bộ chuyển mức phù hợp.

Servo lấy nguồn 5 V có dự phòng dòng và nối GND chung với ESP32. GND chung tạo cùng mốc điện áp để servo hiểu đúng tín hiệu điều khiển từ GPIO13. GPIO chỉ phát tín hiệu điều khiển, không dùng làm nguồn nuôi động cơ servo. Sơ đồ này không sử dụng 74HC595. Tài liệu esp32-74hc595-mqtt chỉ là mẫu tham khảo cách trình bày. Các slide tiếp theo tách rõ từng chân, từng khối và đặc tính điện. Nguồn: diagram.json và sketch.ino.

## Slide 19 – Bảng nối chân lab chi tiết

Bảng nối chân lab dùng để xác định chính xác một dây phải nối từ chân nào của ESP32 đến chân nào của module. Cột Khối cho biết thiết bị, cột ESP32 ghi GPIO tương ứng, cột Chân module ghi tên chân ở đầu còn lại, cột Tín hiệu mô tả loại kết nối và cột Ghi chú đấu lab nêu điều kiện nguồn hoặc lưu ý khi lắp thật. GPIO18 là tên chân lập trình, không có nghĩa là chân thứ 18 khi đếm từ mép bo mạch. Cần nhìn đúng nhãn in trên bo.

PIR A đặt ngoài cửa, chân OUT nối GPIO18. PIR B đặt trong cửa, chân OUT nối GPIO19. Hai chân này là digital input, nghĩa là ESP32 đọc một trong hai mức LOW hoặc HIGH. VCC và GND của cảm biến là hai chân cấp nguồn, khác với chân OUT truyền trạng thái. Trong mô phỏng hiện tại hai PIR được cấp 3,3 V. Phần lab tham khảo module HC-SR501 thường cấp VCC 5 V, nhưng phải kiểm tra đúng module và mức OUT trước khi nối vào ESP32. Không suy ra rằng VCC 5 V thì OUT cũng được phép đưa 5 V vào GPIO.

LCD2004 xuất hiện ở hai dòng vì có hai đường tín hiệu riêng. SDA nối GPIO21 để truyền dữ liệu, SCL nối GPIO22 để đồng bộ nhịp truyền. LCD còn cần VCC và GND. Địa chỉ 0x27 là địa chỉ của module trên bus I²C, dùng trong chương trình để giao tiếp với đúng LCD. Nếu backpack LCD dùng điện trở kéo hai đường tín hiệu lên 5 V, cần bộ chuyển mức I²C hai chiều hoặc module phù hợp logic 3,3 V. Bộ chuyển mức cho phép hai phía dùng mức điện áp khác nhau mà vẫn truyền dữ liệu.

Servo rào chắn có dây PWM nối GPIO13, dây nguồn V+ nối nguồn 5 V phù hợp và dây GND nối mass chung. PWM trong bảng là tín hiệu xung điều khiển góc. Nó mang yêu cầu vị trí, còn năng lượng để động cơ quay đến vị trí đó lấy từ nguồn 5 V. Nguồn ngoài có khả năng cấp ít nhất khoảng 1 A là đề xuất cho bài lab này, không phải dòng servo luôn tiêu thụ. Cần xem thông số thực của servo và tải cơ khí.

Buzzer nối chân tín hiệu hoặc chân dương với GPIO15 theo loại linh kiện đang dùng. Firmware dùng tone để tạo âm, phù hợp với còi piezo mô phỏng. Nếu dùng module thật có dòng lớn hoặc tải cảm, GPIO điều khiển qua transistor hay MOSFET. Phần tử này đóng cắt dòng cho tải, giúp GPIO không phải cấp trực tiếp dòng lớn.

LED xanh nối GPIO4 qua điện trở 220 Ω đến anode, ký hiệu A, của LED. Cathode là đầu còn lại, nối GND. LED đỏ làm tương tự với GPIO5. Điện trở nối tiếp có nhiệm vụ hạn dòng. Với các điện áp thuận giả định trong bảng đặc tính điện, LED xanh có dòng ước tính 5,0 mA, LED đỏ khoảng 5,9 mA. Đây là kết quả tính tham khảo, chưa phải số đo trên linh kiện thật.

Tất cả các khối phải có GND chung, kể cả khi servo dùng một nguồn riêng. Khi đối chiếu bảng với mô hình cần kiểm tra đủ đường tín hiệu, đường nguồn và đường GND. Nhóm chỉ yêu cầu mô phỏng, còn các lưu ý lab giúp giải thích cách hệ thống có thể được lắp đúng nếu triển khai phần cứng. Nguồn: diagram.json, sketch.ino và phần đặc tính điện của đồ án. Tham khảo mức nguồn ESP32: https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32/schematic-checklist.html.

## Slide 20 – Sơ đồ ghép chân hệ thống

Sơ đồ ghép chân cho thấy ESP32 nằm ở trung tâm và liên hệ với từng khối ngoại vi. Các mũi tên thể hiện mối liên hệ giữa các khối ở mức tổng quan. Muốn nối dây cụ thể phải đọc tên GPIO và chân module ghi trong từng khối hoặc đối chiếu bảng nối chân. Cần phân biệt đường tín hiệu mang thông tin với đường nguồn cung cấp điện cho linh kiện hoạt động.

Hai khối PIR A và PIR B bên trái là đầu vào cảm biến. OUT của A đi tới GPIO18, OUT của B đi tới GPIO19. Khi một cảm biến kích hoạt, ESP32 ghi nhận cảm biến nào xuất hiện trước và chờ cảm biến còn lại. Chuỗi hợp lệ quyết định cập nhật bộ đếm vào hay ra. Thông tin từ một PIR đơn lẻ chưa đủ để kết luận chiều đi.

LCD nằm bên trái để bố trí sơ đồ cho gọn, nhưng chức năng của LCD là hiển thị đầu ra, không phải cảm biến đầu vào. ESP32 gửi nội dung lên LCD qua SDA GPIO21 và SCL GPIO22, địa chỉ 0x27. Vị trí một khối ở bên trái hay bên phải hình không quyết định đó là đầu vào hay đầu ra. Cần dựa vào chức năng và chiều dữ liệu thực tế.

Khối ESP32 thực hiện toàn bộ quyết định tại cửa: đọc hai PIR, chạy máy trạng thái FSM, tính số người, so sánh MAX và điều khiển thiết bị. FSM có thể hiểu là chương trình ghi nhớ đang chờ, đã thấy A trước hay đã thấy B trước để xử lý tín hiệu tiếp theo đúng ngữ cảnh. ESP32 đồng thời publish trạng thái và subscribe lệnh MQTT qua Wi-Fi. Logic đếm tại cửa nằm trong firmware nên việc mở trang dashboard không phải điều kiện để thuật toán đếm có thể chạy.

Ba khối bên phải là các ngõ ra. GPIO4 và GPIO5 điều khiển LED xanh, đỏ qua điện trở 220 Ω để báo trạng thái. GPIO15 điều khiển buzzer để phát âm cảnh báo. GPIO13 phát tín hiệu điều khiển servo để mở hoặc đóng rào. Khi còn chỗ và có chuỗi vào, hệ thống cho phép mở rào. Khi đầy, lượt vào mới bị từ chối. Người đang ở trong vẫn được đi ra để số người có thể giảm.

Khối 5 V ngoài nhắc rằng servo cần một đường nguồn đủ dòng. Dòng nuôi động cơ không chạy từ GPIO13. Dây GPIO13 chỉ mang xung điều khiển, còn dây V+ mang nguồn cấp cho động cơ. Thanh GND chung có nghĩa mass của ESP32, PIR, LCD, LED, buzzer và nguồn servo phải liên thông để các mức tín hiệu có cùng mốc tham chiếu. Với LCD cấp 5 V cần kiểm tra thêm mức kéo lên I²C trước khi nối vào ESP32.

Dòng Wi-Fi power save MIN_MODEM trong khối ESP32 cho biết chương trình đã bật chế độ tiết kiệm điện của phần Wi-Fi. Chế độ này được giải thích kỹ ở slide đặc tính điện và firmware. Nó không thay đổi cách nối các chân PIR hoặc servo. Sơ đồ xác định quan hệ khối và kết nối, còn Wokwi xác minh hoạt động logic. Muốn xác nhận nguồn, dòng đỉnh hay độ ổn định cơ khí phải kiểm tra thêm khi có phần cứng thật. Nguồn: diagram.json, sketch.ino và PhanCung_Lab_DacTinhDien.html.

## Slide 21 – Đặc tính điện và ngân sách nguồn

Đặc tính điện cho biết điện áp cần cấp, mức tín hiệu được phép dùng và khả năng dòng của nguồn. Ngân sách nguồn là việc ước lượng nguồn có đủ khả năng phục vụ các khối, kể cả lúc tải tăng đột ngột hay không. Các đơn vị cần phân biệt là V đo điện áp, mA hoặc A đo dòng điện, Ω đo điện trở và µF hoặc nF đo điện dung. 1 A bằng 1000 mA.

ESP32 hoạt động với logic 3,3 V. Điện áp nguồn 5 V có thể được dùng ở đầu cấp nguồn phù hợp trên bo phát triển, nơi có mạch ổn áp, nhưng không được đưa trực tiếp vào GPIO. GPIO là chân tín hiệu, không phải đầu vào nguồn 5 V. Mức nguồn có khả năng cấp từ 500 mA trở lên là khuyến nghị để dự phòng hoạt động của ESP32, đặc biệt các đợt phát Wi-Fi. Điều đó không có nghĩa ESP32 luôn dùng 500 mA. Nguồn 5 V/2 A cũng có nghĩa nguồn có khả năng cấp đến dòng định mức đó, không ép mọi tải phải tiêu thụ 2 A.

Với hai PIR, cần phân biệt VCC và OUT. VCC nuôi mạch cảm biến, OUT báo trạng thái chuyển động. Bảng lab tham khảo HC-SR501 thường cấp VCC 5 V và OUT khoảng 3,3 V. Giá trị thực phụ thuộc module, vì vậy phải kiểm tra trước khi lắp. Với LCD2004 I²C, điện áp VCC và điện áp trên SDA/SCL cũng cần được kiểm tra riêng. Backpack cấp 5 V có thể kéo hai đường I²C lên 5 V qua điện trở pull-up. Khi đó cần chuyển mức để phía ESP32 vẫn nhận mức phù hợp 3,3 V. Trong Wokwi hiện tại, nhóm cấp PIR và LCD từ 3,3 V theo diagram.json.

Hai dòng LED sử dụng định luật Ohm với công thức I = (V_GPIO − V_LED)/R. V_GPIO là điện áp đầu ra giả định 3,3 V, V_LED là điện áp rơi trên LED và R bằng 220 Ω. Với LED đỏ giả định V_LED = 2,0 V, dòng tính được là (3,3 − 2,0)/220 = 0,0059 A, tương đương khoảng 5,9 mA. Với LED xanh giả định 2,2 V, kết quả là khoảng 5,0 mA. Phép tính giải thích vì sao cần điện trở hạn dòng. Điện áp thuận thực phụ thuộc loại LED và điều kiện hoạt động, nên hai kết quả này là ước tính thiết kế.

Servo cần chú ý vì dòng có thể tăng cao khi khởi động, mang tải hoặc bị giữ không quay được. Stall là tình trạng động cơ được cấp lực nhưng trục không thể chuyển động. Vì vậy bảng đề xuất servo có nhánh 5 V đủ dòng, nối chung GND và thêm tụ 470 µF gần servo để hỗ trợ các biến động nguồn ngắn. Tụ không thay thế được một nguồn quá yếu. Tụ 100 nF gần mạch logic giúp giảm nhiễu cao tần trên đường nguồn. Các giá trị này là đề xuất cho lab, cần kiểm tra lại theo servo và bố trí mạch thực tế.

Nguồn 5 V/2 A cho toàn mô hình là mức dự phòng được đề xuất, chưa phải tổng dòng đã đo. Khi thiết kế thật phải cộng nhu cầu của ESP32, LCD có đèn nền, hai PIR, LED, buzzer và đặc biệt dòng đỉnh của servo. Nguồn và dây dẫn cần đủ khả năng cấp tải. Servo dùng nhánh 5 V riêng phù hợp, còn các đường tín hiệu ESP32 vẫn ở mức 3,3 V. Buzzer thực tế cần chọn driver nếu dòng tải vượt khả năng điều khiển trực tiếp của GPIO.

Wi-Fi power save trong chương trình là WIFI_PS_MIN_MODEM, thuộc modem-sleep. Phần vô tuyến Wi-Fi có thể nghỉ giữa các kỳ DTIM của điểm truy cập rồi thức để duy trì kết nối. DTIM có thể hiểu là nhịp thông báo định kỳ liên quan đến việc thiết bị đang tiết kiệm điện nhận dữ liệu từ mạng. CPU không vì cấu hình này mà tự động chuyển sang light-sleep. Firmware vẫn xử lý PIR, FSM và MQTT. Việc nhận dữ liệu qua Wi-Fi có thể có thêm độ trễ phụ thuộc DTIM, nên không kết luận rằng mọi thời gian phản hồi đều giữ nguyên tuyệt đối.

Benchmark của đồ án chạy hai pha, mỗi pha 8 giây: WIFI_PS_NONE rồi WIFI_PS_MIN_MODEM. Kết quả giúp so sánh các chỉ số phần mềm được ghi nhận và kiểm tra hệ thống tiếp tục làm việc trong hai chế độ. Wokwi không cung cấp phép đo dòng điện thực của toàn mạch. Vì vậy không suy ra phần trăm tiết kiệm pin hay số mA giảm từ benchmark mô phỏng. Muốn kết luận mức tiết kiệm điện thật phải đo trên phần cứng với cùng tải và điều kiện mạng.

Nguồn đối chiếu: sketch.ino, diagram.json và bảng tính giả định trên slide. Tài liệu nguồn ESP32: https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32/schematic-checklist.html. Tài liệu modem-sleep và độ trễ DTIM: https://docs.espressif.com/projects/esp-idf/en/release-v5.5/esp32/api-guides/wifi.html.

## Slide 22 – Tham số firmware và Wi-Fi power save

Slide cập nhật cấu hình firmware sau khi bổ sung điều khiển rào chắn và tối ưu nguồn. Các chân GPIO giữ nguyên theo diagram.json. Hai PIR active HIGH, debounce 40 ms; sequence timeout 8 giây và clear timeout 6 giây. Servo đóng ở 0 độ, mở ở 90 độ. Khi số người đã đạt MAX, hệ thống không nhận thêm lượt vào và giữ rào đóng; lượt ra vẫn được cho phép.

Telemetry được publish mỗi 2 giây, MQTT thử kết nối lại sau 5 giây và buffer tăng lên 768 byte để chứa payload trạng thái, rào chắn và thông tin nguồn.

Firmware cấu hình WIFI_PS_MIN_MODEM. Lệnh benchmark_power_save tạo hai pha, mỗi pha 8 giây: tắt power save bằng WIFI_PS_NONE rồi bật WIFI_PS_MIN_MODEM. Benchmark được viết không chặn nên FSM, PIR và MQTT vẫn chạy. Kết quả được in ở Wokwi Terminal và publish lên topic benchmark. Wokwi không đo được dòng điện thật; benchmark trong mô phỏng chủ yếu xác minh chế độ, độ trễ vòng lặp và tính liên tục của hệ thống.

## Slide 23 – Mạch mô phỏng hoàn chỉnh

toàn bộ mạch đang chạy trong Wokwi Simulator tích hợp với VS Code. Hai PIR nằm phía trên. ESP32, hai LED và buzzer nằm bên trái. Servo barie nằm bên phải. LCD2004 nằm phía dưới.

LCD hiển thị trạng thái ban đầu: tổng vào bằng 0, tổng ra bằng 0, current bằng 0 trên MAX 5 và trạng thái an toàn. LED xanh đang sáng, tương ứng current nhỏ hơn MAX. Servo đang ở vị trí đóng để chờ một chuỗi hợp lệ.

Ảnh xác nhận phiên bản hiện tại đã thay nút bấm bằng hai PIR. Người dùng tương tác bằng chức năng “Simulate motion” của từng cảm biến. Đồng hồ mô phỏng trên giao diện cho thấy simulation đang hoạt động, không phải một sơ đồ tĩnh.

Trong lúc mạch chạy, terminal Wokwi hiển thị quá trình kết nối Wi-Fi, kết nối MQTT và các chuyển trạng thái FSM. Dữ liệu mạch cũng được gửi ra Node-RED và Dashboard nếu hai thành phần đó đang kết nối broker.

## Slide 24 – Minh chứng khách vào

Ảnh thể hiện kết quả sau một chuỗi vào hợp lệ. PIR A được kích hoạt trước, PIR B được kích hoạt sau. FSM nhận thứ tự A rồi B và tạo sự kiện IN.

LCD cho thấy tổng khách vào bằng 1, tổng khách ra bằng 0 và số người hiện tại bằng 1 trên MAX 5. Ba giá trị này nhất quán vì current bằng 1 trừ 0. Trạng thái vẫn là an toàn do current còn nhỏ hơn MAX.

Khi A kích hoạt, servo mở để cho phép người đi qua. Sau khi B xác nhận lượt vào và hai PIR được nhả, servo đóng lại. LED xanh duy trì trạng thái an toàn.

Ở tầng mạng, ESP32 publish event IN và telemetry chứa số liệu mới. Node-RED ghi lại sự kiện, còn Dashboard tăng current và có thể hiển thị hoạt ảnh người đi từ ngoài vào trong.

## Slide 25 – Minh chứng khách ra

Ảnh thể hiện kết quả sau một chuỗi ra hợp lệ. Trước đó hệ thống đã có một lượt vào nên current bằng 1. PIR B được kích hoạt trước, sau đó PIR A kích hoạt trong thời gian cho phép. FSM xác nhận sự kiện OUT.

LCD hiển thị tổng khách vào vẫn bằng 1, tổng khách ra tăng lên 1 và current giảm về 0 trên MAX 5. Công thức 1 trừ 1 bằng 0 cho thấy bộ đếm hai chiều hoạt động đúng.

Trạng thái vẫn báo an toàn và LED xanh sáng. Servo trở lại vị trí đóng sau khi chuỗi kết thúc. Nếu tiếp tục mô phỏng một lượt ra khi current đã bằng 0, firmware không giảm thêm, nhờ điều kiện bảo vệ số âm.

ESP32 publish event OUT và telemetry mới. Dashboard cập nhật current về 0, còn Node-RED thêm một mục tương ứng vào nhật ký sự kiện.

## Slide 26 – Minh chứng từ chối khi đầy

LCD trong ảnh hiển thị tổng khách vào bằng 6, tổng khách ra bằng 1 và current bằng 5 trên MAX 5. Các số liệu không mâu thuẫn vì 6 lượt vào trừ 1 lượt ra còn 5 người đang có mặt.

Do current bằng MAX, trạng thái là đầy. LED đỏ sáng, LED xanh tắt và servo giữ đóng. Khi xuất hiện thêm một yêu cầu vào, firmware không tăng total_in hoặc current mà tăng biến denied.

Dòng cuối LCD hiển thị “ĐẦY – TỪ CHỐI: 1”, cho biết đã có một lượt vào bị từ chối. Buzzer phát cảnh báo. ESP32 publish event DENIED cùng alert ENTRY_DENIED.

Node-RED nhận sự kiện để phát notification và ghi log. Dashboard hiển thị current 5 trên 5, số lượt từ chối và trạng thái đầy. Khi có một lượt ra hợp lệ, current giảm còn 4 và hệ thống chuyển trở lại trạng thái an toàn.

## Slide 27 – Phân công lập trình thiết bị

Nguyễn Bảo Hân phụ trách tầng thiết bị nhúng và kết nối từ ESP32. Phần mô phỏng phần cứng gồm dựng mạch Wokwi với hai PIR, LCD2004, LED xanh, LED đỏ, buzzer và servo barie.

Phần firmware gồm khai báo GPIO, đọc tín hiệu PIR, xây dựng FSM, debounce, timeout, bảo vệ số âm, kiểm tra MAX và từ chối lượt vào. Thành viên này cũng triển khai phản hồi trên LCD, LED, buzzer và servo.

Phần kết nối gồm Wi-Fi Wokwi-GUEST, HiveMQ Public Broker, topic MQTT, payload JSON, publish telemetry, event, alert, subscribe command và reconnect. Command được kiểm tra token trước khi thực hiện.

Phần kiểm thử gồm build firmware, chạy Wokwi, quan sát terminal và kiểm tra các kịch bản vào, ra, timeout, rỗng, đầy, denied, đổi MAX và reconnect. Các file chính liên quan là `sketch.ino`, `diagram.json`, `platformio.ini`, `wokwi.toml` và thư mục `src`.

## Slide 28 – Phân công middleware và ứng dụng

Tô Khiết Lâm phụ trách MQTT ở phía ứng dụng, Node-RED và Dashboard 3D. Phần MQTT bao gồm kiểm tra topic, cấu trúc payload và dòng dữ liệu hai chiều giữa ESP32, Node-RED cùng Dashboard.

Trong Node-RED, thành viên xây dựng flow subscribe data, event, alert; parse JSON; lưu context; ghi nhật ký và chạy năm quy tắc. Flow cũng tạo command có token và publish xuống ESP32.

Dashboard 3D được phát triển bằng HTML, CSS, JavaScript, Three.js và MQTT.js. Giao diện hiển thị số liệu, cảm biến, FSM, barie, cảnh báo và cung cấp các nút điều khiển. Phần mô hình 3D minh họa cửa hàng cùng hướng di chuyển.

Phần kiểm thử bao gồm trạng thái kết nối Dashboard, lệnh get_status, reset, set_max, còi, mô phỏng vào/ra, command đúng hoặc sai token và kiểm thử đầu cuối. Các file chính là `nodered_flow.json`, `dashboard_3d.html` và các script kiểm thử trong thư mục `KiemThu`.

## Slide 29 – Lộ trình 10 tuần

Tuần 1 tập trung phân tích bài toán, bối cảnh, mục tiêu, use case, BOM và kiến trúc. Tuần 2 dựng mạch Wokwi với ESP32, hai PIR và các thiết bị chấp hành.

Tuần 3 hoàn thiện firmware và FSM đếm hai chiều. Tuần 4 tích hợp Wi-Fi, MQTT qua HiveMQ, telemetry, event, alert, command và reconnect.

Tuần 5 triển khai Node-RED với flow xử lý, logging và command. Tuần 6 hoàn thiện Dashboard 3D, kết nối WebSocket và cơ chế token. Tuần 7 bổ sung năm quy tắc, trạng thái đầy, quá tải, denied và các trường hợp timeout.

Tuần 8 kiểm thử End-to-End theo hai chiều: từ Wokwi lên Node-RED/Dashboard và từ Dashboard/Node-RED xuống ESP32. Tuần 9 build firmware và chạy regression 14 trên 14 ca. Tuần 10 hoàn thiện PowerPoint, ảnh minh chứng, ghi chú, báo cáo, video nếu được yêu cầu và chuẩn bị demo.

## Slide 30 – Cảm ơn

Trang kết thúc phần trình bày. Không bổ sung thông tin kỹ thuật mới.
