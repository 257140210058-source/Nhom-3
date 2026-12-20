#pragma once
#include <string>
#include <vector>
#include <memory>

// khai bao truoc de tranh vong lap include
class NguoiThamGia;
class LuatGia;

// cau truc thong tin tai san dau gia (struct trong C++ co the dung truc tiep)
struct TaiSan {
    std::string ma_tai_san;
    std::string ten_tai_san;
    std::string mo_ta;
};

// cau truc luu mot luot dat gia de xu ly dong gia ("ai dat truoc thang")
struct LuotDatGia {
    std::string ma_nguoi_mua;
    std::string ten_nguoi_mua;
    double so_tien;
    int thu_tu_dat; // so nho hon la dat truoc -> thang khi dong gia
};

// trang thai cua phien dau gia
enum class TrangThaiPhien {
    dang_mo,
    da_dong
};

// lop co so truu tuong (co chua ham ao thuan tuy = 0)
class PhienDauGia {
protected:
    // chi lop nay va cac lop con moi truy cap duoc (tinh ke thua & dong goi)
    std::string ma_phien;
    TaiSan tai_san;
    double gia_khoi_diem;
    double gia_hien_tai;
    std::string nguoi_thang_hien_tai;
    TrangThaiPhien trang_thai;
    int dem_luot_dat;

    std::vector<LuotDatGia> lich_su_gia;
    std::vector<NguoiThamGia*> danh_sach_theo_doi; // con tro toi lop co so (Observer)
    std::unique_ptr<LuatGia> luat_gia;             // con tro quan ly chien luoc gia (Strategy)

    // ham dung chung cho cac lop con kiem tra nghiep vu
    void kiem_tra_phien_con_mo() const;
    bool kiem_tra_dong_gia(double so_tien) const;

public:
    // 1. Ham tao (Constructor) co tham so va Ham huy (Destructor) ao
    PhienDauGia(const std::string& ma_phien,
                const TaiSan& tai_san,
                double gia_khoi_diem,
                std::unique_ptr<LuatGia> luat_gia);
    virtual ~PhienDauGia() = default;

    // 2. Cac phuong thuc thong bao nguoi theo doi (Observer)
    void dang_ky_theo_doi(NguoiThamGia* nguoi);
    void huy_theo_doi(NguoiThamGia* nguoi);
    void thong_bao(const std::string& noi_dung);

    // 3. Ham ao thuan tuy (= 0) -> bat buoc lop con phai viet lai (Tinh da hinh)
    virtual bool dat_gia(NguoiThamGia* nguoi_mua, double so_tien) = 0;
    virtual bool kiem_tra_ket_thuc() const = 0;
    virtual std::string lay_loai_phien() const = 0;

    // 4. Ham ao thuong (lop con co the ghi de hoac dung mac dinh)
    virtual void dong_phien();
    virtual void xem_dien_bien_gia() const;
    virtual void in_bien_ban() const;

    // 5. Cac ham get (inline, const) de lay du lieu ma khong sua doi tuong
    std::string lay_ma_phien() const { return ma_phien; }
    double lay_gia_hien_tai() const { return gia_hien_tai; }
    double lay_gia_khoi_diem() const { return gia_khoi_diem; }
    std::string lay_nguoi_thang_hien_tai() const { return nguoi_thang_hien_tai; }
    TrangThaiPhien lay_trang_thai() const { return trang_thai; }
    bool da_dong() const { return trang_thai == TrangThaiPhien::da_dong; }
    const TaiSan& lay_tai_san() const { return tai_san; }
    const std::vector<LuotDatGia>& lay_lich_su_gia() const { return lich_su_gia; }

    // doi luat gia luc dang chay (Strategy)
    void doi_luat_gia(std::unique_ptr<LuatGia> luat_moi);
};
