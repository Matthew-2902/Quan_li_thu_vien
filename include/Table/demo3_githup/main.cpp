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
        add_row({"DG003", "Lê Văn C", "Nam", "Hoạt động"}).
        add_row({"DG004", "Phạm Văn D", "Nam", "Hoạt động"}).
        add_row({"DG005", "Nguyễn Thị E", "Nữ", "Hoạt động"}).
        add_row({"DG006", "Trần Văn F", "Nam", "Bị khóa"}).
        add_row({"DG007", "Lê Thị G", "Nữ", "Hoạt động"}).
        add_row({"DG008", "Phạm Thị H", "Nữ", "Hoạt động"}).
        add_row({"DG009", "Nguyễn Văn I", "Nam", "Hoạt động"}).
        add_row({"DG010", "Trần Thị J", "Nữ", "Hoạt động"}).
        add_row({"DG011", "Lê Văn K", "Nam", "Hoạt động"}).
        add_row({"DG012", "Phạm Văn L", "Nam", "Hoạt động"}).
        add_row({"DG013", "Nguyễn Thị M", "Nữ", "Hoạt động"}).
        add_row({"DG014", "Trần Văn N", "Nam", "Hoạt động"}).
        add_row({"DG015", "Lê Thị O", "Nữ", "Hoạt động"}).
        add_row({"DG016", "Phạm Thị P", "Nữ", "Hoạt động"}).
        add_row({"DG017", "Nguyễn Văn Q", "Nam", "Hoạt động"}).
        add_row({"DG018", "Trần Thị R", "Nữ", "Hoạt động"}).
        add_row({"DG019", "Lê Văn S", "Nam", "Hoạt động"}).
        add_row({"DG020", "Phạm Văn T", "Nam", "Hoạt động"}).
        add_row({"DG021", "Nguyễn Thị U", "Nữ", "Hoạt động"}).
        add_row({"DG022", "Trần Văn V", "Nam", "Hoạt động"}).
        add_row({"DG023", "Lê Thị W", "Nữ", "Hoạt động"}).
        add_row({"DG024", "Phạm Thị X", "Nữ", "Hoạt động"}).
        add_row({"DG025", "Nguyễn Văn Y", "Nam", "Hoạt động"}).
        add_row({"DG026", "Trần Thị Z", "Nữ", "Hoạt động"}).
        add_row({"DG027", "Lê Văn AA", "Nam", "Hoạt động"}).
        add_row({"DG028", "Phạm Văn BB", "Nam", "Hoạt động"}).  
        add_row({"DG029", "Nguyễn Thị CC", "Nữ", "Hoạt động"}).
        add_row({"DG030", "Trần Văn DD", "Nam", "Hoạt động"}).
        add_row({"DG031", "Lê Thị EE", "Nữ", "Hoạt động"}).
        add_row({"DG032", "Phạm Thị FF", "Nữ", "Hoạt động"}).
        add_row({"DG033", "Nguyễn Văn GG", "Nam", "Hoạt động"}).
        add_row({"DG034", "Trần Thị HH", "Nữ", "Hoạt động"}).
        add_row({"DG035", "Lê Văn II", "Nam", "Hoạt động"}).    
        add_row({"DG036", "Phạm Văn JJ", "Nam", "Hoạt động"}).
        add_row({"DG037", "Nguyễn Thị KK", "Nữ", "Hoạt động"}).
        add_row({"DG038", "Trần Văn LL", "Nam", "Hoạt động"}).
        add_row({"DG039", "Lê Thị MM", "Nữ", "Hoạt động"}).
        add_row({"DG040", "Phạm Thị NN", "Nữ", "Hoạt động"}).
        add_row({"DG050","Thử Nghiệm"});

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