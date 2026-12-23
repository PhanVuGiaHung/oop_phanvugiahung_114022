#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

class PhuongTien {
protected:
    int maXe;
    int gioVao;
    int soGioDo;

    double tinhPhiChung(double donGia) const {
        double tong = 0.0;
        for (int i = 0; i < soGioDo; i++) {
            int gioHienTai = (gioVao + i) % 24;
            bool caoDiem = (gioHienTai >= 7 && gioHienTai <= 9) ||
                           (gioHienTai >= 17 && gioHienTai <= 19);
            if (caoDiem) {
                if (i < 2) {
                    tong += donGia * 1.3;
                } else {
                    tong += donGia;
                }
            } else {
                if (i < 2) {
                    tong += donGia * 0.95;
                } else {
                    tong += donGia * 0.9;
                }
            }
        }
        return tong;
    }

public:
    PhuongTien(int ma, int vao, int thoiGian)
        : maXe(ma), gioVao(vao), soGioDo(thoiGian) {}

    virtual ~PhuongTien() {
        cout << "  [Huy PhuongTien ma: " << maXe << "]\n";
    }

    int layMaXe() const { return maXe; }
    void datMaXe(int ma) { maXe = ma; }

    int layGioVao() const { return gioVao; }
    void datGioVao(int gio) { gioVao = gio; }

    int laySoGioDo() const { return soGioDo; }
    void datSoGioDo(int soGio) { soGioDo = soGio; }

    virtual double tinhPhi() const = 0;
    virtual void hienThi() const = 0;
    virtual string layLoaiXe() const = 0;
};

class OTo final : public PhuongTien {
private:
    int soChoNgoi;

public:
    OTo(int ma, int vao, int thoiGian, int cho)
        : PhuongTien(ma, vao, thoiGian), soChoNgoi(cho) {}

    ~OTo() override {
        cout << "  [Huy O to ma: " << maXe << "]\n";
    }

    int laySoChoNgoi() const { return soChoNgoi; }
    void datSoChoNgoi(int cho) { soChoNgoi = cho; }

    double tinhPhi() const override {
        return tinhPhiChung(6.0);
    }

    void hienThi() const override {
        cout << "  [O to] Ma: " << maXe
             << " | Gio vao: " << gioVao << "h"
             << " | So gio do: " << soGioDo << "h"
             << " | So cho: " << soChoNgoi
             << " | Phi: $" << fixed << setprecision(2) << tinhPhi() << "\n";
    }

    string layLoaiXe() const override {
        return "Car";
    }
};

class XeMay final : public PhuongTien {
private:
    int dungTichXiLanh;

public:
    XeMay(int ma, int vao, int thoiGian, int dungTich)
        : PhuongTien(ma, vao, thoiGian), dungTichXiLanh(dungTich) {}

    ~XeMay() override {
        cout << "  [Huy Xe may ma: " << maXe << "]\n";
    }

    int layDungTichXiLanh() const { return dungTichXiLanh; }
    void datDungTichXiLanh(int dungTich) { dungTichXiLanh = dungTich; }

    double tinhPhi() const override {
        return tinhPhiChung(4.0);
    }

    void hienThi() const override {
        cout << "  [Xe may] Ma: " << maXe
             << " | Gio vao: " << gioVao << "h"
             << " | So gio do: " << soGioDo << "h"
             << " | Dung tich: " << dungTichXiLanh << "cc"
             << " | Phi: $" << fixed << setprecision(2) << tinhPhi() << "\n";
    }

    string layLoaiXe() const override {
        return "Motorcycle";
    }
};

class XeDap final : public PhuongTien {
private:
    bool laXeDien;

public:
    XeDap(int ma, int vao, int thoiGian, bool dien)
        : PhuongTien(ma, vao, thoiGian), laXeDien(dien) {}

    ~XeDap() override {
        cout << "  [Huy Xe dap ma: " << maXe << "]\n";
    }

    bool layLaXeDien() const { return laXeDien; }
    void datLaXeDien(bool dien) { laXeDien = dien; }

    double tinhPhi() const override {
        return tinhPhiChung(2.0);
    }

    void hienThi() const override {
        cout << "  [Xe dap] Ma: " << maXe
             << " | Gio vao: " << gioVao << "h"
             << " | So gio do: " << soGioDo << "h"
             << " | Loai: " << (laXeDien ? "Xe dap dien" : "Xe dap thuong")
             << " | Phi: $" << fixed << setprecision(2) << tinhPhi() << "\n";
    }

    string layLoaiXe() const override {
        return "Bicycle";
    }
};

class BaiDoXe {
private:
    int maBai;
    char kichThuoc;
    int sucChua;
    int soXeHienTai;
    PhuongTien** danhSachXe;

    void moRongMang() {
        int sucChuaMoi = sucChua * 2;
        PhuongTien** mangMoi = new PhuongTien*[sucChuaMoi];
        for (int i = 0; i < soXeHienTai; i++) {
            mangMoi[i] = danhSachXe[i];
        }
        for (int i = soXeHienTai; i < sucChuaMoi; i++) {
            mangMoi[i] = nullptr;
        }
        delete[] danhSachXe;
        danhSachXe = mangMoi;
        sucChua = sucChuaMoi;
    }

public:
    BaiDoXe(int ma, char co, int sc)
        : maBai(ma), kichThuoc(co), sucChua(sc), soXeHienTai(0) {
        danhSachXe = new PhuongTien*[sucChua];
        for (int i = 0; i < sucChua; i++) {
            danhSachXe[i] = nullptr;
        }
    }

    BaiDoXe(const BaiDoXe&) = delete;
    BaiDoXe& operator=(const BaiDoXe&) = delete;

    ~BaiDoXe() {
        for (int i = 0; i < soXeHienTai; i++) {
            delete danhSachXe[i];
        }
        delete[] danhSachXe;
    }

    int layMaBai() const { return maBai; }
    char layKichThuoc() const { return kichThuoc; }
    int laySucChua() const { return sucChua; }
    int laySoXeHienTai() const { return soXeHienTai; }

    PhuongTien* layXeTai(int viTri) const {
        if (viTri < 0 || viTri >= soXeHienTai) {
            return nullptr;
        }
        return danhSachXe[viTri];
    }

    bool coMaXe(int ma) const {
        for (int i = 0; i < soXeHienTai; i++) {
            if (danhSachXe[i]->layMaXe() == ma) {
                return true;
            }
        }
        return false;
    }

    bool themXe(PhuongTien* xe) {
        if (xe == nullptr || coMaXe(xe->layMaXe())) {
            return false;
        }
        if (soXeHienTai >= sucChua) {
            moRongMang();
        }
        danhSachXe[soXeHienTai] = xe;
        soXeHienTai++;
        return true;
    }

    bool xoaXe(int ma) {
        for (int i = 0; i < soXeHienTai; i++) {
            if (danhSachXe[i]->layMaXe() == ma) {
                delete danhSachXe[i];
                for (int j = i; j < soXeHienTai - 1; j++) {
                    danhSachXe[j] = danhSachXe[j + 1];
                }
                soXeHienTai--;
                danhSachXe[soXeHienTai] = nullptr;
                return true;
            }
        }
        return false;
    }

    double tinhTongPhi() const {
        double tong = 0.0;
        for (int i = 0; i < soXeHienTai; i++) {
            tong += danhSachXe[i]->tinhPhi();
        }
        return tong;
    }

    void hienThiThongTinBai() const {
        cout << "Bai do ma: " << maBai
             << " | Kich thuoc: " << kichThuoc
             << " | So xe: " << soXeHienTai << "/" << sucChua
             << " | Tong phi: $" << fixed << setprecision(2) << tinhTongPhi() << "\n";
        if (soXeHienTai == 0) {
            cout << "  (Bai dang trong)\n";
            return;
        }
        for (int i = 0; i < soXeHienTai; i++) {
            danhSachXe[i]->hienThi();
        }
    }
};

class HeThongQuanLy {
private:
    BaiDoXe** danhSachBai;
    int sucChuaBai;
    int soBaiHienTai;

    void moRongDanhSachBai() {
        int sucChuaMoi = sucChuaBai * 2;
        BaiDoXe** mangMoi = new BaiDoXe*[sucChuaMoi];
        for (int i = 0; i < soBaiHienTai; i++) {
            mangMoi[i] = danhSachBai[i];
        }
        for (int i = soBaiHienTai; i < sucChuaMoi; i++) {
            mangMoi[i] = nullptr;
        }
        delete[] danhSachBai;
        danhSachBai = mangMoi;
        sucChuaBai = sucChuaMoi;
    }

    int timViTriBai(int ma) const {
        for (int i = 0; i < soBaiHienTai; i++) {
            if (danhSachBai[i]->layMaBai() == ma) {
                return i;
            }
        }
        return -1;
    }

    static int laySucChuaMacDinh(char co) {
        if (co == 'S') return 5;
        if (co == 'M') return 10;
        return 20;
    }

public:
    HeThongQuanLy() : sucChuaBai(5), soBaiHienTai(0) {
        danhSachBai = new BaiDoXe*[sucChuaBai];
        for (int i = 0; i < sucChuaBai; i++) {
            danhSachBai[i] = nullptr;
        }
    }

    HeThongQuanLy(const HeThongQuanLy&) = delete;
    HeThongQuanLy& operator=(const HeThongQuanLy&) = delete;

    ~HeThongQuanLy() {
        for (int i = 0; i < soBaiHienTai; i++) {
            delete danhSachBai[i];
        }
        delete[] danhSachBai;
    }

    void taoBaiMoi() {
        int ma;
        char co;
        cout << "Nhap ma bai do: ";
        cin >> ma;
        if (timViTriBai(ma) != -1) {
            cout << "Ma bai do da ton tai!\n";
            return;
        }
        cout << "Nhap kich thuoc (S/M/L): ";
        cin >> co;
        if (co >= 'a' && co <= 'z') {
            co = static_cast<char>(co - 'a' + 'A');
        }
        if (co != 'S' && co != 'M' && co != 'L') {
            cout << "Kich thuoc khong hop le!\n";
            return;
        }
        if (soBaiHienTai >= sucChuaBai) {
            moRongDanhSachBai();
        }
        danhSachBai[soBaiHienTai] = new BaiDoXe(ma, co, laySucChuaMacDinh(co));
        soBaiHienTai++;
        cout << "Tao bai do thanh cong!\n";
    }

    void themXeVaoBai() {
        if (soBaiHienTai == 0) {
            cout << "Chua co bai do nao!\n";
            return;
        }
        int maBaiTim;
        cout << "Nhap ma bai do: ";
        cin >> maBaiTim;
        int viTri = timViTriBai(maBaiTim);
        if (viTri == -1) {
            cout << "Khong tim thay bai do!\n";
            return;
        }

        int loaiChon;
        cout << "Chon loai xe (1. O to, 2. Xe may, 3. Xe dap): ";
        cin >> loaiChon;
        if (loaiChon < 1 || loaiChon > 3) {
            cout << "Loai xe khong hop le!\n";
            return;
        }

        int ma, vao, thoiLuong;
        cout << "Nhap ma xe: ";
        cin >> ma;
        if (danhSachBai[viTri]->coMaXe(ma)) {
            cout << "Ma xe da co trong bai nay!\n";
            return;
        }
        cout << "Nhap gio vao (0-23): ";
        cin >> vao;
        if (vao < 0 || vao > 23) {
            cout << "Gio vao khong hop le!\n";
            return;
        }
        cout << "Nhap so gio do (1-23): ";
        cin >> thoiLuong;
        if (thoiLuong < 1 || thoiLuong > 23) {
            cout << "So gio do khong hop le!\n";
            return;
        }

        PhuongTien* xeMoi = nullptr;
        if (loaiChon == 1) {
            int soCho;
            cout << "Nhap so cho ngoi: ";
            cin >> soCho;
            if (soCho <= 0) {
                cout << "So cho ngoi khong hop le!\n";
                return;
            }
            xeMoi = new OTo(ma, vao, thoiLuong, soCho);
        } else if (loaiChon == 2) {
            int dungTich;
            cout << "Nhap dung tich xi lanh (cc): ";
            cin >> dungTich;
            if (dungTich <= 0) {
                cout << "Dung tich khong hop le!\n";
                return;
            }
            xeMoi = new XeMay(ma, vao, thoiLuong, dungTich);
        } else {
            int nhapDien;
            cout << "Xe dap dien? (1: Co, 0: Khong): ";
            cin >> nhapDien;
            if (nhapDien != 0 && nhapDien != 1) {
                cout << "Lua chon khong hop le!\n";
                return;
            }
            xeMoi = new XeDap(ma, vao, thoiLuong, nhapDien == 1);
        }

        if (!danhSachBai[viTri]->themXe(xeMoi)) {
            delete xeMoi;
            cout << "Them xe that bai!\n";
            return;
        }
        cout << "Them xe thanh cong!\n";
    }

    void xoaBaiDo() {
        int ma;
        cout << "Nhap ma bai do can xoa: ";
        cin >> ma;
        int viTri = timViTriBai(ma);
        if (viTri == -1) {
            cout << "Khong tim thay bai do!\n";
            return;
        }
        delete danhSachBai[viTri];
        for (int i = viTri; i < soBaiHienTai - 1; i++) {
            danhSachBai[i] = danhSachBai[i + 1];
        }
        soBaiHienTai--;
        danhSachBai[soBaiHienTai] = nullptr;
        cout << "Da xoa bai do!\n";
    }

    void layXeRaKhoiBai() {
        int maBaiTim, maXeTim;
        cout << "Nhap ma bai do: ";
        cin >> maBaiTim;
        int viTri = timViTriBai(maBaiTim);
        if (viTri == -1) {
            cout << "Khong tim thay bai do!\n";
            return;
        }
        cout << "Nhap ma xe can lay ra: ";
        cin >> maXeTim;
        if (danhSachBai[viTri]->xoaXe(maXeTim)) {
            cout << "Da lay xe ra khoi bai!\n";
        } else {
            cout << "Khong tim thay xe trong bai!\n";
        }
    }

    void hienThiTatCaBai() const {
        if (soBaiHienTai == 0) {
            cout << "Chua co bai do nao!\n";
            return;
        }
        for (int i = 0; i < soBaiHienTai; i++) {
            danhSachBai[i]->hienThiThongTinBai();
            cout << "\n";
        }
    }

    void hienThiXeTheoBai() const {
        int ma;
        cout << "Nhap ma bai do: ";
        cin >> ma;
        int viTri = timViTriBai(ma);
        if (viTri == -1) {
            cout << "Khong tim thay bai do!\n";
            return;
        }
        danhSachBai[viTri]->hienThiThongTinBai();
    }

    void lietKeXeTheoLoai() const {
        int loaiChon;
        cout << "Chon loai xe (1. O to, 2. Xe may, 3. Xe dap): ";
        cin >> loaiChon;
        string loaiCanTim;
        if (loaiChon == 1) loaiCanTim = "Car";
        else if (loaiChon == 2) loaiCanTim = "Motorcycle";
        else if (loaiChon == 3) loaiCanTim = "Bicycle";
        else {
            cout << "Lua chon khong hop le!\n";
            return;
        }

        bool coXe = false;
        for (int i = 0; i < soBaiHienTai; i++) {
            for (int j = 0; j < danhSachBai[i]->laySoXeHienTai(); j++) {
                PhuongTien* xe = danhSachBai[i]->layXeTai(j);
                if (xe->layLoaiXe() == loaiCanTim) {
                    cout << "[Bai " << danhSachBai[i]->layMaBai() << "] ";
                    xe->hienThi();
                    coXe = true;
                }
            }
        }
        if (!coXe) {
            cout << "Khong co xe thuoc loai nay!\n";
        }
    }

    void tomTatPhiTrungBinh() const {
        double tongOTo = 0, tongXeMay = 0, tongXeDap = 0;
        int demOTo = 0, demXeMay = 0, demXeDap = 0;

        for (int i = 0; i < soBaiHienTai; i++) {
            for (int j = 0; j < danhSachBai[i]->laySoXeHienTai(); j++) {
                PhuongTien* xe = danhSachBai[i]->layXeTai(j);
                string loai = xe->layLoaiXe();
                double phi = xe->tinhPhi();
                if (loai == "Car") {
                    tongOTo += phi;
                    demOTo++;
                } else if (loai == "Motorcycle") {
                    tongXeMay += phi;
                    demXeMay++;
                } else if (loai == "Bicycle") {
                    tongXeDap += phi;
                    demXeDap++;
                }
            }
        }

        int demTatCa = demOTo + demXeMay + demXeDap;
        if (demTatCa == 0) {
            cout << "Chua co xe nao trong he thong!\n";
            return;
        }

        cout << fixed << setprecision(2);
        cout << "Phi trung binh O to (" << demOTo << " xe): $"
             << (demOTo > 0 ? tongOTo / demOTo : 0.0) << "\n";
        cout << "Phi trung binh Xe may (" << demXeMay << " xe): $"
             << (demXeMay > 0 ? tongXeMay / demXeMay : 0.0) << "\n";
        cout << "Phi trung binh Xe dap (" << demXeDap << " xe): $"
             << (demXeDap > 0 ? tongXeDap / demXeDap : 0.0) << "\n";
        cout << "Phi trung binh toan he thong (" << demTatCa << " xe): $"
             << (tongOTo + tongXeMay + tongXeDap) / demTatCa << "\n";
    }

    void chayChuongTrinh() {
        int chon;
        do {
            cout << "\n===== QUAN LY BAI DO XE (BAI 04) =====\n";
            cout << "1. Tao bai do xe moi\n";
            cout << "2. Them xe vao bai do\n";
            cout << "3. Xoa mot bai do xe\n";
            cout << "4. Lay xe ra khoi bai do\n";
            cout << "5. Hien thi danh sach tat ca bai do xe\n";
            cout << "6. Hien thi danh sach xe theo bai cu the\n";
            cout << "7. Liet ke xe theo loai phuong tien\n";
            cout << "8. Tom tat phi do xe trung binh\n";
            cout << "9. Thoat chuong trinh\n";
            cout << "Chon chuc nang: ";
            cin >> chon;

            switch (chon) {
                case 1: taoBaiMoi(); break;
                case 2: themXeVaoBai(); break;
                case 3: xoaBaiDo(); break;
                case 4: layXeRaKhoiBai(); break;
                case 5: hienThiTatCaBai(); break;
                case 6: hienThiXeTheoBai(); break;
                case 7: lietKeXeTheoLoai(); break;
                case 8: tomTatPhiTrungBinh(); break;
                case 9: cout << "Dang don dep bo nho va thoat...\n"; break;
                default: cout << "Lua chon khong hop le!\n"; break;
            }
        } while (chon != 9);
    }
};

int main() {
    HeThongQuanLy heThong;
    heThong.chayChuongTrinh();
    return 0;
}
