#pragma once

void table_Muon_Tra::set_Muon_Tra()
{
    Muon_Tra = Table();
    Muon_Tra.format().multi_byte_characters(true);
    Muon_Tra.format().hide_border();
}
void table_Muon_Tra::set_title()
{
    title.format().multi_byte_characters(true);
    title.add_row({"MƯỢN TRẢ"});
    title.format().
        height(3).
        width(100 + 5). // vì các chuẩn trước.
        font_align(FontAlign::center).
        font_style({FontStyle::bold}).
        padding_top(1).
        font_color(Color::cyan);
}
void table_Muon_Tra::set_info()
{
    string trangthaithethuc;
    if (trangthaithe == Trang_Thai_The::CON_HOAT_DONG)
    {
        trangthaithethuc = "Còn Hoạt Động";
    }
    else if (trangthaithe == Trang_Thai_The::BI_KHOA)
    {
        trangthaithethuc = "Bị Khóa";
    }
    info.format().multi_byte_characters(true);
    info.add_row({to_string(Ma_The), Ho, Ten, Gioi_Tinh, trangthaithethuc});
    info.column(0).format().width(20);
    info.column(1).format().width(20);
    info.column(2).format().width(20);
    info.column(3).format().width(20);
    info.column(4).format().width(21); // tổng 101 + 4 vách = 105 khớp với title
}

void table_Muon_Tra::set_toolbar()
{
    toolbar.format().multi_byte_characters(true);
    toolbar.add_row({"Trả Sách", "Mượn Sách","Làm Mất Sách"});
    toolbar.column(0).format().width(25).font_align(FontAlign::center);
    toolbar.column(1).format().width(25).font_align(FontAlign::center);
    toolbar.column(2).format().width(25).font_align(FontAlign::center);
    toolbar.format().font_color(Color::white);
}

void table_Muon_Tra::set_data()
{
    data.format().multi_byte_characters(true);
    data.add_row({"Mã Sách", "Ngày Mượn", "Ngày Trả", "Trạng Thái"});
    data.row(0).format().font_color(Color::yellow);
    data.column(0).format().width(25);
    data.column(1).format().width(25);
    data.column(2).format().width(25);
    data.column(3).format().width(27); // tổng 102 + 3 vách = 105 khớp với title
}

void table_Muon_Tra::merge()
{
    Muon_Tra.
        add_row({title}).
        add_row({info}).
        add_row({toolbar}).
        add_row({data});
}

table_Muon_Tra::table_Muon_Tra(int Ma_The, string Ho, string Ten, string Gioi_Tinh,Danh_Sach_Muon_Tra* dsmt):
    Ma_The(Ma_The),Ho(Ho),Ten(Ten),
    Gioi_Tinh(Gioi_Tinh),trangthaithe(Trang_Thai_The::CON_HOAT_DONG),dsmt(dsmt)
{
    set_Muon_Tra();
    set_title();
    set_info();
    set_toolbar();
    set_data();
    merge();
}

void table_Muon_Tra::push(string Ma_Sach, date ngaymuon, date ngaytra, Trang_Thai_Muon_Tra trangthai)
{
    string trangthaithuc;
    if (trangthai == Trang_Thai_Muon_Tra::DANG_MUON)
    {trangthaithuc = "Đang Mượn";}
    else if (trangthai == Trang_Thai_Muon_Tra::DA_TRA)
    {trangthaithuc = "Đã Trả";}
    else if (trangthai == Trang_Thai_Muon_Tra::LAM_MAT_SACH)
    {trangthaithuc = "Làm Mất Sách";}
    data.add_row({Ma_Sach,
         to_string(ngaymuon.day) + '/' + to_string(ngaymuon.month) + '/' + to_string(ngaymuon.year),
         to_string(ngaytra.day) + '/' + to_string(ngaytra.month) + '/' + to_string(ngaytra.year),
         trangthaithuc});
    set_Muon_Tra();
    merge();
}