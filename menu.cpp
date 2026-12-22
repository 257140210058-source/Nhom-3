void chucNangTao(SanDauGia &san) {
    if (san.soPhien >= MAX_PHIEN) {
        cout << "  [LOI] Da du so phien toi da." << endl;
        return;
    }
    cout << endl << "=== TAO PHIEN DAU GIA ===" << endl;
    cout << "  1. Dau gia tang dan" << endl;
    cout << "  2. Dau gia niem yet (co gia mua ngay)" << endl;
    cout << "  3. Dau gia kin" << endl;
    cout << "  4. Dau gia ha gia" << endl;
    cout << "  0. Quay lai" << endl;
    int loai = (int)nhapSo("Chon hinh thuc: ", 0, 4);
    if (loai == 0) return;

    string ten = nhapChuoi("Ten tai san: ");
    ll kd = nhapTien("Gia khoi diem: ", 2, TOI_DA - 1);
    ll buoc = 0, x = 0;
    if (loai == 1) {
        buoc = nhapTien("Buoc gia toi thieu: ", 1, TOI_DA);
        while (true) {
            x = nhapTien("Gia tran (0 = khong gioi han): ", 0, TOI_DA);
            if (x == 0 || x > kd) break;
            cout << "  [!] Gia tran phai bang 0 hoac lon hon gia khoi diem." << endl;
        }
    } else if (loai == 2) {
        buoc = nhapTien("Buoc gia toi thieu: ", 1, TOI_DA);
        x = nhapTien("Gia mua ngay (lon hon gia khoi diem): ", kd + 1, TOI_DA);
    } else if (loai == 3) {
        while (true) {
            x = nhapTien("Gia tran (0 = khong gioi han): ", 0, TOI_DA);
            if (x == 0 || x >= kd) break;
            cout << "  [!] Gia tran phai bang 0 hoac khong nho hon gia khoi diem." << endl;
        }
    } else {
        x = nhapTien("Gia san (nho hon gia khoi diem): ", 1, kd - 1);
        buoc = nhapTien("Buoc ha gia moi lan: ", 1, kd - x);
    }

    TaiSan ts(san.maTaiSanMoi(), ten, kd);
    PhienDauGia *p = san.themPhien(PhienFactory::tao(loai, san.maPhienMoi(), ts, buoc, x));
    cout << "  [OK] Da tao phien " << p->layMa() << " - " << p->tenLoai() << " cho \"" << ten << "\"." << endl;
    cout << "       Luat gia: " << p->moTaLuat() << endl;
}

void chucNangDangKy(SanDauGia &san) {
    cout << endl << "=== DANG KY THEO DOI PHIEN ===" << endl;
    PhienDauGia *p = chonPhien(san, "theo doi", 1);
    if (p == NULL) return;
    NguoiThamGia *ng = chonNguoi(san);
    if (ng == NULL) return;
    string loi = p->dangKy(ng);
    if (loi != "") cout << "  [LOI] " << loi << endl;
    else cout << "  [OK] " << ng->layTen() << " da theo doi phien " << p->layMa() << "." << endl;
}

void chucNangDatGia(SanDauGia &san) {
    cout << endl << "=== DAT GIA ===" << endl;
    PhienDauGia *p = chonPhien(san, "dat gia", 0);  // cho chon ca phien da dong de bao loi ro rang
    if (p == NULL) return;
    if (p->kiemTraKetThuc()) {
        cout << "  [LOI] Phien " << p->layMa() << " da ket thuc, khong the dat gia nua." << endl;
        return;
    }
    NguoiThamGia *ng = chonNguoi(san);
    if (ng == NULL) return;

    cout << endl << "Tai san      : " << p->layTaiSan().ten << endl;
    cout << "Luat gia     : " << p->moTaLuat() << endl;
    cout << "Gia hien tai : " << p->giaHienTaiStr() << endl;
    if (p->laHaGia()) {  // phien ha gia: chi can xac nhan mua o gia hien tai
        cout << "Ban co muon mua voi gia " << tien(p->giaHienTai()) << "?" << endl;
        if (nhapSo("  1. Chap nhan   0. Quay lai: ", 0, 1) == 0) return;
        p->datGia(ng, p->giaHienTai());
        return;
    }
    cout << "Muc hop le toi thieu: " << tien(p->giaToiThieu()) << " | Han muc cua " << ng->layTen() << ": "
         << tien(ng->hanMuc()) << endl;
    ll gia = nhapTien("Nhap gia dat: ", 1, TOI_DA);
    p->datGia(ng, gia);  // da hinh: moi loai phien xu ly rieng
}

void chucNangDong(SanDauGia &san) {
    cout << endl << "=== DONG PHIEN ===" << endl;
    PhienDauGia *p = chonPhien(san, "dong", 1);
    if (p == NULL) return;
    if (nhapSo("Xac nhan dong phien " + p->layMa() + "? (1. Co / 0. Khong): ", 0, 1) == 0) return;
    string loi = p->dong();
    if (loi != "") cout << "  [LOI] " << loi << endl;
    else cout << "  Co the xem bien ban o muc 6." << endl;
}

void chucNangXem(SanDauGia &san) {
    PhienDauGia *p = chonPhien(san, "xem dien bien gia", 0);
    if (p != NULL) p->inDienBien();
}

void chucNangBienBan(SanDauGia &san) {
    cout << endl << "=== BIEN BAN KET QUA ===" << endl;
    PhienDauGia *p = chonPhien(san, "lap bien ban", 2);
    if (p == NULL) return;
    cout << endl;
    p->bienBan(cout);
    if (nhapSo("Luu bien ban ra file? (1. Co / 0. Khong): ", 0, 1) == 1) {
        string tenFile = "BienBan_" + p->layMa() + ".txt";
        ofstream f(tenFile.c_str());
        if (!f) {
            cout << "  [LOI] Khong ghi duoc file " << tenFile << "." << endl;
            return;
        }
        p->bienBan(f);
        f.close();
        cout << "  [OK] Da luu " << tenFile << endl;
    }
}
