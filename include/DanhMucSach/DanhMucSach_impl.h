#pragma once
    Danh_Muc_Sach::~Danh_Muc_Sach(){nodedms*p=head; 
        if(head==nullptr) return;
        while(true)
    {
        nodedms* del=p;
        p=p->next;
        delete del;
        if(p==nullptr) break;
    }
    }   
    nodedms* Danh_Muc_Sach::find(string Ma_Sach)
    {
        for(nodedms* p=head;p!=nullptr;p=p->next)
        if(Ma_Sach==p->Ma_Sach) return p;
        return nullptr;
    }
    void    Danh_Muc_Sach:: push(string Ma_Sach,TrangThai tt,string vitri)
    {
        if(head==nullptr)
        {
            head=new nodedms(Ma_Sach,tt,vitri);
            soluong_detienkhiluu++;    
            return;
        }
        if(find(Ma_Sach)!= nullptr) return;
        nodedms*p=new nodedms(Ma_Sach,tt,vitri);
        p->next=head;
        head=p;
        soluong_detienkhiluu++;
    }
    bool    Danh_Muc_Sach:: change_trangthai(nodedms *ndms,TrangThai tt)
    {
    	if(ndms==nullptr) return false;
        ndms->trangthai=tt;
        return true;
    } 
    bool    Danh_Muc_Sach:: change_vitri(nodedms* ndms,string vitri)
    {
    	if(ndms==nullptr) return false;
        ndms->vitri=vitri;
        return true;
    }
    // int Danh_Muc_Sach::get_soluong_detienkhiluu() : lấy số lượng sách đã được lưu trong .h vì ngắn quá.