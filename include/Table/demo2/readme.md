1. Thuộc tính (Attributes / Data Members)
Kích thước bảng:

row, col: Số lượng hàng và cột hiện tại của bảng.

Dữ liệu & Định dạng hiển thị:

data: Mảng 2 chiều lưu nội dung các ô (quy về kiểu string).

col_widths: Mảng 1 chiều lưu độ rộng tối đa của từng cột để căn thẳng vách ngăn dọc.

headers (tùy chọn): Mảng 1 chiều lưu tên tiêu đề của từng cột (nếu tách riêng hàng đầu tiên).

Trạng thái trên Terminal:

origin (tọa độ X, Y): Vị trí góc trên cùng bên trái của bảng trên màn hình console (làm mốc để nhảy con trỏ chính xác).

cur_row, cur_col (tùy chọn): Vị trí hàng và cột đang được con trỏ trỏ tới.

2. Hành vi (Behaviors / Methods)
Khởi tạo & Hủy (Lifecycle):
