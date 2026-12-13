1. table là 1 đối tượng
Table table;
cout<<table;
// để xuất nó ra màn hình

2. hàm add_row({"hello","My","name","is","Hoang"});
nhận vào 1 vector string , hoặc chuỗi các string cách nhau dấu , và chúng phải nằm trong {}.
add_row ko nhận mảng string

3. đối_tượng.format().font_color(Color::yellow);
// đổi màu cột đó hoặc hàng đó.
ví dụ:
table.row(0).format().font_color(Color::yellow);// hàng
table.column(0).format().font_color(Color::yellow);// cột

4. .format().background_color(Color::blue) bị lỗi phông nền nên ko học.

5. table.column(0).format().width(20);
// dùng để chỉnh độ rộng của cột.

6. table.row(0).format().height(5);// chỉnh độ cao của hàng.
    table.row(0).format().height(5); hoặc dùng .row()// ưu tiên nhằm mục đich tường minh
    table[0]=table.row(0) có thể dùng tùy nhu cầu.

7. căn lề ngang giữa .format().font_align(FontAlign::center);// left/right đều đc.

8. căn lề dọc .format().padding_top(n) đẩy chữ xuống n dòng.

9. căn lề dọc .format().padding_bottom(n) đẩy chữ lên n dòng

tổng số dòng của ô = số dòng chữ + padding_top + padding_bottom
nếu có căng height từ trước thì nó sẽ dịch chuyển trong khung đó nếu tổng số padding_top+padding_bottom + só dòng chứ lớn hơn nó tự động chèn thêm.

10. gộp hàng tạo bảng 
    b1: tạo bảng title/ căn độ rộng thống nhất. độ rộng sẽ gồm thêm cơ số ký tự tự động chen vào để ngăn các cột. ví dụ: stt|tên|họ. thì số ô thêm tự động thêm vào là 2 thì trong title phải +2 vào độ rộng.
    b2: ghi dữ liệu vào trong table. 
    phải tự căn độ rộng cho từng cột sao tổng = độ rộng thống nhất.
    b3: gộp title vào table qua 
    main.add_row({title}).add_row({table}).hide_border();
    để ẩn đường viền ngoài của bảng main.

11. hiển thị tiếng việt.
để cho output có tiếng việt
#include<windows.h>
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

để cho bảng lưu đc tiếng việt.
gọi    title.format().multi_byte_characters(true);
        table.format().multi_byte_characters(true);
        main.format().multi_byte_characters(true);
cho tất cả các đối tượng.