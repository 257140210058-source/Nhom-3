# Nhom-3 A3 
#include <iostream>
#include <string>
#include <fstream>
#include <ctime>
#include <cstdlib>
using namespace std;
typedef long long ll;

const ll TOI_DA = 1000000000000LL;
const int MAX_PHIEN = 100;
const int MAX_NGUOI = 100;
const int MAX_LUOT = 100;
const int MAX_THEODOI = 100;
const int MAX_HOPTHU = 100;
const int MAX_NHATKY = 300;

// ===================== HAM TIEN ICH =====================
string tien(ll x) {
    string s = to_string(x), kq;
    for (int i = 0; i < (int)s.size(); i++) {
        if (i > 0 && (s.size() - i) % 3 == 0) kq += '.';
        kq += s[i];
    }
    return kq + " VND";
}

string thoiGian() {
    time_t t = time(nullptr);
    char buf[32];
    strftime(buf, sizeof(buf), "%d/%m/%Y %H:%M:%S", localtime(&t));
    return buf;
}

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

struct TaiSan {
    string ma, ten;
    ll giaKhoiDiem;
    TaiSan(string m, string t, ll g) {
        ma = m;
        ten = t;
        giaKhoiDiem = g;
    }
};

// ===================== OBSERVER: NguoiThamGia =====================
class NguoiThamGia {
protected:
    string ma, ten;
    string hopThu[MAX_HOPTHU];
    int soTB;

public:
    NguoiThamGia(string m, string t) {
        ma = m;
        ten = t;
        soTB = 0;
    }
    virtual ~NguoiThamGia() {}
    string layMa() { return ma; }
    string layTen() { return ten; }
    int laySoTB() { return soTB; }
    string layTB(int i) { return hopThu[i]; }
    void luuThongBao(string s) {
        if (soTB < MAX_HOPTHU) hopThu[soTB++] = s;
    }

    virtual void capNhat(string maPhien, string tb, string giaHT) = 0;  // Observer.update
    virtual ll hanMuc() = 0;
    virtual string loai() = 0;
};

class NguoiMua : public NguoiThamGia {
protected:
    ll hanMucCoBan;

public:
    NguoiMua(string m, string t, ll hm) : NguoiThamGia(m, t) { hanMucCoBan = hm; }
    void capNhat(string maPhien, string tb, string giaHT) {
        luuThongBao("[" + thoiGian() + "][" + maPhien + "] " + tb);
        cout << "    -> Thong bao toi " << ten << ": " << tb << endl;
    }
    ll hanMuc() { return hanMucCoBan; }
    string loai() { return "Nguoi mua"; }
};

class NguoiMuaVIP : public NguoiMua {
public:
    NguoiMuaVIP(string m, string t, ll hm) : NguoiMua(m, t, hm) {}
    void capNhat(string maPhien, string tb, string giaHT) {  // VIP nhan thong bao chi tiet hon
        string nd = tb + " | Gia hien tai: " + giaHT;
        luuThongBao("[VIP][" + thoiGian() + "][" + maPhien + "] " + nd);
        cout << "    -> [VIP] Thong bao uu tien toi " << ten << ": " << nd << endl;
    }
    ll hanMuc() { return hanMucCoBan * 2; }  // VIP gap doi han muc
    string loai() { return "Nguoi mua VIP"; }
};

// ===================== STRATEGY: LuatGia =====================
class LuatGia {
public:
    ll buocGia;  // buoc tang toi thieu (hoac buoc ha gia)
    ll gioiHan;  // gia tran (tang dan, kin) hoac gia san (ha gia); 0 = khong gioi han
    LuatGia(ll b, ll g) {
        buocGia = b;
        gioiHan = g;
    }
    virtual ~LuatGia() {}
    virtual ll giaToiThieu(ll giaCaoNhat, bool coGia, ll giaKhoiDiem) = 0;
    // tra ve "" neu hop le, nguoc lai tra ve thong diep loi
    virtual string kiemTra(ll gia, ll giaCaoNhat, bool coGia, ll giaKhoiDiem) = 0;
    virtual string moTa() = 0;
};

class LuatTangDan : public LuatGia {
public:
    LuatTangDan(ll b, ll tran) : LuatGia(b, tran) {}
    ll giaToiThieu(ll giaCaoNhat, bool coGia, ll giaKhoiDiem) {
        if (coGia) return giaCaoNhat + buocGia;
        return giaKhoiDiem;
    }
    string kiemTra(ll gia, ll giaCaoNhat, bool coGia, ll giaKhoiDiem) {
        ll san = giaToiThieu(giaCaoNhat, coGia, giaKhoiDiem);
        if (gia < san) return "Gia qua thap, muc toi thieu hien tai la " + tien(san) + ".";
        if (gioiHan > 0 && gia > gioiHan) return "Gia vuot gia tran " + tien(gioiHan) + " cua phien.";
        return "";
    }
    string moTa() {
        string tran = gioiHan > 0 ? tien(gioiHan) : "khong gioi han";
        return "Tang dan, buoc gia toi thieu " + tien(buocGia) + ", gia tran " + tran;
    }
};

class LuatGiaKin : public LuatGia {
public:
    LuatGiaKin(ll tran) : LuatGia(0, tran) {}
    ll giaToiThieu(ll giaCaoNhat, bool coGia, ll giaKhoiDiem) { return giaKhoiDiem; }
    string kiemTra(ll gia, ll giaCaoNhat, bool coGia, ll giaKhoiDiem) {
        if (gia < giaKhoiDiem) return "Gia kin phai tu gia khoi diem " + tien(giaKhoiDiem) + " tro len.";
        if (gioiHan > 0 && gia > gioiHan) return "Gia kin vuot gia tran " + tien(gioiHan) + " cua phien.";
        return "";
    }
    string moTa() {
        string tran = gioiHan > 0 ? tien(gioiHan) : "khong gioi han";
        return "Gia kin, moi nguoi nop 1 lan, gia tran " + tran;
    }
};

class LuatHaGia : public LuatGia {
public:
    LuatHaGia(ll b, ll san) : LuatGia(b, san) {}
    ll giaToiThieu(ll giaCaoNhat, bool coGia, ll giaKhoiDiem) { return giaKhoiDiem; }
    string kiemTra(ll gia, ll giaCaoNhat, bool coGia, ll giaKhoiDiem) { return ""; }
    string moTa() {
        return "Ha gia, moi lan ha " + tien(buocGia) + ", gia san " + tien(gioiHan) +
               "; nguoi dau tien chap nhan gia se thang";
    }
};

// ===================== CAC PHIEN DAU GIA =====================
// ===================== SUBJECT: PhienDauGia =====================
struct LuotDat {
    int stt;
    NguoiThamGia *ng;
    ll gia;
    string tg;
};
int demLuot = 0;  // danh so toan cuc de biet ai dat truoc

class PhienDauGia {
protected:
    string ma;
    TaiSan taiSan;
    LuatGia *luat;
    NguoiThamGia *theoDoi[MAX_THEODOI];
    int soTheoDoi;
    LuotDat lichSu[MAX_LUOT];
    int soLuot;
    string nhatKy[MAX_NHATKY];
    int soNhatKy;
    bool daDong;
    string lyDoDong, thoiDiemDong;

    void ghi(string s) {
        if (soNhatKy < MAX_NHATKY) nhatKy[soNhatKy++] = "[" + thoiGian() + "] " + s;
    }

    void thongBao(string tb, NguoiThamGia *boQua) {  // Subject.notify
        for (int i = 0; i < soTheoDoi; i++)
            if (theoDoi[i] != boQua) theoDoi[i]->capNhat(ma, tb, giaHienTaiStr());
    }

    // tra ve "" neu hop le, nguoc lai tra ve thong diep loi
    string kiemTraChung(NguoiThamGia *ng, ll gia) {
        if (kiemTraKetThuc()) return "Phien " + ma + " da ket thuc, khong the dat gia nua.";
        if (soLuot >= MAX_LUOT) return "Phien da du so luot dat gia toi da.";
        if (gia > ng->hanMuc())
            return "Gia " + tien(gia) + " vuot han muc cua " + ng->layTen() + " (" + tien(ng->hanMuc()) + ").";
        return "";
    }

    void ghiLuot(NguoiThamGia *ng, ll gia) {
        demLuot++;
        lichSu[soLuot].stt = demLuot;
        lichSu[soLuot].ng = ng;
        lichSu[soLuot].gia = gia;
        lichSu[soLuot].tg = thoiGian();
        soLuot++;
        if (!dangTheoDoi(ng) && soTheoDoi < MAX_THEODOI) theoDoi[soTheoDoi++] = ng;  // dat gia -> tu dong theo doi
    }

    void ketThuc(string lyDo) {
        daDong = true;
        lyDoDong = lyDo;
        thoiDiemDong = thoiGian();
        int w = nguoiThang();
        string kq = "Khong co nguoi thang.";
        if (w >= 0) kq = "Nguoi thang: " + lichSu[w].ng->layTen() + " voi gia " + tien(lichSu[w].gia) + ".";
        ghi("Phien ket thuc (" + lyDo + "). " + kq);
        cout << "  [OK] Phien " << ma << " da ket thuc. " << kq << endl;
        thongBao("Phien da ket thuc (" + lyDo + "). " + kq, NULL);
    }

public:
    PhienDauGia(string m, TaiSan ts, LuatGia *l) : taiSan(ts) {
        ma = m;
        luat = l;
        soTheoDoi = 0;
        soLuot = 0;
        soNhatKy = 0;
        daDong = false;
        ghi("Mo phien, gia khoi diem " + tien(ts.giaKhoiDiem) + ".");
    }
    virtual ~PhienDauGia() { delete luat; }

    // ----- ham ao (da hinh) -----
    virtual string tenLoai() = 0;
    virtual void datGia(NguoiThamGia *ng, ll gia) = 0;
    virtual bool kiemTraKetThuc() { return daDong; }
    virtual string giaHienTaiStr() {
        if (coGia()) return tien(giaCaoNhat());
        return tien(taiSan.giaKhoiDiem) + " (khoi diem)";
    }
    virtual ll giaHienTai() {
        if (coGia()) return giaCaoNhat();
        return taiSan.giaKhoiDiem;
    }
    virtual bool anGia() { return false; }  // phien kin an gia khi chua dong
    virtual bool laHaGia() { return false; }
    virtual void haGia() { cout << "  [LOI] Day khong phai phien ha gia." << endl; }

    // ----- ham lay thong tin -----
    string layMa() { return ma; }
    TaiSan layTaiSan() { return taiSan; }
    string moTaLuat() { return luat->moTa(); }
    ll giaToiThieu() { return luat->giaToiThieu(giaCaoNhat(), coGia(), taiSan.giaKhoiDiem); }
    bool coGia() { return soLuot > 0; }

    ll giaCaoNhat() {
        ll m = 0;
        for (int i = 0; i < soLuot; i++)
            if (lichSu[i].gia > m) m = lichSu[i].gia;
        return m;
    }

    bool dangTheoDoi(NguoiThamGia *ng) {
        for (int i = 0; i < soTheoDoi; i++)
            if (theoDoi[i] == ng) return true;
        return false;
    }

    // Dong gia: dung '>' nghiem ngat nen luot dat TRUOC duoc giu -> nguoi dat truoc thang.
    int nguoiThang() {
        int w = -1;
        for (int i = 0; i < soLuot; i++)
            if (w < 0 || lichSu[i].gia > lichSu[w].gia) w = i;
        return w;
    }

    string trangThai() {
        if (kiemTraKetThuc()) return "Da ket thuc";
        return "Dang dien ra";
    }

    // ----- thao tac chung (tra ve "" neu thanh cong, nguoc lai la thong diep loi) -----
    string dangKy(NguoiThamGia *ng) {  // Subject.attach
        if (kiemTraKetThuc()) return "Phien " + ma + " da ket thuc, khong the dang ky theo doi.";
        if (dangTheoDoi(ng)) return ng->layTen() + " da theo doi phien " + ma + " roi.";
        if (soTheoDoi >= MAX_THEODOI) return "Phien da du so nguoi theo doi toi da.";
        theoDoi[soTheoDoi++] = ng;
        ghi(ng->layTen() + " dang ky theo doi.");
        return "";
    }

    string dong() {
        if (kiemTraKetThuc()) return "Phien " + ma + " da ket thuc truoc do.";
        ketThuc("nguoi dieu hanh dong phien");
        return "";
    }

    void inDienBien() {
        cout << endl << "=== DIEN BIEN PHIEN " << ma << " ===" << endl;
        cout << "Hinh thuc : " << tenLoai() << endl;
        cout << "Tai san   : " << taiSan.ma << " - " << taiSan.ten << " (khoi diem " << tien(taiSan.giaKhoiDiem) << ")" << endl;
        cout << "Luat gia  : " << luat->moTa() << endl;
        cout << "Trang thai: " << trangThai() << " | Gia hien tai: " << giaHienTaiStr() << endl;
        cout << "Theo doi  : " << soTheoDoi << " nguoi";
        if (soTheoDoi > 0) {
            cout << " (";
            for (int i = 0; i < soTheoDoi; i++) {
                if (i > 0) cout << ", ";
                cout << theoDoi[i]->layTen();
            }
            cout << ")";
        }
        cout << endl << "-- Cac luot dat gia --" << endl;
        if (soLuot == 0) cout << "  (chua co luot nao)" << endl;
        for (int i = 0; i < soLuot; i++) {
            cout << "  #" << lichSu[i].stt << " | " << lichSu[i].tg << " | " << lichSu[i].ng->layTen() << " | ";
            if (anGia()) cout << "*** (gia kin)" << endl;
            else cout << tien(lichSu[i].gia) << endl;
        }
        cout << "-- Nhat ky phien --" << endl;
        for (int i = 0; i < soNhatKy; i++) cout << "  " << nhatKy[i] << endl;
    }

    void bienBan(ostream &os) {  // os = cout (man hinh) hoac file
        string vach(62, '='), gach(62, '-');
        os << vach << endl << "     BIEN BAN KET QUA PHIEN DAU GIA " << ma << endl << vach << endl;
        os << "Hinh thuc        : " << tenLoai() << endl;
        os << "Tai san          : " << taiSan.ma << " - " << taiSan.ten << endl;
        os << "Gia khoi diem    : " << tien(taiSan.giaKhoiDiem) << endl;
        os << "Luat gia         : " << luat->moTa() << endl;
        os << "Thoi diem dong   : " << thoiDiemDong << endl;
        os << "Ly do ket thuc   : " << lyDoDong << endl;
        os << "So luot dat gia  : " << soLuot << endl;
        os << "So nguoi theo doi: " << soTheoDoi << endl << gach << endl << "KET QUA" << endl;
        int w = nguoiThang();
        if (w >= 0) {
            os << "  Nguoi thang : " << lichSu[w].ng->layTen() << " (" << lichSu[w].ng->layMa() << ")" << endl;
            os << "  Gia trung   : " << tien(lichSu[w].gia) << endl;
            os << "  Luot dat    : #" << lichSu[w].stt << " luc " << lichSu[w].tg << endl;
            int dongGia = 0;
            for (int i = 0; i < soLuot; i++)
                if (i != w && lichSu[i].gia == lichSu[w].gia) dongGia++;
            if (dongGia > 0)
                os << "  Luu y       : co " << dongGia << " luot khac dong gia, nguoi dat truoc duoc uu tien." << endl;
        } else {
            os << "  Khong co nguoi thang - tai san chua duoc ban." << endl;
        }
        os << gach << endl << "CHI TIET CAC LUOT DAT GIA" << endl;
        if (soLuot == 0) os << "  (khong co luot nao)" << endl;
        for (int i = 0; i < soLuot; i++) {
            os << "  #" << lichSu[i].stt << " | " << lichSu[i].tg << " | " << lichSu[i].ng->layTen() << " | "
               << tien(lichSu[i].gia);
            if (i == w) os << "   <-- THANG";
            os << endl;
        }
        os << vach << endl << "Bien ban lap luc: " << thoiGian() << endl;
    }
};

class DauGiaTang : public PhienDauGia {
public:
    DauGiaTang(string m, TaiSan ts, LuatGia *l) : PhienDauGia(m, ts, l) {}
    string tenLoai() override { return "Dau gia tang dan"; }

    void datGia(NguoiThamGia *ng, ll gia) override {
        string loi = kiemTraChung(ng, gia);
        int w = nguoiThang();  // nguoi dang dan truoc luot nay
        if (loi == "" && w >= 0 && lichSu[w].ng == ng)
            loi = ng->layTen() + " dang la nguoi tra gia cao nhat, khong can tu vuot gia minh.";
        if (loi == "") loi = luat->kiemTra(gia, giaCaoNhat(), coGia(), taiSan.giaKhoiDiem);
        if (loi != "") {
            cout << "  [LOI] " << loi << endl;
            return;
        }
        string tb = ng->layTen() + " vua tra " + tien(gia) + " cho \"" + taiSan.ten + "\"";
        if (w >= 0) tb += " (vuot gia " + tien(lichSu[w].gia) + " cua " + lichSu[w].ng->layTen() + ")";
        ghiLuot(ng, gia);
        ghi(ng->layTen() + " tra " + tien(gia) + ".");
        cout << "  [OK] " << ng->layTen() << " dat gia " << tien(gia) << " thanh cong." << endl;
        thongBao(tb + ".", ng);
    }
};

class DauGiaNiemYet : public DauGiaTang {
protected:
    ll giaMuaNgay;  // 0 = khong co gia mua ngay

public:
    DauGiaNiemYet(string m, TaiSan ts, LuatGia *l, ll gmn) : DauGiaTang(m, ts, l) { giaMuaNgay = gmn; }
    string tenLoai() override { return "Dau gia niem yet (co gia mua ngay)"; }

    void datGia(NguoiThamGia *ng, ll gia) override {
        if (giaMuaNgay > 0 && gia >= giaMuaNgay) {  // mua ngay -> ket thuc phien
            string loi = kiemTraChung(ng, giaMuaNgay);
            if (loi != "") {
                cout << "  [LOI] " << loi << endl;
                return;
            }
            ghiLuot(ng, giaMuaNgay);
            ghi(ng->layTen() + " MUA NGAY voi gia " + tien(giaMuaNgay) + ".");
            cout << "  [OK] " << ng->layTen() << " da MUA NGAY voi gia " << tien(giaMuaNgay) << "." << endl;
            ketThuc("co nguoi mua ngay");
            return;
        }
        DauGiaTang::datGia(ng, gia);  // con lai xu ly nhu dau gia tang dan
    }
};

class DauGiaKin : public DauGiaNiemYet {
public:
    DauGiaKin(string m, TaiSan ts, LuatGia *l) : DauGiaNiemYet(m, ts, l, 0) {}  // phien kin khong co gia mua ngay
    string tenLoai() override { return "Dau gia kin"; }

    void datGia(NguoiThamGia *ng, ll gia) override {
        string loi = kiemTraChung(ng, gia);
        for (int i = 0; i < soLuot && loi == ""; i++) {
            if (lichSu[i].ng == ng) {
                loi = ng->layTen() + " da nop gia kin cho phien nay, moi nguoi chi nop mot lan.";
            }
        }
        // Chi kiem tra hop le so voi gia khoi diem, khong so voi gia cao nhat de tranh lo thong tin
        if (loi == "") loi = luat->kiemTra(gia, 0, false, taiSan.giaKhoiDiem);

        if (loi != "") {
            cout << "  [LOI] " << loi << endl;
            return;
        }
        ghiLuot(ng, gia);
        ghi(ng->layTen() + " da nop mot gia kin.");  // khong ghi so tien
        cout << "  [OK] Da nop gia kin cua " << ng->layTen() << ". Gia se duoc cong bo khi dong phien." << endl;
        thongBao("Co them mot gia kin duoc nop (hien co " + to_string(soLuot) + " gia).", ng);
    }

    bool kiemTraKetThuc() override { return daDong; }
    bool anGia() override { return !daDong; }
    string giaHienTaiStr() override {
        if (daDong) return tien(giaCaoNhat());
        return "(kin - " + to_string(soLuot) + " gia da nop)";
    }
};

class DauGiaHaGia : public PhienDauGia {
private:
    ll giaHT;

public:
    DauGiaHaGia(string m, TaiSan ts, LuatGia *l) : PhienDauGia(m, ts, l) { giaHT = ts.giaKhoiDiem; }
    string tenLoai() override { return "Dau gia ha gia"; }
    string giaHienTaiStr() override { return tien(giaHT); }
    ll giaHienTai() { return giaHT; }
    bool laHaGia() override { return true; }

    // Dat gia = chap nhan mua o gia hien tai; nguoi dau tien chap nhan se thang.
    void datGia(NguoiThamGia *ng, ll /*gia*/) override {
        string loi = kiemTraChung(ng, giaHT);
        if (loi != "") {
            cout << "  [LOI] " << loi << endl;
            return;
        }
        ghiLuot(ng, giaHT);
        ghi(ng->layTen() + " chap nhan mua voi gia " + tien(giaHT) + ".");
        cout << "  [OK] " << ng->layTen() << " chap nhan mua voi gia " << tien(giaHT) << "." << endl;
        ketThuc("co nguoi chap nhan gia " + tien(giaHT));
    }

    void haGia() {
        if (kiemTraKetThuc()) {
            cout << "  [LOI] Phien " << ma << " da ket thuc, khong the ha gia." << endl;
            return;
        }
        // Neu da o muc gia san ma van goi ha gia -> dong phien
        if (giaHT <= luat->gioiHan) {
            ghi("Khong the ha them vi gia da cham muc san " + tien(luat->gioiHan) + ".");
            ketThuc("gia da cham san ma khong co nguoi mua");
            return;
        }

        ll cu = giaHT;
        ll moi = giaHT - luat->buocGia;
        if (moi < luat->gioiHan) moi = luat->gioiHan;  // Cho phep ha cham dung gia san mot lan cuoi

        giaHT = moi;
        ghi("Ha gia tu " + tien(cu) + " xuong " + tien(moi) + ".");
        cout << "  [OK] Gia phien " << ma << " da ha xuong " << tien(moi) << "." << endl;
        thongBao("Gia \"" + taiSan.ten + "\" vua ha tu " + tien(cu) + " xuong " + tien(moi) + ".", nullptr);
    }
};

// ===================== FACTORY =====================
class PhienFactory {
public:
    // loai: 1 tang dan, 2 niem yet, 3 kin, 4 ha gia
    // x = gia tran (loai 1, 3) / gia mua ngay (loai 2) / gia san (loai 4)
    static PhienDauGia *tao(int loai, string ma, TaiSan ts, ll buoc, ll x) {
        if (loai == 1) return new DauGiaTang(ma, ts, new LuatTangDan(buoc, x));
        if (loai == 2) return new DauGiaNiemYet(ma, ts, new LuatTangDan(buoc, x), x);
        if (loai == 3) return new DauGiaKin(ma, ts, new LuatGiaKin(x));
        if (loai == 4) return new DauGiaHaGia(ma, ts, new LuatHaGia(buoc, x));
        return NULL;
    }
};

// ===================== SAN DAU GIA =====================
class SanDauGia {
private:
    int demTaiSan;

    string taoMa(string dau, int so) {  // vd: P001, TS001, NM001
        string s = to_string(so);
        while (s.size() < 3) s = "0" + s;
        return dau + s;
    }

public:
    PhienDauGia *phien[MAX_PHIEN];
    NguoiThamGia *nguoi[MAX_NGUOI];
    int soPhien, soNguoi;

    SanDauGia() {
        demTaiSan = 0;
        soPhien = 0;
        soNguoi = 0;
    }
    ~SanDauGia() {
        for (int i = 0; i < soPhien; i++) delete phien[i];
        for (int i = 0; i < soNguoi; i++) delete nguoi[i];
    }

    string maPhienMoi() { return taoMa("P", soPhien + 1); }
    string maTaiSanMoi() { return taoMa("TS", ++demTaiSan); }

    PhienDauGia *themPhien(PhienDauGia *p) {  // noi goi phai kiem tra soPhien < MAX_PHIEN
        phien[soPhien++] = p;
        return p;
    }

    NguoiThamGia *themNguoi(string ten, ll hanMuc, bool vip) {  // noi goi phai kiem tra soNguoi < MAX_NGUOI
        string ma = taoMa("NM", soNguoi + 1);
        if (vip) nguoi[soNguoi] = new NguoiMuaVIP(ma, ten, hanMuc);
        else nguoi[soNguoi] = new NguoiMua(ma, ten, hanMuc);
        return nguoi[soNguoi++];
    }
};

// ===================== DU LIEU MAU =====================
void duLieuMau(SanDauGia &san) {
    NguoiThamGia *an = san.themNguoi("Nguyen Van An", 50000000, false);
    NguoiThamGia *binh = san.themNguoi("Tran Thi Binh", 30000000, false);
    NguoiThamGia *chi = san.themNguoi("Le Minh Chi", 40000000, true);  // VIP -> han muc 80 trieu

    TaiSan t1(san.maTaiSanMoi(), "Dong ho co Thuy Si", 5000000);
    PhienDauGia *p1 = san.themPhien(PhienFactory::tao(1, san.maPhienMoi(), t1, 500000, 0));

    TaiSan t2(san.maTaiSanMoi(), "Tranh son dau phong canh", 10000000);
    PhienDauGia *p2 = san.themPhien(PhienFactory::tao(2, san.maPhienMoi(), t2, 1000000, 25000000));

    TaiSan t3(san.maTaiSanMoi(), "Xe dap the thao", 8000000);
    san.themPhien(PhienFactory::tao(3, san.maPhienMoi(), t3, 0, 0));

    TaiSan t4(san.maTaiSanMoi(), "Lo dien thoai cu", 20000000);
    san.themPhien(PhienFactory::tao(4, san.maPhienMoi(), t4, 2000000, 10000000));

    p1->dangKy(an);
    p1->dangKy(binh);
    p1->dangKy(chi);
    p2->dangKy(chi);
}

// ===================== HAM CHON =====================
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

// ===================== CHUC NANG =====================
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
    ll buoc = 0, x = 0;  // x: gia tran (1,3) | gia mua ngay (2) | gia san (4)

    if (loai == 1) {
        while (true) {
            x = nhapTien("Gia tran (0 = khong gioi han): ", 0, TOI_DA);
            if (x == 0 || x > kd) break;
            cout << "  [!] Gia tran phai bang 0 hoac lon hon gia khoi diem." << endl;
        }
        buoc = nhapTien("Buoc gia toi thieu: ", 1, x == 0 ? TOI_DA : x - kd);
    } else if (loai == 2) {
        x = nhapTien("Gia mua ngay (lon hon gia khoi diem): ", kd + 1, TOI_DA);
        buoc = nhapTien("Buoc gia toi thieu: ", 1, x - kd);
    } else if (loai == 3) {
        while (true) {
            x = nhapTien("Gia tran (0 = khong gioi han): ", 0, TOI_DA);
            if (x == 0 || x >= kd) break;
            cout << "  [!] Gia tran phai bang 0 hoac khong nho hon gia khoi diem." << endl;
        }
    } else if (loai == 4) {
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

void chucNangHaGia(SanDauGia &san) {
    cout << endl << "=== HA GIA (PHIEN HA GIA) ===" << endl;
    PhienDauGia *p = chonPhien(san, "ha gia", 3);
    if (p != NULL) p->haGia();
}

void chucNangThemNguoi(SanDauGia &san) {
    if (san.soNguoi >= MAX_NGUOI) {
        cout << "  [LOI] Da du so nguoi tham gia toi da." << endl;
        return;
    }
    cout << endl << "=== THEM NGUOI THAM GIA ===" << endl;
    string ten = nhapChuoi("Ho ten: ");
    ll hanMuc = nhapTien("Han muc dat gia: ", 1, TOI_DA / 2);
    bool vip = nhapSo("Loai (1. VIP - gap doi han muc / 0. Thuong): ", 0, 1) == 1;
    NguoiThamGia *ng = san.themNguoi(ten, hanMuc, vip);
    cout << "  [OK] Da them " << ng->layMa() << " - " << ng->layTen() << " (" << ng->loai() << ", han muc "
         << tien(ng->hanMuc()) << ")." << endl;
}

void chucNangHopThu(SanDauGia &san) {
    cout << endl << "=== HOP THU THONG BAO ===" << endl;
    NguoiThamGia *ng = chonNguoi(san);
    if (ng == NULL) return;
    cout << endl << "Hop thu cua " << ng->layTen() << ":" << endl;
    if (ng->laySoTB() == 0) cout << "  (trong)" << endl;
    for (int i = 0; i < ng->laySoTB(); i++) cout << "  " << ng->layTB(i) << endl;
}

// ===================== MENU & MAIN =====================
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

