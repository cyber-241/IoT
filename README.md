# Đồ án IoT – Nhóm 25, đề tài 52

## Các file chạy trực tiếp

- `sketch.ino`, `src/`, `platformio.ini`: firmware ESP32.
- `diagram.json`, `wokwi.toml`, `libraries.txt`: cấu hình mô phỏng Wokwi.
- `START_NODE_RED.ps1`, `nodered_flow.json`, `nodered_flow_cred.json`: Node-RED.
- `dashboard_3d.html`: Dashboard 3D chính.
- `dashboard.html`: Dashboard dự phòng/đơn giản.
- `BOM.html`, `SoDoKienTruc.html`: trang dùng để xem hoặc chụp BOM và kiến trúc.

## Thư mục đã gom

- `TaiLieu/Slide`: bản PowerPoint mới nhất, bản gốc và ghi chú 27 slide.
- `TaiLieu/BaoCao`: báo cáo tiến độ, kiểm thử và đặc tả MQTT.
- `TaiLieu/HuongDan`: hướng dẫn Wokwi, Node-RED và mô phỏng.
- `TaiLieu/DeTai`: PDF/XLSX danh sách đề tài và kế hoạch 10 tuần.
- `MinhChung`: ảnh và log minh chứng.
- `KiemThu`: các script kiểm thử tự động.

## Chạy nhanh

1. Mở `Nhom25-Wokwi.code-workspace` để VS Code dùng junction không dấu `C:\Users\Admin\wokwi-nhom25`. Không build trực tiếp từ đường dẫn ổ E có dấu vì linker ESP32 trên Windows có thể lỗi.
2. Build firmware bằng PlatformIO.
3. Trong VS Code, chạy lệnh `Wokwi: Start Simulator`.
4. Chạy Node-RED: `powershell -ExecutionPolicy Bypass -File .\START_NODE_RED.ps1`.
5. Mở `dashboard_3d.html` bằng Live Server/Live Preview.
6. Chạy regression tuần 9: `node .\KiemThu\VERIFY_WEEK9_REGRESSION.js`.

## Bản trình chiếu

- Bản dùng để nộp/trình bày: `TaiLieu/Slide/Nhom25_IoT_CAP_NHAT_NOI_DUNG_v2.pptx`.
- Ghi chú để dán vào Notes: `TaiLieu/Slide/GHI_CHU_THUYET_TRINH_27_SLIDE.md`.
- Bản gốc được giữ tại `TaiLieu/Slide/BanGoc/Nhom25_IoT.pptx`.
