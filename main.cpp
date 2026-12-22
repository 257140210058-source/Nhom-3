void hienMenu() {
    cout << endl << "================ SAN DAU GIA TRUC TUYEN ================" << endl;
    cout << "  1. Tao phien dau gia" << endl;
    cout << "  2. Dang ky theo doi phien" << endl;
    cout << "  3. Dat gia" << endl;
    cout << "  4. Dong phien" << endl;
    cout << "  5. Xem dien bien gia" << endl;
    cout << "  6. Bien ban ket qua" << endl;
    cout << "  7. Ha gia (danh cho phien ha gia)" << endl;
    cout << "  8. Them nguoi tham gia" << endl;
    cout << "  9. Xem hop thu thong bao" << endl;
    cout << "  0. Thoat" << endl;
    cout << "========================================================" << endl;
}

int main() {
    SanDauGia san;
    duLieuMau(san);
    cout << "Da nap du lieu mau: 3 nguoi tham gia, 4 phien (moi loai mot phien)." << endl;

    int chon;
    do {
        hienMenu();
        chon = (int)nhapSo("Chon chuc nang: ", 0, 9);
        switch (chon) {
            case 1: chucNangTao(san); break;
            case 2: chucNangDangKy(san); break;
            case 3: chucNangDatGia(san); break;
            case 4: chucNangDong(san); break;
            case 5: chucNangXem(san); break;
            case 6: chucNangBienBan(san); break;
            case 7: chucNangHaGia(san); break;
            case 8: chucNangThemNguoi(san); break;
            case 9: chucNangHopThu(san); break;
            case 0: cout << "Tam biet!" << endl; break;
        }
    } while (chon != 0);
    return 0;
}
