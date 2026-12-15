#pragma once
//----------Dau_Sach----------//
    Dau_Sach::Dau_Sach(string ISBN,string Ten_Sach,string Tac_Gia,
             string The_Loai, int So_Trang,int Nam_Xuat_Ban):
             ISBN(ISBN),Ten_Sach(Ten_Sach),Tac_Gia(Tac_Gia),
             The_Loai(The_Loai),So_Trang(So_Trang),Nam_Xuat_Ban(Nam_Xuat_Ban)
             {    Ma_Sach_coban=Ten_Sach+"__"+Tac_Gia+"__"+to_string(So_Trang)+"__"+to_string(Nam_Xuat_Ban);}
    void Dau_Sach::in()
    {
        cout << "ISBN: " << ISBN << " | "
     << "Ten sach: " << Ten_Sach << " | "
     << "Tac gia: " << Tac_Gia << " | "
     << "The loai: " << The_Loai << " | "
     << "So trang: " << So_Trang << " | "
     << "Nam XB: " << Nam_Xuat_Ban << endl;
    }
    //----------------------//
    // tương tác với danh mục sách.
	void Dau_Sach::danhapsoluongsach(int n,string vitri)
	{
		for(int i=soluong;i<n+soluong;i++)
		{
			dms.push(Ma_Sach_coban+"__"+to_string(i),CHO_MUON_DUOC,vitri);
		}
		soluong+=n;
	}
//-----------------------------//

//----------Danh_Sach_Dau_Sach----------//    
    Danh_Sach_Dau_Sach::~Danh_Sach_Dau_Sach()
    {
        for(int i=0;i<n;i++)
        {
            delete node[i];
        }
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
    void Danh_Sach_Dau_Sach::push(string ISBN,string Ten_Sach,string Tac_Gia,
             string The_Loai, int So_Trang,int Nam_Xuat_Ban)
             {
                theloai.push(The_Loai);
                node[n++]=new Dau_Sach(ISBN,Ten_Sach,Tac_Gia,The_Loai,So_Trang,Nam_Xuat_Ban);
             }
    void Danh_Sach_Dau_Sach::nhaplientuc()// cần sửa
    {
        string ISBN, Ten_Sach, Tac_Gia, The_Loai;
        int So_Trang, Nam_Xuat_Ban;

        cout << "\n=== BẮT ĐẦU NHẬP SÁCH ===\n";
        while (true)
        {
            // Kiểm tra giới hạn mảng
            if (n >= MAX_DAUSACH) {
                cout << "Danh sach da day! Khong the nhap them.\n";
                break;
            }
            cout << "Nhap ISBN(nhap 0 de thoat): ";
            getline(cin>>ws, ISBN);//cin>>ws là loại bỏ khoảng trắng và \n 
            if (ISBN == "0") {
                break; // Thoát vòng lặp nếu người dùng nhập 0
            }
            cout << "Nhap ten sach: ";
            getline(cin, Ten_Sach);
            cout << "Nhap tac gia: ";
            getline(cin, Tac_Gia);
            cout << "Nhap the loai: ";
            getline(cin, The_Loai);
            cout << "Nhap so trang: ";
            cin >> So_Trang;
            cout << "Nhap nam xuat ban: ";
            cin >> Nam_Xuat_Ban;
            // Gọi hàm push đã có để lưu vào danh sách
            push(ISBN, Ten_Sach, Tac_Gia, The_Loai, So_Trang, Nam_Xuat_Ban);
            cout << "-> Da them thanh cong cuon sach: " << Ten_Sach << "\n\n";
        }

        // Tự động sắp xếp sau khi kết thúc nhập liệu
        if (n > 0) {
            sort();
            cout << "=> Da cap nhat va sap xep lai danh sach!\n";
        }
    }

    void Danh_Sach_Dau_Sach::inds()// cần sửa
    {
        // cout<<the loai;
        for(Nodell* p=theloai.head;p!=nullptr;p=p->next)
        {
        for(int i=0;i<n;i++)
        {
            if(node[i]->The_Loai==p->data)
            {
                node[i]->in();
            }
        }
        }
    }
    void Danh_Sach_Dau_Sach::find(string Ten_Sach)// cần sửa
    {
        int begin=0,end=n-1;
        bool found=false;
        while(begin<=end)
        {
            int giua=(begin+end)/2;
            if(node[giua]->Ten_Sach==Ten_Sach)
            {
                node[giua]->in();
                for(int i = 1; i <= 25; i++)
                {
                    if(giua - i >= 0 && node[giua - i]->Ten_Sach == Ten_Sach)
                        node[giua - i]->in();
                    if(giua + i < n && node[giua + i]->Ten_Sach == Ten_Sach)
                        node[giua + i]->in();
                    if(giua - i < 0 && giua + i >= n)
                        break;
                }
                found=true;
                break;
            }
            else if(node[giua]->Ten_Sach>Ten_Sach)
            {
                end=giua-1;
            }
            else
            {
                begin=giua+1;
            }
        }
        if(!found)
        {
            cout<<"khong timt hay cuon sach nao co ten: "<<Ten_Sach<<endl;
        }
    }
//-----------------------------//