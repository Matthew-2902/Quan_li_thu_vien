#pragma once
void table_Dau_Sach::set_Dau_Sach()
{
    Dau_Sach=Table();
    Dau_Sach.format().multi_byte_characters(true);
    Dau_Sach.format().hide_border();
}
void table_Dau_Sach::set_title()
{
    title.format().multi_byte_characters(true);
    title.add_row({"QUẢN LÝ ĐẦU SÁCH"});
    title.format().
        height(3).
        width(100+5).// vì data có 5 vách ngăn.
        font_align(FontAlign::center).
        font_style({FontStyle::bold}).
        padding_top(1).
        font_color(Color::cyan);
}
void table_Dau_Sach::set_toolbar()
{
    toolbar.format().multi_byte_characters(true);
    toolbar.add_row({"Tìm Kiếm","Cách Hiển Thị"});
    toolbar.column(0).format().width(25).font_align(FontAlign::center);
    toolbar.column(1).format().width(25).font_align(FontAlign::center);
    toolbar.format().font_color(Color::white);
}
void table_Dau_Sach::set_data()
{
    data.format().multi_byte_characters(true);
    data.add_row({"ISBN","Tên Sách","Tác Giả","Thể Loại","Số Trang","Năm Xuất Bản"});
    data.row(0).format().font_color(Color::yellow);
    data.column(0).format().width(15);
    data.column(1).format().width(25);
    data.column(2).format().width(20);
    data.column(3).format().width(15);
    data.column(4).format().width(10);
    data.column(5).format().width(15);
}
void table_Dau_Sach::merge()
{
    Dau_Sach.
    add_row({title}).
    add_row({toolbar}).
    add_row({data});
}
table_Dau_Sach::table_Dau_Sach()
{
    set_Dau_Sach();
    set_title();
    set_toolbar();
    set_data();
    merge();
}

void table_Dau_Sach::push(int stt,string ISBN,string Ten_Sach,string Tac_Gia,
             string The_Loai, int So_Trang,int Nam_Xuat_Ban)
{
    mangstt.push_back(stt);
    data.add_row({ISBN,Ten_Sach,Tac_Gia,The_Loai,to_string(So_Trang),to_string(Nam_Xuat_Ban)});
    set_Dau_Sach();
    merge();
}
