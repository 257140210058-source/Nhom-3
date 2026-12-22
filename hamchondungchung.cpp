// loc: 0 = tat ca, 1 = dang dien ra, 2 = da ket thuc, 3 = phien ha gia dang dien ra
PhienDauGia *chonPhien(SanDauGia &san, string muc, int loc) {
    PhienDauGia *ds[MAX_PHIEN];
    int n = 0;
    for (int i = 0; i < san.soPhien; i++) {
        PhienDauGia *p = san.phien[i];
        bool ok = (loc == 0) || (loc == 1 && !p->kiemTraKetThuc()) || (loc == 2 && p->kiemTraKetThuc()) ||
                  (loc == 3 && !p->kiemTraKetThuc() && p->laHaGia());
        if (ok) ds[n++] = p;
    }
    if (n == 0) {
        cout << "  [LOI] Khong co phien nao phu hop de " << muc << "." << endl;
        return NULL;
    }
    cout << endl << "Danh sach phien:" << endl;
    for (int i = 0; i < n; i++)
        cout << "  " << i + 1 << ". [" << ds[i]->layMa() << "] " << ds[i]->tenLoai() << " | "
             << ds[i]->layTaiSan().ten << " | Gia: " << ds[i]->giaHienTaiStr() << " | " << ds[i]->trangThai() << endl;
    cout << "  0. Quay lai" << endl;
    int c = (int)nhapSo("Chon phien de " + muc + ": ", 0, n);
    if (c == 0) return NULL;
    return ds[c - 1];
}

NguoiThamGia *chonNguoi(SanDauGia &san) {
    if (san.soNguoi == 0) {
        cout << "  [LOI] Chua co nguoi tham gia nao. Hay them nguoi tham gia truoc (muc 8)." << endl;
        return NULL;
    }
    cout << endl << "Danh sach nguoi tham gia:" << endl;
    for (int i = 0; i < san.soNguoi; i++)
        cout << "  " << i + 1 << ". [" << san.nguoi[i]->layMa() << "] " << san.nguoi[i]->layTen() << " - "
             << san.nguoi[i]->loai() << " (han muc " << tien(san.nguoi[i]->hanMuc()) << ")" << endl;
    cout << "  0. Quay lai" << endl;
    int c = (int)nhapSo("Chon nguoi tham gia: ", 0, san.soNguoi);
    if (c == 0) return NULL;
    return san.nguoi[c - 1];
}
