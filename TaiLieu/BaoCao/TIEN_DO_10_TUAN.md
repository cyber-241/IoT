# Tiến độ 10 tuần - Nhóm 25, đề tài 52

Cập nhật ngày: 28/11/2026

Phạm vi đánh giá: đồ án mô phỏng, không yêu cầu chế tạo phần cứng vật lý. Tỷ lệ dưới đây đánh giá theo deliverable và mức độ chạy/kiểm thử thực tế, không phải bảng chấm công số giờ.

## Tổng quan

- Tiến độ tổng thể ước tính: **95%**.
- Đã đạt: mô phỏng thiết bị, firmware, MQTT hai chiều, Node-RED, dashboard 3D, business rules, kiểm thử End-to-End và regression hệ thống 14/14 ca.
- Chưa chốt nghiệm thu: báo cáo Word và video demo do thành viên còn lại phụ trách. Đã có file Word trong `TaiLieu/Slide`, cần người phụ trách rà soát và xác nhận bản cuối.

## Tiến độ theo tuần

| Tuần | Mục tiêu theo kế hoạch | Minh chứng hiện có | Tiến độ | Trạng thái | Phần còn thiếu |
|---|---|---|---:|---|---|
| 1 | Phân tích bài toán và kiến trúc | Bối cảnh, mục tiêu, use case, BOM, kiến trúc 4 tầng và phân công đã có trong `TaiLieu/Slide/Nhom25_IoT.pptx`, `BOM.html`, `SoDoKienTruc.html` | 100% | Hoàn thành | Nội dung slide đã được đồng bộ ở giai đoạn cuối |
| 2 | Simulation tầng Sensing/Physical | `diagram.json`; ESP32, 2 PIR, LCD, LED, buzzer và servo chạy trên Wokwi | 100% | Hoàn thành | Không yêu cầu phần cứng thật |
| 3 | Firmware và embedded logic | `sketch.ino`; FSM nhận biết A→B/B→A, timeout, giới hạn người, từ chối lượt vào, điều khiển LCD/LED/buzzer/servo | 100% | Hoàn thành | Không còn hạng mục bắt buộc |
| 4 | Network/Connectivity | ESP32 kết nối Wi-Fi/HiveMQ; publish telemetry/event/alert; subscribe command; có topic/payload map; đã test ESP32 tự ngắt, reconnect và tiếp tục publish | 100% | Hoàn thành | Không còn hạng mục bắt buộc |
| 5 | Middleware/Automation | `nodered_flow.json` đã triển khai; nhận data, alert, event, device/status, command/response; gửi command, logging và 5 automation rules | 100% | Hoàn thành | Không còn hạng mục bắt buộc |
| 6 | Application/Platform | `dashboard_3d.html` hoạt động realtime; remote command/alert; trạng thái `DEMO TOKEN ACTIVE`; dashboard và Node-RED gắn token; ESP32 từ chối command sai token | 100% | Hoàn thành | Đã bổ sung trạng thái ESP32 online/offline và phản hồi command |
| 7 | Business rules và abnormal scenarios | Cảnh báo 80%, đầy, từ chối vào, quá tải, trở lại an toàn; timeout/state machine; đã test tình huống đầy | 100% | Hoàn thành | Có thể bổ sung ảnh test timeout nếu muốn tăng chất lượng minh chứng |
| 8 | End-to-End Integration | Dashboard→MQTT→Wokwi→actuator và Wokwi→MQTT→Node-RED/Dashboard đều chạy; có `BAO_CAO_KIEM_THU_E2E.md` | 100% | Hoàn thành | Không còn hạng mục bắt buộc |
| 9 | System Test và Documentation | Firmware build thành công; regression 14/14 ca gồm vào/ra, timeout A/B, rỗng, đầy, từ chối, đổi MAX, auth, Node-RED và reconnect; có log và báo cáo tuần 9 | 100% | Hoàn thành | Không còn hạng mục bắt buộc của tuần 9 |
| 10 | Final Demo và nghiệm thu | Slide 30 trang và speaker notes đã cập nhật; ảnh Node-RED/Dashboard toàn cảnh, bảng chân lab, sơ đồ ghép chân, đặc tính điện, checklist demo và Q&A đã có | 70% | Đang hoàn thành | Thành viên phụ trách cần chốt báo cáo Word, video và buổi chạy thử cuối |

## Đối chiếu milestone

| Milestone | Kết quả hiện tại |
|---|---|
| M1 - Device Prototype | Đạt: simulation Wokwi hoạt động |
| Firmware ổn định | Đạt bước đầu: nhiều luồng vào/ra, đầy và từ chối đã chạy |
| M2 - Connected Device | Đạt: uplink và downlink MQTT đã kiểm thử |
| Middleware xử lý | Đạt: Node-RED có rule, trạng thái, logging và notification |
| M3 - Full 4-Layer IoT | Đạt: Sensing → Network → Middleware → Application |
| Logic tự động | Đạt: nhiều rule và abnormal scenario, không chỉ bật/tắt thủ công |
| M4 - End-to-End | Đạt: hai chiều hoạt động và regression 14/14 ca có log minh chứng |
| Final | Chưa chốt đầy đủ vì báo cáo Word và video demo cần người phụ trách xác nhận bản cuối |

## Việc cần làm tiếp theo theo thứ tự

1. Rà soát và chốt file Word đã có dựa trên kiến trúc, firmware, MQTT, Node-RED, dashboard và kết quả regression.
2. Quay video demo theo trình tự trong `TaiLieu/HuongDan/CHECKLIST_DEMO_CUOI.md`.
3. Sau khi hai phần trên hoàn tất, chạy thử toàn bộ buổi trình bày một lần trên máy dùng để báo cáo.

## Kết luận

Phần kỹ thuật, slide 30 trang, ghi chú, checklist demo và tài liệu hỗ trợ đã có. Khối lượng còn lại của tuần 10 là chốt báo cáo Word, video demo và chạy thử buổi trình bày cuối.
