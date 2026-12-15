#pragma once

Phim_Bang Bat_Phim::doc()
{
    int phim = _getch();

    // Tren Windows, phim mui ten duoc gui thanh 2 ma: 224 + ma phim.
    if (phim == 0 || phim == 224)
    {
        int ma_phim = _getch();

        if (ma_phim == 72) return Phim_Bang::LEN;
        if (ma_phim == 80) return Phim_Bang::XUONG;
        if (ma_phim == 75) return Phim_Bang::TRAI;
        if (ma_phim == 77) return Phim_Bang::PHAI;

        return Phim_Bang::KHAC;
    }

    if (phim == 13) return Phim_Bang::ENTER;
    if (phim == 27) return Phim_Bang::ESC;

    return Phim_Bang::KHAC;
}

Dieu_Khien_Table_Dau_Sach::Dieu_Khien_Table_Dau_Sach(table_Dau_Sach& bang)
    : bang(&bang), dong_dang_chon(0), cot_dang_chon(0)
{
    // data[0] la hang tieu de, du lieu bat dau tu data[1].
    if (this->bang->data.size() > 1)
    {
        dong_dang_chon = 1;
    }
}

void Dieu_Khien_Table_Dau_Sach::ve_lai()
{
    // Tao mot bang hien thi rieng de them cot [ X ] ma khong sua cau truc data goc.
    Table data_hien_thi;
    data_hien_thi.format().multi_byte_characters(true);

    data_hien_thi.add_row({
        bang->data[0][0].get_text(),
        bang->data[0][1].get_text(),
        bang->data[0][2].get_text(),
        bang->data[0][3].get_text(),
        bang->data[0][4].get_text(),
        bang->data[0][5].get_text(),
        ""
    });

    data_hien_thi[0].format().font_color(Color::yellow);

    data_hien_thi.column(0).format().width(15);
    data_hien_thi.column(1).format().width(25);
    data_hien_thi.column(2).format().width(20);
    data_hien_thi.column(3).format().width(15);
    data_hien_thi.column(4).format().width(10);
    data_hien_thi.column(5).format().width(15);
    data_hien_thi.column(6).format().width(5).font_align(FontAlign::center);

    for (std::size_t i = 1; i < bang->data.size(); ++i)
    {
        std::string nut_xoa = "";
        if (i == dong_dang_chon)
        {
            nut_xoa = "[ X ]";
        }

        data_hien_thi.add_row({
            bang->data[i][0].get_text(),
            bang->data[i][1].get_text(),
            bang->data[i][2].get_text(),
            bang->data[i][3].get_text(),
            bang->data[i][4].get_text(),
            bang->data[i][5].get_text(),
            nut_xoa
        });

        // Nut xoa cua hang dang chon luon co mau do de phan biet voi cac o du lieu.
        if (i == dong_dang_chon)
        {
            data_hien_thi[data_hien_thi.size() - 1][6].format()
                .font_color(Color::red)
                .font_style({FontStyle::bold});
        }
    }

    // Danh dau o dang duoc tro toi.
    if (dong_dang_chon > 0 && dong_dang_chon < data_hien_thi.size() && cot_dang_chon < 7)
    {
        data_hien_thi[dong_dang_chon][cot_dang_chon].format()
            .font_color(Color::white)
            .font_background_color(Color::blue)
            .font_style({FontStyle::bold});
    }

    // Tao tieu de hien thi rieng, rong hon 6 don vi de can voi cot nut xoa va vach ngan moi.
    // Khong copy Table title truc tiep vi Table copy dung chung du lieu noi bo.
    Table tieu_de_hien_thi;
    tieu_de_hien_thi.format().multi_byte_characters(true);
    tieu_de_hien_thi.add_row({bang->title[0][0].get_text()});
    tieu_de_hien_thi.format()
        .height(3)
        .width(111)
        .font_align(FontAlign::center)
        .font_style({FontStyle::bold})
        .padding_top(1)
        .font_color(Color::cyan);

    Table man_hinh;
    man_hinh.format().multi_byte_characters(true).hide_border();
    man_hinh.add_row({tieu_de_hien_thi});
    man_hinh.add_row({bang->toolbar});
    man_hinh.add_row({data_hien_thi});

    // Xoa man hinh cu de tao cam giac con tro di chuyen trong bang.
    system("cls");
    std::cout << man_hinh << '\n';
    std::cout << "Mui ten: di chuyen | Enter: sua o / chon [ X ] de xoa hang | Esc: thoat\n";

    if (dong_dang_chon > 0 && dong_dang_chon < bang->data.size())
    {
        if (cot_dang_chon < 6)
        {
            std::cout << "Dang chon: hang " << dong_dang_chon
                      << ", cot " << bang->data[0][cot_dang_chon].get_text() << '\n';
        }
        else
        {
            std::cout << "Dang chon: nut [ X ] cua hang " << dong_dang_chon << '\n';
        }
    }
    else
    {
        std::cout << "Bang chua co dau sach de chon.\n";
    }
}

void Dieu_Khien_Table_Dau_Sach::di_chuyen(Phim_Bang phim)
{
    // Khong co dong du lieu nao: chi co hang tieu de.
    if (bang->data.size() <= 1)
    {
        dong_dang_chon = 0;
        cot_dang_chon = 0;
        return;
    }

    switch (phim)
    {
        case Phim_Bang::LEN:
            if (dong_dang_chon > 1) --dong_dang_chon;
            break;

        case Phim_Bang::XUONG:
            if (dong_dang_chon + 1 < bang->data.size()) ++dong_dang_chon;
            break;

        case Phim_Bang::TRAI:
            if (cot_dang_chon > 0) --cot_dang_chon;
            break;

        case Phim_Bang::PHAI:
            if (cot_dang_chon < 6) ++cot_dang_chon;
            break;

        default:
            break;
    }
}

void Dieu_Khien_Table_Dau_Sach::dong_bo_bang_goc()
{
    // Dung lai bang ngoai de no chua phien ban moi nhat cua data.
    bang->set_Dau_Sach();
    bang->merge();
}

void Dieu_Khien_Table_Dau_Sach::chinh_sua_o()
{
    if (dong_dang_chon == 0 || dong_dang_chon >= bang->data.size())
    {
        return;
    }

    // Cot thu 6 la cot nut xoa, khong phai du lieu dau sach.
    if (cot_dang_chon == 6)
    {
        xoa_dong_dang_chon();
        return;
    }

    std::cout << "Nhap noi dung moi cho ["
              << bang->data[0][cot_dang_chon].get_text() << "]: ";

    std::string noi_dung_moi;
    std::getline(std::cin, noi_dung_moi);

    if (!std::cin)
    {
        std::cin.clear();
        return;
    }

    bang->data[dong_dang_chon][cot_dang_chon].set_text(noi_dung_moi);
    dong_bo_bang_goc();
}

void Dieu_Khien_Table_Dau_Sach::xoa_dong_dang_chon()
{
    if (dong_dang_chon == 0 || dong_dang_chon >= bang->data.size())
    {
        return;
    }

    // tabulate khong co ham erase_row cong khai; tao lai data va bo qua dong can xoa.
    Table data_moi;
    data_moi.format().multi_byte_characters(true);
    data_moi.add_row({
        bang->data[0][0].get_text(),
        bang->data[0][1].get_text(),
        bang->data[0][2].get_text(),
        bang->data[0][3].get_text(),
        bang->data[0][4].get_text(),
        bang->data[0][5].get_text()
    });
    data_moi[0].format().font_color(Color::yellow);

    data_moi.column(0).format().width(15);
    data_moi.column(1).format().width(25);
    data_moi.column(2).format().width(20);
    data_moi.column(3).format().width(15);
    data_moi.column(4).format().width(10);
    data_moi.column(5).format().width(15);

    for (std::size_t i = 1; i < bang->data.size(); ++i)
    {
        if (i == dong_dang_chon)
        {
            continue;
        }

        data_moi.add_row({
            bang->data[i][0].get_text(),
            bang->data[i][1].get_text(),
            bang->data[i][2].get_text(),
            bang->data[i][3].get_text(),
            bang->data[i][4].get_text(),
            bang->data[i][5].get_text()
        });
    }

    bang->data = data_moi;

    // Sau khi xoa, chon dong dung vi tri cu; neu xoa dong cuoi thi lui ve dong truoc.
    if (bang->data.size() <= 1)
    {
        dong_dang_chon = 0;
        cot_dang_chon = 0;
    }
    else if (dong_dang_chon >= bang->data.size())
    {
        dong_dang_chon = bang->data.size() - 1;
    }

    dong_bo_bang_goc();
}

void Dieu_Khien_Table_Dau_Sach::run()
{
    // Neu co du lieu moi duoc them sau lan run truoc, chon dong dau tien.
    if (dong_dang_chon == 0 && bang->data.size() > 1)
    {
        dong_dang_chon = 1;
    }

    while (true)
    {
        ve_lai();
        Phim_Bang phim = bat_phim.doc();

        if (phim == Phim_Bang::ESC)
        {
            break;
        }

        if (phim == Phim_Bang::ENTER)
        {
            chinh_sua_o();
        }
        else
        {
            di_chuyen(phim);
        }
    }

    system("cls");
    std::cout << bang->Dau_Sach << '\n';
}
