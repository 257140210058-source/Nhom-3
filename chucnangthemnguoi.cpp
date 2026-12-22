void chucNangThemNguoi(SanDauGia &san) {
    if (san.soNguoi >= MAX_NGUOI) {
        cout << "  [LOI] Da du so nguoi tham gia toi da." << endl;
        return;
    }
    cout << endl << "=== THEM NGUOI THAM GIA ===" << endl;
    string ten = nhapChuoi("Ho ten: ");
    ll hanMuc = nhapTien("Han muc dat gia: ", 1, TOI_DA / 2);
    bool vip = nhapSo("Loai (1. VIP - gap doi han muc, thong bao chi tiet / 0. Thuong): ", 0, 1) == 1;
    NguoiThamGia *ng = san.themNguoi(ten, hanMuc, vip);
    cout << "  [OK] Da them " << ng->layMa() << " - " << ng->layTen() << " (" << ng->loai() << ", han muc "
         << tien(ng->hanMuc()) << ")." << endl;
}
