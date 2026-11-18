# Phân tích chi tiết nội dung 27 slide – Nhóm 25, đề tài 52

Tài liệu này bám theo bản `Nhom25_IoT_CAP_NHAT_NOI_DUNG_v2.pptx`. Mỗi mục dưới đây giải thích chi tiết nội dung, số liệu, thuật toán và ý nghĩa kỹ thuật đang xuất hiện trên slide tương ứng.

## Slide 1 – Trang bìa

Slide mở đầu xác định đầy đủ thông tin nhận diện của đồ án: trường, học phần Internet of Things, chủ đề số 52, tên đề tài, nhóm thực hiện và giảng viên hướng dẫn. Tên đề tài “Hệ thống đếm khách vào/ra và giới hạn số người” cho biết hệ thống có hai chức năng chính. Chức năng thứ nhất là nhận biết khách đi vào hay đi ra để cập nhật số lượng. Chức năng thứ hai là so sánh số người đang có mặt với giới hạn cho phép để kiểm soát lượt vào mới.

Danh sách thành viên gồm Nguyễn Bảo Hân và Tô Khiết Lâm, thuộc nhóm 25. Nội dung trang bìa cũng giúp phân biệt đây là đồ án IoT chứ không chỉ là một bài lập trình cảm biến. Hệ thống có thiết bị biên, kết nối mạng, xử lý dữ liệu và giao diện giám sát. Phạm vi thực hiện là mô phỏng, không lắp ráp phần cứng vật lý, nhưng vẫn mô phỏng đầy đủ hoạt động của ESP32 và các linh kiện.

## Slide 2 – Bối cảnh thực tế và lý do chọn đề tài

Slide mô tả nhu cầu quản lý số người tại cửa hàng theo thời gian thực. Trong thực tế, một cửa hàng cần biết số người đang có mặt để bảo đảm an toàn, tránh quá đông và hỗ trợ nhân viên điều phối khách. Nếu dùng nhân viên để đếm thủ công, kết quả có thể sai khi nhiều người đi qua liên tục hoặc khi nhân viên phải thực hiện nhiều nhiệm vụ cùng lúc.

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

Các công cụ trên tương ứng với các phần khác nhau của hệ thống nhưng cùng dùng một cấu trúc topic. Điều này giúp dữ liệu do Wokwi tạo ra có thể đồng thời xuất hiện trên Node-RED và Dashboard.

## Slide 5 – Phân tích chi tiết bài toán quản lý mật độ khách

PIR A được quy ước đặt ngoài cửa và PIR B đặt trong cửa. Vị trí này quyết định cách hiểu thứ tự tín hiệu. Khi A kích hoạt trước B, chuyển động có hướng từ ngoài vào trong. Khi B kích hoạt trước A, chuyển động có hướng từ trong ra ngoài. Nếu chỉ một PIR kích hoạt rồi hết thời gian chờ, hệ thống không xác nhận lượt vào hoặc ra.

Ba biến chính gồm `total_in`, `total_out` và `current_people`. `total_in` lưu tổng số lượt vào đã được chấp nhận. `total_out` lưu tổng số lượt ra hợp lệ. `current_people` thể hiện số người đang có mặt và về ý nghĩa bằng tổng vào trừ tổng ra. Firmware có điều kiện bảo vệ để current không giảm xuống dưới 0.

Biến MAX quy định sức chứa. Khi current nhỏ hơn MAX, hệ thống có thể cho phép lượt vào. Khi current bằng MAX, một yêu cầu vào mới bị từ chối, servo giữ đóng và biến denied tăng. Nếu người quản lý hạ MAX xuống thấp hơn current, trạng thái chuyển thành quá tải.

Mỗi thay đổi được phản hồi tại cửa và trên mạng. LCD hiển thị số liệu, LED thể hiện trạng thái, buzzer phát âm báo và servo mô phỏng barie. ESP32 đồng thời publish dữ liệu MQTT để Node-RED và Dashboard cập nhật.

## Slide 6 – Đếm hai chiều bằng hai cảm biến PIR

PIR là cảm biến hồng ngoại thụ động, dùng để phát hiện sự thay đổi bức xạ hồng ngoại do vật thể có nhiệt độ như cơ thể người chuyển động trong vùng quan sát. Trong Wokwi, hành vi này được mô phỏng bằng nút “Simulate motion”. Khi có chuyển động, chân OUT lên HIGH; khi kết thúc, chân OUT trở về LOW.

Một PIR không thể xác định hướng vì tín hiệu HIGH giống nhau dù người đi vào hay đi ra. Vì vậy, hệ thống dùng hai PIR bố trí nối tiếp. PIR A nối GPIO 18 và đại diện phía ngoài. PIR B nối GPIO 19 và đại diện phía trong. Thứ tự xuất hiện của hai cạnh tín hiệu tạo thành thông tin hướng.

Firmware không tăng bộ đếm ngay khi cảm biến đầu tiên kích hoạt. Nó chuyển sang trạng thái chờ cảm biến thứ hai. Chỉ chuỗi A rồi B trong thời gian cho phép mới tạo sự kiện IN; chuỗi B rồi A mới tạo sự kiện OUT. Cách này hạn chế việc một người đứng gần một PIR bị tính nhầm là đã đi qua cửa.

## Slide 7 – Máy trạng thái FSM và thuật toán khử nhiễu

FSM tổ chức quá trình xử lý thành các trạng thái rõ ràng. IDLE là trạng thái chờ, khi hai PIR không tạo một chuỗi đang xử lý. A_FIRST nghĩa là PIR A đã kích hoạt trước và firmware đang chờ PIR B. B_FIRST có ý nghĩa ngược lại.

Nếu đang ở A_FIRST và B kích hoạt trong 8.000 ms, FSM xác nhận IN_CONFIRMED. Nếu đang ở B_FIRST và A kích hoạt đúng thời gian, FSM xác nhận OUT_CONFIRMED. Nếu hết thời gian nhưng cảm biến thứ hai không xuất hiện, chuỗi bị hủy và hệ thống trở về IDLE mà không thay đổi bộ đếm.

ENTRY_DENIED biểu diễn trường hợp chuỗi vào xảy ra khi cửa hàng đã đầy. Hệ thống ghi nhận lượt bị từ chối thay vì tăng current. BOTH_BLOCKED xử lý khi hai cảm biến cùng bị giữ ở trạng thái hoạt động, tránh FSM bị kẹt vô thời hạn.

Debounce 40 ms yêu cầu tín hiệu ổn định đủ lâu trước khi công nhận thay đổi. Sequence timeout 8 giây giới hạn thời gian giữa hai cảm biến. Clear timeout 6 giây buộc hệ thống phục hồi nếu tín hiệu không trở về trạng thái bình thường. Ba tham số này giúp hệ thống vừa phản hồi nhanh vừa tránh đếm lặp hoặc đếm sai.

## Slide 8 – Use Case 1: Đếm lượt khách vào

Use case bắt đầu khi một khách di chuyển từ ngoài vào trong cửa hàng. Trạng thái ban đầu là FSM ở IDLE, hai PIR ở LOW và barie đóng. Khi khách đi vào vùng của PIR A, A chuyển HIGH và firmware ghi nhận A là cảm biến đầu tiên.

Trước khi mở barie, ESP32 kiểm tra current có nhỏ hơn MAX hay không. Nếu còn chỗ, servo mở từ 0 độ lên 90 độ và FSM chuyển sang A_FIRST. Khách tiếp tục di chuyển qua PIR B. Khi B kích hoạt trong thời gian cho phép, chuỗi A rồi B được xác nhận là một lượt vào hợp lệ.

Sau khi xác nhận, `total_in` tăng một và `current_people` tăng một. LCD cùng LED được cập nhật, buzzer phát tiếng xác nhận và ESP32 publish event IN. Telemetry mới chứa current, in, out, denied, max, trạng thái cảm biến, FSM và barie.

Khi hai PIR trở về LOW, servo đóng và FSM quay lại IDLE. Nếu current đã bằng MAX ngay khi A phát hiện chuyển động, hệ thống không mở barie mà chuyển sang xử lý từ chối.

## Slide 9 – Phân tích kỹ thuật thuật toán vào

Servo bắt đầu ở góc 0 độ, tương ứng với barie đóng. Khi PIR A lên HIGH, firmware không phản ứng ngay với một xung ngắn mà kiểm tra debounce. Sau khi tín hiệu ổn định, firmware kiểm tra điều kiện sức chứa.

Nếu `current_people < MAX_PEOPLE`, servo được điều khiển tới 90 độ. Thời điểm A kích hoạt được lưu để tính timeout. FSM chuyển sang A_FIRST và vòng lặp chính tiếp tục xử lý MQTT, LCD, buzzer và các nhiệm vụ khác trong lúc chờ B. Thuật toán không dùng một lệnh delay dài để chặn chương trình.

Nếu B kích hoạt trước khi đủ 8 giây, hàm xử lý lượt vào tăng hai biến total_in và current_people. Hệ thống phát tiếng bíp ngắn, cập nhật màn hình và publish sự kiện. Nếu B không xuất hiện, firmware đóng servo, hủy chuỗi và giữ nguyên toàn bộ số liệu.

Việc chỉ tăng bộ đếm sau khi hoàn thành chuỗi là điểm quan trọng. PIR A đơn lẻ mới thể hiện ý định hoặc chuyển động gần cửa, chưa đủ bằng chứng rằng người đó đã đi vào bên trong.

## Slide 10 – Use Case 2: Đếm lượt khách ra

Use case khách ra sử dụng thứ tự ngược lại. Người đang ở bên trong sẽ đi qua PIR B trước, sau đó đi qua PIR A ở phía ngoài. Khi B kích hoạt, FSM chuyển sang B_FIRST và bắt đầu chờ A.

Nếu A xuất hiện trong 8 giây, hệ thống xác nhận sự kiện OUT. `total_out` tăng một. `current_people` giảm một nếu giá trị hiện tại lớn hơn 0. ESP32 gửi event OUT và telemetry mới lên broker.

Việc ra khỏi cửa không bị giới hạn bởi MAX. Ngay cả khi cửa hàng đầy hoặc đang ở trạng thái quá tải, sự kiện OUT vẫn cần được chấp nhận vì nó làm giảm mật độ. Sau khi current giảm xuống dưới MAX, hệ thống chuyển từ đầy hoặc quá tải về trạng thái an toàn.

Nếu current đang bằng 0 nhưng người dùng vẫn mô phỏng B rồi A, firmware không cho phép current giảm tiếp. Điều kiện này bảo vệ dữ liệu trước thao tác mô phỏng sai hoặc tín hiệu bất thường.

## Slide 11 – Thuật toán ra và xử lý giới hạn âm

Khi PIR B chuyển HIGH ổn định, firmware lưu thời điểm bắt đầu và chuyển sang B_FIRST. Trong trạng thái này, PIR A phải kích hoạt trong khoảng sequence timeout. Nếu timeout xảy ra trước, chuỗi bị hủy và hệ thống quay về IDLE.

Khi chuỗi B rồi A hợp lệ, firmware kiểm tra current trước khi giảm. Nếu current bằng 0, sự kiện không làm thay đổi số liệu vì không thể có số người âm. Nếu current lớn hơn 0, total_out tăng và current giảm.

Sau khi dữ liệu thay đổi, LCD hiển thị lại tổng vào, tổng ra và số người hiện tại. LED xanh hoặc đỏ được cập nhật theo quan hệ giữa current và MAX. Servo trở về góc 0 độ sau khi sự kiện kết thúc.

Event OUT mô tả loại sự kiện, current, MAX và các số liệu liên quan. Telemetry sau đó giúp Node-RED cùng Dashboard có cùng trạng thái với ESP32. Điều này cho thấy việc bảo vệ số âm được thực hiện tại tầng thiết bị, không phụ thuộc vào giao diện.

## Slide 12 – Use Case 3: Đạt giới hạn và từ chối lượt vào

Điều kiện đầy xảy ra khi `current_people == MAX_PEOPLE`. Lúc này LED đỏ sáng, LED xanh tắt, LCD báo đầy và servo giữ ở góc đóng. Khi PIR A tiếp tục phát hiện một người muốn vào, firmware không mở barie.

Nếu chuỗi vào được tạo, hệ thống xử lý thành sự kiện DENIED. `denied_entries` tăng một, nhưng `total_in` và `current_people` không tăng vì người đó chưa được chấp nhận vào. Buzzer phát âm cảnh báo thay cho tiếng bíp xác nhận.

ESP32 publish alert ENTRY_DENIED và event DENIED. Node-RED nhận dữ liệu để tạo notification, còn Dashboard hiển thị số lượt bị từ chối và trạng thái đầy. Cách xử lý này đáp ứng yêu cầu “giới hạn số người” thay vì chỉ cảnh báo sau khi đã vượt mức.

Trạng thái quá tải được phân biệt với trạng thái đầy. Firmware không tự cho current vượt MAX qua một lượt vào. Quá tải chỉ có thể xuất hiện khi MAX bị hạ xuống thấp hơn current đang có, ví dụ current bằng 5 nhưng MAX được đổi thành 3.

## Slide 13 – Node-RED, quy tắc tự động và điều khiển downlink

Node-RED subscribe ba nhóm topic. Topic data chứa telemetry đầy đủ. Topic event chứa các sự kiện IN, OUT hoặc DENIED. Topic alert chứa cảnh báo như ENTRY_DENIED hoặc thông báo quá tải.

Flow parse JSON và lưu các trường current, total_in, total_out, denied, max, status, gate_open cùng thời gian cập nhật. Dữ liệu đã chuẩn hóa được dùng cho logging và các quy tắc tự động.

Năm quy tắc gồm: cảnh báo khi current đạt từ 80 phần trăm sức chứa nhưng chưa đầy; thông báo khi trạng thái chuyển sang đầy; thông báo khi denied tăng; cảnh báo khẩn cấp khi current lớn hơn MAX; và thông báo khi trạng thái trở lại an toàn. Flow theo dõi trạng thái trước đó để tránh phát lặp cùng một notification liên tục.

Ở chiều downlink, Node-RED publish command tới topic điều khiển. Command được đóng gói dưới dạng JSON và có token `nhom25-demo-52`. ESP32 parse JSON, kiểm tra token rồi mới thực hiện get_status, reset, set_max, buzzer hoặc mô phỏng vào/ra. Lệnh sai định dạng hoặc sai token bị từ chối.

## Slide 14 – Use Case 4: Dashboard 3D và điều khiển từ xa

Dashboard hiển thị nhóm số liệu chính gồm số người hiện tại, tổng lượt vào, tổng lượt ra, số lượt bị từ chối, MAX và tỷ lệ sử dụng. Các trạng thái kỹ thuật gồm PIR A, PIR B, FSM, barie, MQTT và cảnh báo cũng được hiển thị để hỗ trợ kiểm tra hệ thống.

Khu vực 3D mô phỏng cửa hàng, cửa ra vào và vị trí cảm biến. Khi nhận một sự kiện IN hoặc OUT, giao diện có thể chạy hoạt ảnh thể hiện hướng di chuyển tương ứng. Mô hình này giúp biểu diễn trực quan mối quan hệ giữa thứ tự cảm biến và thay đổi bộ đếm.

Dashboard cung cấp các lệnh lấy trạng thái, đặt lại bộ đếm, thay đổi MAX, bật hoặc tắt còi và mô phỏng sự kiện vào/ra. Mỗi lệnh được chuyển thành JSON có token rồi publish qua MQTT WebSocket.

Dashboard kết nối trực tiếp tới HiveMQ tại `wss://broker.hivemq.com:8884/mqtt`. Node-RED cũng kết nối broker nhưng không nằm giữa Dashboard và Wokwi. Cả hai là client song song, cùng nhận dữ liệu ESP32 và đều có thể gửi command xuống thiết bị.

## Slide 15 – BOM phần cứng mô phỏng

ESP32 DevKit V1 là bộ điều khiển chính. Nó đọc hai cảm biến, chạy FSM, tính toán số người, điều khiển thiết bị tại cửa và giao tiếp Wi-Fi/MQTT. ESP32 vừa thuộc tầng thiết bị biên vừa thực hiện một phần chức năng mạng.

Hai PIR Motion Sensor tạo tín hiệu phát hiện chuyển động. PIR A nối GPIO 18 và đại diện phía ngoài; PIR B nối GPIO 19 và đại diện phía trong. Hai cảm biến tạo dữ liệu đầu vào để suy ra hướng A sang B hoặc B sang A.

LCD2004 I2C là màn hình bốn dòng. Nó hiển thị tổng lượt vào, tổng lượt ra, current trên MAX và trạng thái an toàn, đầy hoặc quá tải. Giao tiếp I2C dùng GPIO 21 cho SDA và GPIO 22 cho SCL.

LED xanh ở GPIO 4 báo trạng thái an toàn. LED đỏ ở GPIO 5 báo đầy, quá tải hoặc từ chối. Buzzer ở GPIO 15 tạo âm xác nhận và cảnh báo. Servo ở GPIO 13 mô phỏng barie, đóng ở 0 độ và mở ở 90 độ. Hai điện trở 220 ôm mắc nối tiếp với LED để hạn dòng trong sơ đồ mô phỏng.

BOM phần cứng mô tả thành phần và cấu hình, không phải chi phí mua sắm vì đồ án không yêu cầu chế tạo phần cứng thật.

## Slide 16 – BOM phần mềm và dịch vụ

VS Code, PlatformIO và Wokwi Simulator tạo thành nhóm công cụ phát triển. VS Code dùng để chỉnh sửa, PlatformIO quản lý project và build, Wokwi chạy firmware cùng mạch mô phỏng.

HiveMQ Public Broker là dịch vụ MQTT trung tâm. ESP32 và Node-RED dùng TCP 1883, còn Dashboard dùng WSS 8884 với đường dẫn `/mqtt`. Broker chuyển message giữa các client dựa trên topic.

Node-RED 5.0.9 thuộc tầng middleware. Nó parse JSON, lưu log, chạy năm quy tắc cảnh báo và tạo command có token. Dashboard 3D thuộc tầng ứng dụng, được viết bằng HTML, CSS và JavaScript với Three.js cùng MQTT.js.

Các thư viện firmware gồm LiquidCrystal_I2C để điều khiển LCD, PubSubClient để dùng MQTT, ArduinoJson để tạo và đọc JSON, ESP32Servo để điều khiển servo. Node.js được dùng cho các script kiểm thử tự động. Bộ công cụ này cho phép kiểm tra cả phần thiết bị, kết nối, middleware và giao diện.

## Slide 17 – Kiến trúc IoT bốn tầng

Tầng 1 là Sensing và Physical Edge. Hai PIR cung cấp dữ liệu chuyển động. ESP32 xử lý thứ tự cảm biến bằng FSM, quản lý bộ đếm và điều khiển LCD, LED, buzzer cùng servo. Logic giới hạn được đặt tại tầng này để hệ thống tại cửa vẫn hoạt động khi mất mạng.

Tầng 2 là Network và Connectivity. ESP32 kết nối Wi-Fi Wokwi-GUEST và truyền MQTT qua HiveMQ Public Broker. Uplink gồm data, event và alert. Downlink gồm command có token.

Tầng 3 là Middleware và Automation. Node-RED nhận message, parse payload, chuẩn hóa trạng thái, ghi log, chạy năm quy tắc và publish notification. Node-RED cũng gửi lệnh xuống ESP32.

Tầng 4 là Application và User Interface. Dashboard 3D hiển thị current, tổng vào/ra, denied, MAX, cảm biến, FSM, barie và cảnh báo. Người quản lý có thể gửi lệnh từ xa.

Luồng uplink đi từ ESP32 qua HiveMQ tới Node-RED và Dashboard. Luồng downlink đi từ Dashboard hoặc Node-RED qua HiveMQ về ESP32. Phản hồi tại cửa được ESP32 thể hiện trên các thiết bị chấp hành.

## Slide 18 – Sơ đồ nguyên lý và bảng cấu hình chân

PIR A có chân OUT nối GPIO 18; PIR B nối GPIO 19. Nguồn và GND của hai cảm biến nối với nguồn và GND chung trong mạch. Hai GPIO được cấu hình INPUT để đọc mức HIGH hoặc LOW.

LCD2004 giao tiếp I2C, SDA nối GPIO 21 và SCL nối GPIO 22. I2C giảm số dây tín hiệu so với cách điều khiển LCD song song và cho phép hiển thị bốn dòng thông tin.

LED xanh nối GPIO 4 và LED đỏ nối GPIO 5 qua điện trở 220 ôm. Buzzer nối GPIO 15. Dây điều khiển servo nối GPIO 13; servo dùng đường nguồn và GND chung.

Các kết nối này phải nhất quán giữa sơ đồ `diagram.json` và khai báo trong `sketch.ino`. Nếu thay đổi dây nhưng không sửa firmware, ESP32 sẽ đọc hoặc điều khiển sai chân. Bảng wiring vì vậy vừa là tài liệu thiết kế vừa là cơ sở kiểm tra lỗi mạch.

## Slide 19 – Cấu hình chân và tham số firmware

Slide tổng hợp các GPIO và tham số thời gian dùng trong chương trình. PIR A ở 18, PIR B ở 19, LCD sử dụng 21 và 22, LED dùng 4 và 5, buzzer dùng 15, servo dùng 13. Hai PIR active HIGH, tức chuyển động được xem là có mặt khi tín hiệu bằng HIGH.

Debounce 40 ms giúp bỏ qua thay đổi quá ngắn. Sequence timeout 8.000 ms là thời gian tối đa từ cảm biến thứ nhất tới cảm biến thứ hai. Clear timeout 6.000 ms giúp hệ thống thoát khỏi tình trạng tín hiệu không được nhả đúng cách.

Servo đóng ở 0 độ và mở ở 90 độ. Telemetry được publish định kỳ mỗi 2.000 ms để client kết nối sau vẫn nhận được trạng thái hiện tại. MQTT retry 5.000 ms quy định thời gian giữa các lần thử kết nối lại.

Các giá trị này phù hợp với thao tác mô phỏng. Khi triển khai thật, timeout cần được hiệu chỉnh dựa trên khoảng cách cảm biến và tốc độ di chuyển thực tế.

## Slide 20 – Mạch mô phỏng hoàn chỉnh

Ảnh cho thấy toàn bộ mạch đang chạy trong Wokwi Simulator tích hợp với VS Code. Hai PIR nằm phía trên. ESP32, hai LED và buzzer nằm bên trái. Servo barie nằm bên phải. LCD2004 nằm phía dưới.

LCD hiển thị trạng thái ban đầu: tổng vào bằng 0, tổng ra bằng 0, current bằng 0 trên MAX 5 và trạng thái an toàn. LED xanh đang sáng, tương ứng current nhỏ hơn MAX. Servo đang ở vị trí đóng để chờ một chuỗi hợp lệ.

Ảnh xác nhận phiên bản hiện tại đã thay nút bấm bằng hai PIR. Người dùng tương tác bằng chức năng “Simulate motion” của từng cảm biến. Đồng hồ mô phỏng trên giao diện cho thấy simulation đang hoạt động, không phải một sơ đồ tĩnh.

Trong lúc mạch chạy, terminal Wokwi hiển thị quá trình kết nối Wi-Fi, kết nối MQTT và các chuyển trạng thái FSM. Dữ liệu mạch cũng được gửi ra Node-RED và Dashboard nếu hai thành phần đó đang kết nối broker.

## Slide 21 – Tình huống khách vào theo chuỗi A sang B

Ảnh thể hiện kết quả sau một chuỗi vào hợp lệ. PIR A được kích hoạt trước, PIR B được kích hoạt sau. FSM nhận thứ tự A rồi B và tạo sự kiện IN.

LCD cho thấy tổng khách vào bằng 1, tổng khách ra bằng 0 và số người hiện tại bằng 1 trên MAX 5. Ba giá trị này nhất quán vì current bằng 1 trừ 0. Trạng thái vẫn là an toàn do current còn nhỏ hơn MAX.

Khi A kích hoạt, servo mở để cho phép người đi qua. Sau khi B xác nhận lượt vào và hai PIR được nhả, servo đóng lại. LED xanh duy trì trạng thái an toàn.

Ở tầng mạng, ESP32 publish event IN và telemetry chứa số liệu mới. Node-RED ghi lại sự kiện, còn Dashboard tăng current và có thể hiển thị hoạt ảnh người đi từ ngoài vào trong.

## Slide 22 – Tình huống khách ra theo chuỗi B sang A

Ảnh thể hiện kết quả sau một chuỗi ra hợp lệ. Trước đó hệ thống đã có một lượt vào nên current bằng 1. PIR B được kích hoạt trước, sau đó PIR A kích hoạt trong thời gian cho phép. FSM xác nhận sự kiện OUT.

LCD hiển thị tổng khách vào vẫn bằng 1, tổng khách ra tăng lên 1 và current giảm về 0 trên MAX 5. Công thức 1 trừ 1 bằng 0 cho thấy bộ đếm hai chiều hoạt động đúng.

Trạng thái vẫn báo an toàn và LED xanh sáng. Servo trở lại vị trí đóng sau khi chuỗi kết thúc. Nếu tiếp tục mô phỏng một lượt ra khi current đã bằng 0, firmware không giảm thêm, nhờ điều kiện bảo vệ số âm.

ESP32 publish event OUT và telemetry mới. Dashboard cập nhật current về 0, còn Node-RED thêm một mục tương ứng vào nhật ký sự kiện.

## Slide 23 – Tình huống đạt giới hạn và từ chối lượt vào

LCD trong ảnh hiển thị tổng khách vào bằng 6, tổng khách ra bằng 1 và current bằng 5 trên MAX 5. Các số liệu không mâu thuẫn vì 6 lượt vào trừ 1 lượt ra còn 5 người đang có mặt.

Do current bằng MAX, trạng thái là đầy. LED đỏ sáng, LED xanh tắt và servo giữ đóng. Khi xuất hiện thêm một yêu cầu vào, firmware không tăng total_in hoặc current mà tăng biến denied.

Dòng cuối LCD hiển thị “ĐẦY – TỪ CHỐI: 1”, cho biết đã có một lượt vào bị từ chối. Buzzer phát cảnh báo. ESP32 publish event DENIED cùng alert ENTRY_DENIED.

Node-RED nhận sự kiện để phát notification và ghi log. Dashboard hiển thị current 5 trên 5, số lượt từ chối và trạng thái đầy. Khi có một lượt ra hợp lệ, current giảm còn 4 và hệ thống chuyển trở lại trạng thái an toàn.

## Slide 24 – Phân công nhiệm vụ lập trình thiết bị

Nguyễn Bảo Hân phụ trách tầng thiết bị nhúng và kết nối từ ESP32. Phần mô phỏng phần cứng gồm dựng mạch Wokwi với hai PIR, LCD2004, LED xanh, LED đỏ, buzzer và servo barie.

Phần firmware gồm khai báo GPIO, đọc tín hiệu PIR, xây dựng FSM, debounce, timeout, bảo vệ số âm, kiểm tra MAX và từ chối lượt vào. Thành viên này cũng triển khai phản hồi trên LCD, LED, buzzer và servo.

Phần kết nối gồm Wi-Fi Wokwi-GUEST, HiveMQ Public Broker, topic MQTT, payload JSON, publish telemetry, event, alert, subscribe command và reconnect. Command được kiểm tra token trước khi thực hiện.

Phần kiểm thử gồm build firmware, chạy Wokwi, quan sát terminal và kiểm tra các kịch bản vào, ra, timeout, rỗng, đầy, denied, đổi MAX và reconnect. Các file chính liên quan là `sketch.ino`, `diagram.json`, `platformio.ini`, `wokwi.toml` và thư mục `src`.

## Slide 25 – Phân công nhiệm vụ xử lý máy chủ

Tô Khiết Lâm phụ trách MQTT ở phía ứng dụng, Node-RED và Dashboard 3D. Phần MQTT bao gồm kiểm tra topic, cấu trúc payload và dòng dữ liệu hai chiều giữa ESP32, Node-RED cùng Dashboard.

Trong Node-RED, thành viên xây dựng flow subscribe data, event, alert; parse JSON; lưu context; ghi nhật ký và chạy năm quy tắc. Flow cũng tạo command có token và publish xuống ESP32.

Dashboard 3D được phát triển bằng HTML, CSS, JavaScript, Three.js và MQTT.js. Giao diện hiển thị số liệu, cảm biến, FSM, barie, cảnh báo và cung cấp các nút điều khiển. Phần mô hình 3D minh họa cửa hàng cùng hướng di chuyển.

Phần kiểm thử bao gồm trạng thái kết nối Dashboard, lệnh get_status, reset, set_max, còi, mô phỏng vào/ra, command đúng hoặc sai token và kiểm thử đầu cuối. Các file chính là `nodered_flow.json`, `nodered_flow_cred.json` và `dashboard_3d.html`.

## Slide 26 – Lộ trình chi tiết 10 tuần

Tuần 1 tập trung phân tích bài toán, bối cảnh, mục tiêu, use case, BOM và kiến trúc. Tuần 2 dựng mạch Wokwi với ESP32, hai PIR và các thiết bị chấp hành.

Tuần 3 hoàn thiện firmware và FSM đếm hai chiều. Tuần 4 tích hợp Wi-Fi, MQTT qua HiveMQ, telemetry, event, alert, command và reconnect.

Tuần 5 triển khai Node-RED với flow xử lý, logging và command. Tuần 6 hoàn thiện Dashboard 3D, kết nối WebSocket và cơ chế token. Tuần 7 bổ sung năm quy tắc, trạng thái đầy, quá tải, denied và các trường hợp timeout.

Tuần 8 kiểm thử End-to-End theo hai chiều: từ Wokwi lên Node-RED/Dashboard và từ Dashboard/Node-RED xuống ESP32. Tuần 9 build firmware và chạy regression 14 trên 14 ca. Tuần 10 hoàn thiện PowerPoint, ảnh minh chứng, ghi chú, báo cáo, video nếu được yêu cầu và chuẩn bị demo.

Phần kỹ thuật từ tuần 1 đến tuần 9 đã hoàn thành. Nội dung slide, ảnh PIR và các tình huống Wokwi cũng đã được cập nhật. Phần còn lại chủ yếu thuộc khâu đóng gói báo cáo và trình bày cuối kỳ.

## Slide 27 – Kết thúc

Slide kết thúc dùng để tổng hợp giá trị của đồ án. Tầng thiết bị đã có hai PIR, ESP32, LCD, LED, buzzer và servo. Firmware có FSM nhận biết A sang B hoặc B sang A, timeout, debounce, bảo vệ số âm và giới hạn MAX.

Tầng kết nối sử dụng MQTT qua HiveMQ. ESP32 gửi telemetry, event và alert; đồng thời nhận command có token. Tầng middleware sử dụng Node-RED để xử lý dữ liệu, ghi log và thực hiện năm quy tắc. Tầng ứng dụng sử dụng Dashboard 3D để giám sát và điều khiển.

Các ảnh minh chứng cho thấy hệ thống xử lý đúng lượt vào, lượt ra và trạng thái đầy. Bộ regression tuần 9 đạt 14 trên 14 ca. Toàn bộ hệ thống được thực hiện bằng mô phỏng theo yêu cầu của lớp, nhưng vẫn thể hiện đầy đủ kiến trúc và luồng dữ liệu của một hệ thống IoT bốn tầng.
