#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <iomanip>
#include <limits>
#include <utility>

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
        : maXe(ma), gioVao(0), soGioDo(1) {
        datGioVao(vao);
        datSoGioDo(thoiGian);
    }

    virtual ~PhuongTien() = default;

    int layMaXe() const { return maXe; }
    void datMaXe(int ma) { maXe = ma; }

    int layGioVao() const { return gioVao; }
    void datGioVao(int gio) {
        if (gio < 0 || gio > 23) {
            throw invalid_argument("Gio vao bai khong hop le!");
        }
        gioVao = gio;
    }

    int laySoGioDo() const { return soGioDo; }
    void datSoGioDo(int soGio) {
        if (soGio < 1 || soGio > 23) {
            throw invalid_argument("So gio do khong hop le!");
        }
        soGioDo = soGio;
    }

    virtual double tinhPhi() const = 0;
    virtual void hienThi() const = 0;
    virtual string layLoaiXe() const = 0;
    virtual string dinhDangTep() const = 0;
};

class OTo final : public PhuongTien {
private:
    int soChoNgoi;

public:
    OTo(int ma, int vao, int thoiGian, int cho)
        : PhuongTien(ma, vao, thoiGian), soChoNgoi(cho) {}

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

    string dinhDangTep() const override {
        return "CAR " + to_string(maXe) + " " + to_string(gioVao) + " " +
               to_string(soGioDo) + " " + to_string(soChoNgoi);
    }
};

class XeMay final : public PhuongTien {
private:
    int dungTichXiLanh;

public:
    XeMay(int ma, int vao, int thoiGian, int dungTich)
        : PhuongTien(ma, vao, thoiGian), dungTichXiLanh(dungTich) {}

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

    string dinhDangTep() const override {
        return "MOTORCYCLE " + to_string(maXe) + " " + to_string(gioVao) + " " +
               to_string(soGioDo) + " " + to_string(dungTichXiLanh);
    }
};

class XeDap final : public PhuongTien {
private:
    bool laXeDien;

public:
    XeDap(int ma, int vao, int thoiGian, bool dien)
        : PhuongTien(ma, vao, thoiGian), laXeDien(dien) {}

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

    string dinhDangTep() const override {
        return "BICYCLE " + to_string(maXe) + " " + to_string(gioVao) + " " +
               to_string(soGioDo) + " " + (laXeDien ? "1" : "0");
    }
};

class BaiDoXe {
private:
    int maBai;
    char kichThuoc;
    int sucChua;
    vector<unique_ptr<PhuongTien>> danhSachXe;

    static int laySucChuaMacDinh(char co) {
        if (co == 'S') return 5;
        if (co == 'M') return 10;
        return 20;
    }

public:
    BaiDoXe(int ma, char co)
        : maBai(ma), kichThuoc(co), sucChua(laySucChuaMacDinh(co)) {}

    int layMaBai() const { return maBai; }
    char layKichThuoc() const { return kichThuoc; }
    int laySucChua() const { return sucChua; }

    const vector<unique_ptr<PhuongTien>>& layDanhSachXe() const {
        return danhSachXe;
    }

    bool coMaXe(int ma) const {
        for (const auto& xe : danhSachXe) {
            if (xe->layMaXe() == ma) {
                return true;
            }
        }
        return false;
    }

    bool themXe(unique_ptr<PhuongTien> xe) {
        if (!xe) {
            return false;
        }
        if (static_cast<int>(danhSachXe.size()) >= sucChua || coMaXe(xe->layMaXe())) {
            return false;
        }
        danhSachXe.push_back(move(xe));
        return true;
    }

    bool xoaXe(int ma) {
        for (int i = 0; i < static_cast<int>(danhSachXe.size()); i++) {
            if (danhSachXe[i]->layMaXe() == ma) {
                danhSachXe.erase(danhSachXe.begin() + i);
                return true;
            }
        }
        return false;
    }

    double tinhTongPhi() const {
        double tong = 0.0;
        for (const auto& xe : danhSachXe) {
            tong += xe->tinhPhi();
        }
        return tong;
    }

    void hienThiThongTinBai() const {
        cout << "Bai do ma: " << maBai
             << " | Kich thuoc: " << kichThuoc
             << " | So xe: " << danhSachXe.size() << "/" << sucChua
             << " | Tong phi: $" << fixed << setprecision(2) << tinhTongPhi() << "\n";
        if (danhSachXe.empty()) {
            cout << "  (Bai dang trong)\n";
            return;
        }
        for (const auto& xe : danhSachXe) {
            xe->hienThi();
        }
    }
};

class HeThongQuanLy {
private:
    vector<BaiDoXe> danhSachBai;
    const string tenTepMacDinh = "ParkingLotInfo.txt";

    int nhapSoNguyen(const string& loiNhac) {
        cout << loiNhac;
        int giaTri;
        if (!(cin >> giaTri)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            throw invalid_argument("Du lieu nhap vao phai la so nguyen!");
        }
        return giaTri;
    }

    char nhapKichThuoc(const string& loiNhac) {
        cout << loiNhac;
        char co;
        if (!(cin >> co)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            throw invalid_argument("Kich thuoc bai do khong hop le!");
        }
        if (co >= 'a' && co <= 'z') {
            co = static_cast<char>(co - 'a' + 'A');
        }
        if (co != 'S' && co != 'M' && co != 'L') {
            throw invalid_argument("Kich thuoc bai chi nhan S, M hoac L!");
        }
        return co;
    }

    int timViTriBai(int ma) const {
        for (int i = 0; i < static_cast<int>(danhSachBai.size()); i++) {
            if (danhSachBai[i].layMaBai() == ma) {
                return i;
            }
        }
        return -1;
    }

public:
    void docTuTep(const string& tenTep) {
        ifstream tepDoc(tenTep);
        if (!tepDoc.is_open()) {
            throw runtime_error("Khong the mo tep " + tenTep + "!");
        }

        vector<BaiDoXe> duLieuTam;
        string dong;
        while (getline(tepDoc, dong)) {
            stringstream luong(dong);
            string tuKhoa;
            if (!(luong >> tuKhoa)) {
                continue;
            }

            if (tuKhoa == "PARKING_LOT") {
                int ma;
                char co;
                if (!(luong >> ma >> co)) {
                    throw runtime_error("Dinh dang dong PARKING_LOT khong hop le!");
                }
                string duThua;
                if (luong >> duThua) {
                    throw runtime_error("Thua du lieu o dong PARKING_LOT!");
                }
                if (co >= 'a' && co <= 'z') {
                    co = static_cast<char>(co - 'a' + 'A');
                }
                if (co != 'S' && co != 'M' && co != 'L') {
                    throw runtime_error("Kich thuoc bai trong tep khong hop le!");
                }
                for (const auto& bai : duLieuTam) {
                    if (bai.layMaBai() == ma) {
                        throw runtime_error("Trung ma bai do trong tep!");
                    }
                }
                duLieuTam.emplace_back(ma, co);
            } else if (tuKhoa == "CAR" || tuKhoa == "MOTORCYCLE" || tuKhoa == "BICYCLE") {
                if (duLieuTam.empty()) {
                    throw runtime_error("Dong phuong tien xuat hien truoc PARKING_LOT!");
                }
                int ma, vao, thoiLuong, thuocTinh;
                if (!(luong >> ma >> vao >> thoiLuong >> thuocTinh)) {
                    throw runtime_error("Dinh dang dong phuong tien khong hop le!");
                }
                string duThua;
                if (luong >> duThua) {
                    throw runtime_error("Thua du lieu o dong phuong tien!");
                }
                if (vao < 0 || vao > 23) {
                    throw runtime_error("Gio vao bai trong tep khong hop le!");
                }
                if (thoiLuong < 1 || thoiLuong > 23) {
                    throw runtime_error("So gio do trong tep khong hop le!");
                }

                unique_ptr<PhuongTien> xeMoi;
                if (tuKhoa == "CAR") {
                    if (thuocTinh <= 0) {
                        throw runtime_error("So cho ngoi trong tep khong hop le!");
                    }
                    xeMoi = make_unique<OTo>(ma, vao, thoiLuong, thuocTinh);
                } else if (tuKhoa == "MOTORCYCLE") {
                    if (thuocTinh <= 0) {
                        throw runtime_error("Dung tich xi lanh trong tep khong hop le!");
                    }
                    xeMoi = make_unique<XeMay>(ma, vao, thoiLuong, thuocTinh);
                } else {
                    if (thuocTinh != 0 && thuocTinh != 1) {
                        throw runtime_error("Loai xe dap trong tep khong hop le!");
                    }
                    xeMoi = make_unique<XeDap>(ma, vao, thoiLuong, thuocTinh == 1);
                }

                if (!duLieuTam.back().themXe(move(xeMoi))) {
                    throw runtime_error("Khong the them xe tu tep (bai day hoac trung ma xe)!");
                }
            } else {
                throw runtime_error("Tu khoa khong hop le trong tep: " + tuKhoa);
            }
        }

        danhSachBai = move(duLieuTam);
    }

    void luuRaTep(const string& tenTep) const {
        ofstream tepGhi(tenTep);
        if (!tepGhi.is_open()) {
            throw runtime_error("Khong the mo tep " + tenTep + " de ghi!");
        }

        for (const auto& bai : danhSachBai) {
            tepGhi << "PARKING_LOT " << bai.layMaBai() << " " << bai.layKichThuoc() << "\n";
            for (const auto& xe : bai.layDanhSachXe()) {
                tepGhi << xe->dinhDangTep() << "\n";
            }
        }
    }

    void taoBaiMoi() {
        int ma = nhapSoNguyen("Nhap ma bai do: ");
        if (timViTriBai(ma) != -1) {
            throw invalid_argument("Ma bai do da ton tai!");
        }
        char co = nhapKichThuoc("Nhap kich thuoc (S/M/L): ");
        danhSachBai.emplace_back(ma, co);
        cout << "Tao bai do thanh cong!\n";
    }

    void themXeVaoBai() {
        if (danhSachBai.empty()) {
            cout << "Chua co bai do nao!\n";
            return;
        }
        int maBaiTim = nhapSoNguyen("Nhap ma bai do: ");
        int viTri = timViTriBai(maBaiTim);
        if (viTri == -1) {
            throw invalid_argument("Khong tim thay bai do!");
        }

        int loaiChon = nhapSoNguyen("Chon loai xe (1. O to, 2. Xe may, 3. Xe dap): ");
        if (loaiChon < 1 || loaiChon > 3) {
            throw invalid_argument("Loai xe khong hop le!");
        }

        int ma = nhapSoNguyen("Nhap ma xe: ");
        if (danhSachBai[viTri].coMaXe(ma)) {
            throw invalid_argument("Ma xe da co trong bai nay!");
        }
        int vao = nhapSoNguyen("Nhap gio vao (0-23): ");
        if (vao < 0 || vao > 23) {
            throw invalid_argument("Gio vao bai khong hop le!");
        }
        int thoiLuong = nhapSoNguyen("Nhap so gio do (1-23): ");
        if (thoiLuong < 1 || thoiLuong > 23) {
            throw invalid_argument("So gio do khong hop le!");
        }

        unique_ptr<PhuongTien> xeMoi;
        if (loaiChon == 1) {
            int soCho = nhapSoNguyen("Nhap so cho ngoi: ");
            if (soCho <= 0) {
                throw invalid_argument("So cho ngoi khong hop le!");
            }
            xeMoi = make_unique<OTo>(ma, vao, thoiLuong, soCho);
        } else if (loaiChon == 2) {
            int dungTich = nhapSoNguyen("Nhap dung tich xi lanh (cc): ");
            if (dungTich <= 0) {
                throw invalid_argument("Dung tich xi lanh khong hop le!");
            }
            xeMoi = make_unique<XeMay>(ma, vao, thoiLuong, dungTich);
        } else {
            int nhapDien = nhapSoNguyen("Xe dap dien? (1: Co, 0: Khong): ");
            if (nhapDien != 0 && nhapDien != 1) {
                throw invalid_argument("Loai xe dap chi nhan 0 hoac 1!");
            }
            xeMoi = make_unique<XeDap>(ma, vao, thoiLuong, nhapDien == 1);
        }

        if (!danhSachBai[viTri].themXe(move(xeMoi))) {
            throw runtime_error("Bai do da day hoac trung ma xe!");
        }
        cout << "Them xe thanh cong!\n";
    }

    void xoaBaiDo() {
        int ma = nhapSoNguyen("Nhap ma bai do can xoa: ");
        int viTri = timViTriBai(ma);
        if (viTri == -1) {
            cout << "Khong tim thay bai do!\n";
            return;
        }
        danhSachBai.erase(danhSachBai.begin() + viTri);
        cout << "Da xoa bai do!\n";
    }

    void layXeRaKhoiBai() {
        int maBaiTim = nhapSoNguyen("Nhap ma bai do: ");
        int viTri = timViTriBai(maBaiTim);
        if (viTri == -1) {
            cout << "Khong tim thay bai do!\n";
            return;
        }
        int maXeTim = nhapSoNguyen("Nhap ma xe can lay ra: ");
        if (danhSachBai[viTri].xoaXe(maXeTim)) {
            cout << "Da lay xe ra khoi bai!\n";
        } else {
            cout << "Khong tim thay xe trong bai!\n";
        }
    }

    void hienThiTatCaBai() const {
        if (danhSachBai.empty()) {
            cout << "Chua co bai do nao!\n";
            return;
        }
        for (const auto& bai : danhSachBai) {
            bai.hienThiThongTinBai();
            cout << "\n";
        }
    }

    void hienThiXeTheoBai() {
        int ma = nhapSoNguyen("Nhap ma bai do: ");
        int viTri = timViTriBai(ma);
        if (viTri == -1) {
            cout << "Khong tim thay bai do!\n";
            return;
        }
        danhSachBai[viTri].hienThiThongTinBai();
    }

    void lietKeXeTheoLoai() {
        int loaiChon = nhapSoNguyen("Chon loai xe (1. O to, 2. Xe may, 3. Xe dap): ");
        string loaiCanTim;
        if (loaiChon == 1) loaiCanTim = "Car";
        else if (loaiChon == 2) loaiCanTim = "Motorcycle";
        else if (loaiChon == 3) loaiCanTim = "Bicycle";
        else {
            throw invalid_argument("Lua chon loai xe khong hop le!");
        }

        bool coXe = false;
        for (const auto& bai : danhSachBai) {
            for (const auto& xe : bai.layDanhSachXe()) {
                if (xe->layLoaiXe() == loaiCanTim) {
                    cout << "[Bai " << bai.layMaBai() << "] ";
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

        for (const auto& bai : danhSachBai) {
            for (const auto& xe : bai.layDanhSachXe()) {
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
        try {
            docTuTep(tenTepMacDinh);
            cout << "Da nap du lieu ban dau tu " << tenTepMacDinh << ".\n";
        } catch (const exception& ngoaiLe) {
            cout << "[LOI HE THONG]: " << ngoaiLe.what() << "\n";
        }

        bool dangChay = true;
        while (dangChay) {
            cout << "\n===== QUAN LY BAI DO XE (BAI 05) =====\n";
            cout << "1. Tao bai do xe moi\n";
            cout << "2. Them xe vao bai do\n";
            cout << "3. Xoa mot bai do xe\n";
            cout << "4. Lay xe ra khoi bai do\n";
            cout << "5. Hien thi danh sach tat ca bai do xe\n";
            cout << "6. Hien thi danh sach xe theo bai cu the\n";
            cout << "7. Liet ke xe theo loai phuong tien\n";
            cout << "8. Tom tat phi do xe trung binh\n";
            cout << "9. Doc du lieu tu tep\n";
            cout << "10. Xuat du lieu ra tep va thoat\n";

            try {
                int chon = nhapSoNguyen("Chon chuc nang: ");
                switch (chon) {
                    case 1: taoBaiMoi(); break;
                    case 2: themXeVaoBai(); break;
                    case 3: xoaBaiDo(); break;
                    case 4: layXeRaKhoiBai(); break;
                    case 5: hienThiTatCaBai(); break;
                    case 6: hienThiXeTheoBai(); break;
                    case 7: lietKeXeTheoLoai(); break;
                    case 8: tomTatPhiTrungBinh(); break;
                    case 9:
                        docTuTep(tenTepMacDinh);
                        cout << "Doc du lieu tu tep thanh cong!\n";
                        break;
                    case 10:
                        luuRaTep(tenTepMacDinh);
                        cout << "Da luu du lieu ra " << tenTepMacDinh << ". Tam biet!\n";
                        dangChay = false;
                        break;
                    default:
                        cout << "Lua chon khong hop le!\n";
                        break;
                }
            } catch (const exception& ngoaiLe) {
                cout << "[LOI HE THONG]: " << ngoaiLe.what() << "\n";
            }
        }
    }
};

int main() {
    HeThongQuanLy heThong;
    heThong.chayChuongTrinh();
    return 0;
}
