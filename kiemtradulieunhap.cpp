// Doc ca dong bang getline, cat khoang trang 2 dau. Het du lieu thi thoat.
string docDong(string nhac) {
    cout << nhac;
    string s;
    if (!getline(cin, s)) {
        cout << endl << "Het du lieu nhap. Ket thuc chuong trinh." << endl;
        exit(0);
    }
    int a = 0, b = (int)s.size() - 1;
    while (a <= b && (s[a] == ' ' || s[a] == '\t' || s[a] == '\r')) a++;
    while (b >= a && (s[b] == ' ' || s[b] == '\t' || s[b] == '\r')) b--;
    if (a > b) return "";
    return s.substr(a, b - a + 1);
}

// Chuyen chuoi -> so: chi nhan toan chu so, toi da 15 chu so.
bool laSo(string s, ll &kq) {
    if (s.empty() || s.size() > 15) return false;
    kq = 0;
    for (int i = 0; i < (int)s.size(); i++) {
        if (s[i] < '0' || s[i] > '9') return false;
        kq = kq * 10 + (s[i] - '0');
    }
    return true;
}

ll nhapSo(string nhac, ll nn, ll ln) {
    while (true) {
        string s = docDong(nhac);
        ll v;
        if (s.empty()) cout << "  [!] Khong duoc de trong, vui long nhap lai." << endl;
        else if (!laSo(s, v)) cout << "  [!] \"" << s << "\" khong phai so hop le." << endl;
        else if (v < nn || v > ln) cout << "  [!] Vui long nhap trong khoang " << nn << " - " << ln << "." << endl;
        else return v;
    }
}

ll nhapTien(string nhac, ll nn, ll ln) {  // cho phep go 1.500.000 hoac 1500000
    while (true) {
        string goc = docDong(nhac), s = "";
        for (int i = 0; i < (int)goc.size(); i++)
            if (goc[i] != '.' && goc[i] != ',' && goc[i] != ' ') s += goc[i];
        ll v;
        if (goc.empty()) cout << "  [!] Khong duoc de trong, vui long nhap lai." << endl;
        else if (!laSo(s, v)) cout << "  [!] \"" << goc << "\" khong phai so tien hop le." << endl;
        else if (v < nn || v > ln)
            cout << "  [!] So tien phai trong khoang " << tien(nn) << " - " << tien(ln) << "." << endl;
        else return v;
    }
}

string nhapChuoi(string nhac) {
    while (true) {
        string s = docDong(nhac);
        if (s != "") return s;
        cout << "  [!] Khong duoc de trong, vui long nhap lai." << endl;
    }
}
