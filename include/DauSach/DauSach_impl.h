#pragma once
//----------Dau_Sach----------//
    Dau_Sach::Dau_Sach(string ISBN,string Ten_Sach,string Tac_Gia,
             string The_Loai, int So_Trang,int Nam_Xuat_Ban,int soluong):
             ISBN(ISBN),Ten_Sach(Ten_Sach),Tac_Gia(Tac_Gia),
             The_Loai(The_Loai),So_Trang(So_Trang),Nam_Xuat_Ban(Nam_Xuat_Ban),soluong(soluong)
             {  
                // Tạo mã Sách cơ bản
                Ma_Sach_coban = "";
                for (int i = 0; i < (int)Ten_Sach.length(); i++)
                    {
                        if (Ten_Sach[i] != ' ' && (i == 0 || Ten_Sach[i - 1] == ' '))
                            {
                                char c = Ten_Sach[i];
                                if (c >= 'a' && c <= 'z') c -= 32;
                                Ma_Sach_coban += c;
                            }
                    }
                Ma_Sach_coban += "-" + ISBN + "-";  
                // Tạo Danh mục Sách.
                    for(int i=0;i<soluong;i++)
                        {
                            dms.push(Ma_Sach_coban+(i<10?"0":"")+to_string(i),CHO_MUON_DUOC,"");
                        }
            }
// hàm để testing ko đc mở khóa ngoài khi test-------------------------------//
//     void Dau_Sach::in()
//     {
// cout << "ISBN: " << ISBN << " | "
//          << "Ten sach: " << Ten_Sach << " | "
//          << "Tac gia: " << Tac_Gia << " | "
//          << "The loai: " << The_Loai << " | "
//          << "So trang: " << So_Trang << " | "
//          << "Nam XB: " << Nam_Xuat_Ban << " | "
//          << "So luong: " << soluong << " | "
//          << "Dang muon: " << soluongmuon << " | "
//          << "Ma co ban: " << Ma_Sach_coban << endl;

//     cout << "  -> Danh muc sach (" << dms.get_soluong_detienkhiluu() << " ban sao):\n";
//     for (int i = 0; i < soluong; i++)
//     {
//         string ma = Ma_Sach_coban + (i < 10 ? "0" : "") + to_string(i);
//         nodedms* p = dms.find(ma);
//         if (p != nullptr)
//         {
//             cout << "     [" << i << "] Ma: " << p->Ma_Sach
//                  << " | Trang thai: " << p->trangthai
//                  << " | Vi tri: " << (p->vitri == "" ? "Chua xep" : p->vitri) << endl;
//         }
//     }
//     }
//------------------------------------------------------------------------//


    //----------------------//
    // tương tác với danh mục sách.
	// void Dau_Sach::danhapsoluongsach(int n,string vitri)
	// {
	// 	for(int i=soluong;i<n+soluong;i++)
	// 	{
	// 		dms.push(Ma_Sach_coban+"__"+to_string(i),CHO_MUON_DUOC,vitri);
	// 	}
	// 	soluong+=n;
	// }
//-----------------------------//

//----------Danh_Sach_Dau_Sach----------//   

//-----------------Các hàm cơ bản----------------//
    Danh_Sach_Dau_Sach::~Danh_Sach_Dau_Sach()
    {
        for(int i=0;i<n;i++)
        {
            delete node[i];
        }
    }
    bool Danh_Sach_Dau_Sach::delete_Dau_Sach(Dau_Sach*& ds)
    {
        if (ds == nullptr || ds->soluongmuon > 0)
            return false; // Không xóa nếu con trỏ rỗng hoặc vẫn còn sách đang được mượn
        int idx = -1;
        for (int i = 0; i < n; i++)
        {
            if (node[i] == ds)
            {
                idx = i;
                break;
            }
        }
        if (idx == -1)
            return false; // Không tìm thấy trong danh sách
        Dau_Sach* target = ds;
        ds = nullptr; // Gán nullptr trước khi dồn mảng để tránh ghi đè nhầm nếu ds chính là node[idx]
        delete target;
        for (int i = idx; i < n - 1; i++)
        {
            node[i] = node[i + 1];
        }
        node[--n] = nullptr;
        return true;
    }
    bool Danh_Sach_Dau_Sach::delete_Dau_Sach(int stt)
    {
        if (stt < 0 || stt >= n || node[stt] == nullptr || node[stt]->soluongmuon > 0)
            return false;
        delete node[stt];
        for (int i = stt; i < n - 1; i++)
        {
            node[i] = node[i + 1];
        }
        node[--n] = nullptr;
        return true;
    }   
    void Danh_Sach_Dau_Sach::push(string ISBN,string Ten_Sach,string Tac_Gia,
             string The_Loai, int So_Trang,int Nam_Xuat_Ban,int soluong)
             {
                theloai.push(The_Loai);
                node[n++]=new Dau_Sach(ISBN,Ten_Sach,Tac_Gia,The_Loai,So_Trang,Nam_Xuat_Ban,soluong);
                sort();
             }
    
    void Danh_Sach_Dau_Sach::sort()
    {
        int k=0;
        for(int i=0;i<n;i++)
        {
            k=i;
            for(int j=i;j<n;j++)
            {
                if(node[k]->Ten_Sach>node[j]->Ten_Sach) k=j;
            }

            Dau_Sach* temp=node[k];
            node[k]=node[i];
            node[i]=temp;
        }
    }

//--------------------hàm get------------------------//
    Dau_Sach* Danh_Sach_Dau_Sach::get_ptr_Dau_Sach(int stt)
    {
        if (stt < 0 || stt >= n || node[stt] == nullptr) return nullptr;
        return node[stt];
    }
    string Danh_Sach_Dau_Sach::get_ISBN(int stt)
    {
        if (stt < 0 || stt >= n || node[stt] == nullptr) return "";
        return node[stt]->ISBN;
    }
    string Danh_Sach_Dau_Sach::get_Ten_Sach(int stt)
    {
        if (stt < 0 || stt >= n || node[stt] == nullptr) return "";
        return node[stt]->Ten_Sach;
    }
    string Danh_Sach_Dau_Sach::get_Tac_Gia(int stt)
    {
        if (stt < 0 || stt >= n || node[stt] == nullptr) return "";
        return node[stt]->Tac_Gia;
    }
    string Danh_Sach_Dau_Sach::get_The_Loai(int stt)
    {
        if (stt < 0 || stt >= n || node[stt] == nullptr) return "";
        return node[stt]->The_Loai;
    }
    string Danh_Sach_Dau_Sach::get_So_Trang(int stt)
    {
        if (stt < 0 || stt >= n || node[stt] == nullptr) return "";
        return to_string(node[stt]->So_Trang);
    }
    string Danh_Sach_Dau_Sach::get_Nam_Xuat_Ban(int stt)
    {
        if (stt < 0 || stt >= n || node[stt] == nullptr) return "";
        return to_string(node[stt]->Nam_Xuat_Ban);
    }
    string Danh_Sach_Dau_Sach::get_soluong(int stt)
    {
        if (stt < 0 || stt >= n || node[stt] == nullptr) return "";
        return to_string(node[stt]->soluong);
    }
    string Danh_Sach_Dau_Sach::get_soluongmuon(int stt)
    {
        if (stt < 0 || stt >= n || node[stt] == nullptr) return "";
        return to_string(node[stt]->soluongmuon);
    }
    Danh_Muc_Sach* Danh_Sach_Dau_Sach::get_ptr_Danh_Muc_Sach(int stt)
    {
        if (stt < 0 || stt >= n || node[stt] == nullptr) return nullptr;
        return &node[stt]->dms;
    }
    // hàm find() trả về 1 con trỏ int và số lượng phần tử phía sau. nhưng vì nó là 1 mảng
    // nên xóa mảng này cần 1 hàm riêng và truyền vào hàm đó 
    void Danh_Sach_Dau_Sach::find(string timkiem, int*& p_int, int& n)
    {
        p_int = nullptr;
        n = 0;
        if (this->n == 0 || timkiem == "") return;

        int temp[MAX_DAUSACH];
        bool da_chon[MAX_DAUSACH] = {false};

        // 0. Nếu là Mã sách (cắt theo dấu '-' để lấy viết tắt tên và ISBN)
        size_t pos1 = timkiem.find('-');
        if (pos1 != string::npos)
        {
            size_t pos2 = timkiem.find('-', pos1 + 1);
            string viet_tat = timkiem.substr(0, pos1);
            string isbn_part = (pos2 != string::npos)
                            ? timkiem.substr(pos1 + 1, pos2 - pos1 - 1)
                            : timkiem.substr(pos1 + 1);

            for (int i = 0; i < this->n; i++)
            {
                if (node[i]->ISBN == isbn_part &&
                    node[i]->Ma_Sach_coban.find(viet_tat + "-") == 0 &&
                    !da_chon[i])
                {
                    da_chon[i] = true;
                    temp[n++] = i;
                }
            }
        }
        // 1. Tìm chính xác tên sách
        if (n == 0)
        {
            for (int i = 0; i < this->n; i++)
            {
                if (node[i]->Ten_Sach == timkiem && !da_chon[i])
                {
                    da_chon[i] = true;
                    temp[n++] = i;
                }
            }
        }
        // 2. Nếu không có -> tìm xấp xỉ gần giống tên sách
        if (n == 0)
        {
            for (int i = 0; i < this->n; i++)
            {
                if (node[i]->Ten_Sach.find(timkiem) != string::npos && !da_chon[i])
                {
                    da_chon[i] = true;
                    temp[n++] = i;
                }
            }
        }
        // 3. Nếu vẫn không có -> tìm sang ISBN rồi sang Thể loại (gom hết kết quả)
        if (n == 0)
        {
            for (int i = 0; i < this->n; i++)
            {
                if (node[i]->ISBN.find(timkiem) != string::npos && !da_chon[i])
                {
                    da_chon[i] = true;
                    temp[n++] = i;
                }
            }
            for (int i = 0; i < this->n; i++)
            {
                if (node[i]->The_Loai.find(timkiem) != string::npos && !da_chon[i])
                {
                    da_chon[i] = true;
                    temp[n++] = i;
                }
            }
        }
        if (n > 0)
        {
            p_int = new int[n];
            for (int i = 0; i < n; i++) p_int[i] = temp[i];
        }
    }    
    bool Danh_Sach_Dau_Sach::delete_Darray_find(int*& p_int)
    {
        if (p_int == nullptr) return false;

        delete[] p_int;
        p_int = nullptr;
        return true;
    }
    // void Danh_Sach_Dau_Sach::nhaplientuc()// cần sửa
    // {
    //     string ISBN, Ten_Sach, Tac_Gia, The_Loai;
    //     int So_Trang, Nam_Xuat_Ban;

    //     cout << "\n=== BẮT ĐẦU NHẬP SÁCH ===\n";
    //     while (true)
    //     {
    //         // Kiểm tra giới hạn mảng
    //         if (n >= MAX_DAUSACH) {
    //             cout << "Danh sach da day! Khong the nhap them.\n";
    //             break;
    //         }
    //         cout << "Nhap ISBN(nhap 0 de thoat): ";
    //         getline(cin>>ws, ISBN);//cin>>ws là loại bỏ khoảng trắng và \n 
    //         if (ISBN == "0") {
    //             break; // Thoát vòng lặp nếu người dùng nhập 0
    //         }
    //         cout << "Nhap ten sach: ";
    //         getline(cin, Ten_Sach);
    //         cout << "Nhap tac gia: ";
    //         getline(cin, Tac_Gia);
    //         cout << "Nhap the loai: ";
    //         getline(cin, The_Loai);
    //         cout << "Nhap so trang: ";
    //         cin >> So_Trang;
    //         cout << "Nhap nam xuat ban: ";
    //         cin >> Nam_Xuat_Ban;
    //         // Gọi hàm push đã có để lưu vào danh sách
    //         push(ISBN, Ten_Sach, Tac_Gia, The_Loai, So_Trang, Nam_Xuat_Ban);
    //         cout << "-> Da them thanh cong cuon sach: " << Ten_Sach << "\n\n";
    //     }

    //     // Tự động sắp xếp sau khi kết thúc nhập liệu
    //     if (n > 0) {
    //         sort();
    //         cout << "=> Da cap nhat va sap xep lai danh sach!\n";
    //     }
    // }

    // void Danh_Sach_Dau_Sach::inds()// cần sửa
    // {
    //     // cout<<the loai;
    //     for(Nodell* p=theloai.head;p!=nullptr;p=p->next)
    //     {
    //     for(int i=0;i<n;i++)
    //     {
    //         if(node[i]->The_Loai==p->data)
    //         {
    //             node[i]->in();
    //         }
    //     }
    //     }
    // }
    // void Danh_Sach_Dau_Sach::find(string Ten_Sach)// cần sửa
    // {
    //     int begin=0,end=n-1;
    //     bool found=false;
    //     while(begin<=end)
    //     {
    //         int giua=(begin+end)/2;
    //         if(node[giua]->Ten_Sach==Ten_Sach)
    //         {
    //             node[giua]->in();
    //             for(int i = 1; i <= 25; i++)
    //             {
    //                 if(giua - i >= 0 && node[giua - i]->Ten_Sach == Ten_Sach)
    //                     node[giua - i]->in();
    //                 if(giua + i < n && node[giua + i]->Ten_Sach == Ten_Sach)
    //                     node[giua + i]->in();
    //                 if(giua - i < 0 && giua + i >= n)
    //                     break;
    //             }
    //             found=true;
    //             break;
    //         }
    //         else if(node[giua]->Ten_Sach>Ten_Sach)
    //         {
    //             end=giua-1;
    //         }
    //         else
    //         {
    //             begin=giua+1;
    //         }
    //     }
    //     if(!found)
    //     {
    //         cout<<"khong timt hay cuon sach nao co ten: "<<Ten_Sach<<endl;
    //     }
    // }
//-----------------------------//