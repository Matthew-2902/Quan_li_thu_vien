#include <iostream>
#include <string>
#include "tabulate.hpp"

using namespace tabulate;
using namespace std;


int main() {
   Table table;
   table.add_row({"Name", "Age", "City",""});
   // số cột lấy chuẩn từ add_row() đầu tiên.
   table.add_row({"Alice", "30", "New York"});
    table.add_row({"Bob", "25", "Los Angeles"});
    table.add_row({"Matthew","20","Ho Chi Minh","male"});
    table.row(0).format().font_color(Color::yellow);
    table.column(0).format().font_color(Color::yellow);
    table.column(0).format().width(20);
    table.row(0).format().height(5);
    table.row(0).format().font_align(FontAlign::center);
    table.row(0).format().padding_top(2);
    table.row(0).format().padding_bottom(3);
    // table[0] là hàng 0 là hàng đầu tiên.
    // .format().hanhvi().hanhvi() trả về tham chiếu nên chồng tham chiếu thoải mái.
    cout << table << std::endl;
}