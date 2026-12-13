#include <iostream>
#include <string>
#include "tabulate.hpp"
#include<windows.h>

using namespace tabulate;
using namespace std;


int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    int width_table=100+3;// vì có 4 dòng chương trình tự thêm 3 ký tự ngăn cách.
   Table title, table, main;
   title.format().multi_byte_characters(true);
   table.format().multi_byte_characters(true);
   main.format().multi_byte_characters(true);
   title.add_row({"THÔNG TIN ĐỘC GIẢ"});
   title.format().
        height(3).
        width(width_table).
        font_align(FontAlign::center).
        padding_top(1).
        padding_bottom(1).
		font_color(Color::yellow);
    table.add_row({"Mã độc giả", "Họ và tên", "Giới tính", "Trạng thái thẻ"}).
        add_row({"DG001", "Nguyễn Văn A", "Nam", "Hoạt động"}).
        add_row({"DG002", "Trần Thị B", "Nữ", "Bị khóa"}).
        add_row({"DG003", "Lê Văn C", "Nam", "Hoạt động"});
    for(int i=0;i<4;i++)
    {
        table.column(i).format().width(25);
    }
    main.add_row({title})
        .add_row({table});
    main.format().hide_border();
    cout << main << std::endl;
    cin.get();
}