#include <iostream>
#include <string>

using namespace std;
class Vehicle {
private:
    int vehicleID;
    string vehicleType;
    string entryTime;
    double parkingDuration;
    double parkingFee;

public:
    Vehicle() {
        vehicleID = 0;
        vehicleType = "";
        entryTime = "";
        parkingDuration = 0.0;
        parkingFee = 0.0;
    }

    Vehicle(int id, const string& type, const string& time, double duration) {
        vehicleID = id;
        vehicleType = type;
        entryTime = time;
        parkingDuration = duration;
        parkingFee = 0.0;
        calculateFee();
    }

    int getVehicleID() const { return vehicleID; }
    string getVehicleType() const { return vehicleType; }
    string getEntryTime() const { return entryTime; }
    double getParkingDuration() const { return parkingDuration; }
    double getParkingFee() const { return parkingFee; }

    void setVehicleID(int id) { vehicleID = id; }
    void setVehicleType(const string& type) {
        vehicleType = type;
        calculateFee();
    }
    void setEntryTime(const string& time) { entryTime = time; }
    void setParkingDuration(double duration) {
        parkingDuration = duration;
        calculateFee();
    }
    void setParkingFee(double fee) { parkingFee = fee; }

    void calculateFee() {
        double donGia = 10000.0; 
        if (vehicleType == "Car" || vehicleType == "O to") {
            donGia = 20000.0;
        } else if (vehicleType == "Motorbike" || vehicleType == "Xe may") {
            donGia = 5000.0;
        } else if (vehicleType == "Truck" || vehicleType == "Xe tai") {
            donGia = 30000.0;
        }
        parkingFee = parkingDuration * donGia;
    }

    void display() const {
        cout << "  - Ma xe: " << vehicleID
             << " | Loai xe: " << vehicleType
             << " | Gio vao: " << entryTime
             << " | Thoi gian do: " << parkingDuration << " gio"
             << " | Phi: " << parkingFee << " VND" << endl;
    }
};

class ParkingLot {
private:
    int parkID;
    char size;
    int capacity;
    int currentVehicleCount;
    Vehicle** vehicles;

public:
    ParkingLot(int id = 0, char s = 'S') {
        parkID = id;
        if (s == 's' || s == 'S') {
            size = 'S';
            capacity = 1;
        } else if (s == 'm' || s == 'M') {
            size = 'M';
            capacity = 2;
        } else if (s == 'l' || s == 'L') {
            size = 'L';
            capacity = 3;
        } else {
            size = 'S';
            capacity = 1;
        }

        currentVehicleCount = 0;
        vehicles = new Vehicle*[capacity];
        for (int i = 0; i < capacity; i++) {
            vehicles[i] = nullptr;
        }
    }

    ~ParkingLot() {
        if (vehicles != nullptr) {
            for (int i = 0; i < capacity; i++) {
                if (vehicles[i] != nullptr) {
                    delete vehicles[i];
                    vehicles[i] = nullptr;
                }
            }
            delete[] vehicles;
            vehicles = nullptr;
        }
    }

    ParkingLot(const ParkingLot& other) {
        parkID = other.parkID;
        size = other.size;
        capacity = other.capacity;
        currentVehicleCount = other.currentVehicleCount;

        vehicles = new Vehicle*[capacity];
        for (int i = 0; i < capacity; i++) {
            if (i < currentVehicleCount && other.vehicles[i] != nullptr) {
                vehicles[i] = new Vehicle(*(other.vehicles[i]));
            } else {
                vehicles[i] = nullptr;
            }
        }
    }
    ParkingLot& operator=(const ParkingLot& other) {
        if (this == &other) {
            return *this;
        }
        if (vehicles != nullptr) {
            for (int i = 0; i < capacity; i++) {
                if (vehicles[i] != nullptr) {
                    delete vehicles[i];
                    vehicles[i] = nullptr;
                }
            }
            delete[] vehicles;
            vehicles = nullptr;
        }
        parkID = other.parkID;
        size = other.size;
        capacity = other.capacity;
        currentVehicleCount = other.currentVehicleCount;

        vehicles = new Vehicle*[capacity];
        for (int i = 0; i < capacity; i++) {
            if (i < currentVehicleCount && other.vehicles[i] != nullptr) {
                vehicles[i] = new Vehicle(*(other.vehicles[i]));
            } else {
                vehicles[i] = nullptr;
            }
        }

        return *this;
    }

    void resize(int newCapacity) {
        if (newCapacity <= capacity) {
            return;
        }

        Vehicle** newVehicles = new Vehicle*[newCapacity];
        for (int i = 0; i < newCapacity; i++) {
            if (i < currentVehicleCount) {
                newVehicles[i] = vehicles[i];
            } else {
                newVehicles[i] = nullptr;
            }
        }

        delete[] vehicles;
        vehicles = nullptr;

        vehicles = newVehicles;
        capacity = newCapacity;
    }

    bool addVehicle(const Vehicle& v) {
        for (int i = 0; i < currentVehicleCount; i++) {
            if (vehicles[i] != nullptr && vehicles[i]->getVehicleID() == v.getVehicleID()) {
                return false; // Trung ma xe trong bai
            }
        }

        if (currentVehicleCount == capacity) {
            resize(capacity * 2);
            cout << "-> Bai do " << parkID << " da day, tu dong mo rong suc chua len " << capacity << "!\n";
        }

        vehicles[currentVehicleCount] = new Vehicle(v);
        currentVehicleCount++;
        return true;
    }

    bool removeVehicle(int vID) {
        int index = -1;
        for (int i = 0; i < currentVehicleCount; i++) {
            if (vehicles[i] != nullptr && vehicles[i]->getVehicleID() == vID) {
                index = i;
                break;
            }
        }

        if (index == -1) {
            return false;
        }

        delete vehicles[index];
        vehicles[index] = nullptr;

        for (int i = index; i < currentVehicleCount - 1; i++) {
            vehicles[i] = vehicles[i + 1];
        }

        vehicles[currentVehicleCount - 1] = nullptr;

        currentVehicleCount--;
        return true;
    }

    int getParkID() const { return parkID; }
    char getSize() const { return size; }
    int getCapacity() const { return capacity; }
    int getCurrentVehicleCount() const { return currentVehicleCount; }

    Vehicle* getVehicleAt(int index) const {
        if (index >= 0 && index < currentVehicleCount) {
            return vehicles[index];
        }
        return nullptr;
    }

    void displayInfo() const {
        cout << "Ma bai: " << parkID
             << " | Kich thuoc: " << size
             << " | So xe hien tai: " << currentVehicleCount << "/" << capacity << endl;
    }

    void displayVehicles() const {
        cout << "=== Danh sach xe tai bai " << parkID << " ===" << endl;
        if (currentVehicleCount == 0) {
            cout << "  (Bai do hien dang trong)" << endl;
            return;
        }
        for (int i = 0; i < capacity; i++) {
            if (vehicles[i] != nullptr) {
                vehicles[i]->display();
            }
        }
    }
};

class SystemInterface {
private:
    int lotCapacity;
    int currentLotCount;
    ParkingLot** parkingLots;

    int findLotIndex(int parkID) const {
        for (int i = 0; i < currentLotCount; i++) {
            if (parkingLots[i] != nullptr && parkingLots[i]->getParkID() == parkID) {
                return i;
            }
        }
        return -1;
    }

public:
    SystemInterface() {
        lotCapacity = 5;
        currentLotCount = 0;
        parkingLots = new ParkingLot*[lotCapacity];
        for (int i = 0; i < lotCapacity; i++) {
            parkingLots[i] = nullptr;
        }
    }

    ~SystemInterface() {
        if (parkingLots != nullptr) {
            for (int i = 0; i < lotCapacity; i++) {
                if (parkingLots[i] != nullptr) {
                    delete parkingLots[i];
                    parkingLots[i] = nullptr;
                }
            }
            delete[] parkingLots;
            parkingLots = nullptr;
        }
    }

    SystemInterface(const SystemInterface& other) {
        lotCapacity = other.lotCapacity;
        currentLotCount = other.currentLotCount;

        parkingLots = new ParkingLot*[lotCapacity];
        for (int i = 0; i < lotCapacity; i++) {
            if (i < currentLotCount && other.parkingLots[i] != nullptr) {
                parkingLots[i] = new ParkingLot(*(other.parkingLots[i]));
            } else {
                parkingLots[i] = nullptr;
            }
        }
    }

    SystemInterface& operator=(const SystemInterface& other) {
        if (this == &other) {
            return *this;
        }

        if (parkingLots != nullptr) {
            for (int i = 0; i < lotCapacity; i++) {
                if (parkingLots[i] != nullptr) {
                    delete parkingLots[i];
                    parkingLots[i] = nullptr;
                }
            }
            delete[] parkingLots;
            parkingLots = nullptr;
        }

        lotCapacity = other.lotCapacity;
        currentLotCount = other.currentLotCount;

        parkingLots = new ParkingLot*[lotCapacity];
        for (int i = 0; i < lotCapacity; i++) {
            if (i < currentLotCount && other.parkingLots[i] != nullptr) {
                parkingLots[i] = new ParkingLot(*(other.parkingLots[i]));
            } else {
                parkingLots[i] = nullptr;
            }
        }

        return *this;
    }

    void resizeSystem(int newCapacity) {
        if (newCapacity <= lotCapacity) {
            return;
        }

        ParkingLot** newLots = new ParkingLot*[newCapacity];
        for (int i = 0; i < newCapacity; i++) {
            if (i < currentLotCount) {
                newLots[i] = parkingLots[i];
            } else {
                newLots[i] = nullptr;
            }
        }

        delete[] parkingLots;
        parkingLots = nullptr;

        parkingLots = newLots;
        lotCapacity = newCapacity;
    }

    void runMenu() {
        int choice = 0;
        do {
            cout << "\n========== HE THONG QUAN LY BAI DO XE ==========" << endl;
            cout << "1. Tao Bai do xe moi" << endl;
            cout << "2. Them xe vao bai do" << endl;
            cout << "3. Xoa mot Bai do xe" << endl;
            cout << "4. Lay xe ra khoi bai do" << endl;
            cout << "5. Hien thi danh sach tat ca Bai do xe" << endl;
            cout << "6. Hien thi danh sach xe theo bai cu the" << endl;
            cout << "7. Liet ke xe theo loai phuong tien" << endl;
            cout << "8. Tom tat phi do xe trung binh" << endl;
            cout << "9. Thoat chuong trinh" << endl;
            cout << "Nhap lua chon (1-9): ";
            cin >> choice;

            switch (choice) {
                case 1: {
                    int id;
                    char s;
                    cout << "Nhap ma bai do (parkID): ";
                    cin >> id;
                    if (findLotIndex(id) != -1) {
                        cout << "Loi: Ma bai do da ton tai!" << endl;
                        break;
                    }
                    cout << "Nhap kich thuoc bai (S/M/L): ";
                    cin >> s;

                    if (currentLotCount == lotCapacity) {
                        resizeSystem(lotCapacity * 2);
                        cout << "-> He thong da day, tu dong mo rong suc chua len " << lotCapacity << " bai!" << endl;
                    }

                    parkingLots[currentLotCount] = new ParkingLot(id, s);
                    currentLotCount++;
                    cout << "Tao bai do thanh cong!" << endl;
                    break;
                }

                case 2: {
                    int lotID;
                    cout << "Nhap ma bai do can them xe: ";
                    cin >> lotID;
                    int lotIndex = findLotIndex(lotID);
                    if (lotIndex == -1) {
                        cout << "Khong tim thay bai do!" << endl;
                        break;
                    }

                    int vID;
                    string vType, eTime;
                    double duration;
                    cout << "Nhap ma xe (vehicleID): ";
                    cin >> vID;
                    cin.ignore(1000, '\n');
                    cout << "Nhap loai xe (Car/Motorbike/Truck...): ";
                    getline(cin, vType);
                    cout << "Nhap gio vao (VD: 08:30): ";
                    getline(cin, eTime);
                    cout << "Nhap thoi gian do (gio): ";
                    cin >> duration;

                    Vehicle v(vID, vType, eTime, duration);
                    if (parkingLots[lotIndex]->addVehicle(v)) {
                        cout << "Them xe thanh cong!" << endl;
                    } else {
                        cout << "Loi: Ma xe da ton tai trong bai nay!" << endl;
                    }
                    break;
                }

                case 3: {
                    int lotID;
                    cout << "Nhap ma bai do can xoa: ";
                    cin >> lotID;
                    int index = findLotIndex(lotID);
                    if (index == -1) {
                        cout << "Khong tim thay bai do!" << endl;
                        break;
                    }

                    delete parkingLots[index];
                    parkingLots[index] = nullptr;

                    for (int i = index; i < currentLotCount - 1; i++) {
                        parkingLots[i] = parkingLots[i + 1];
                    }
                    parkingLots[currentLotCount - 1] = nullptr;
                    currentLotCount--;

                    cout << "Da xoa bai do va giai phong bo nho thanh cong!" << endl;
                    break;
                }

                case 4: {
                    int lotID, vID;
                    cout << "Nhap ma bai do: ";
                    cin >> lotID;
                    int lotIndex = findLotIndex(lotID);
                    if (lotIndex == -1) {
                        cout << "Khong tim thay bai do!" << endl;
                        break;
                    }

                    cout << "Nhap ma xe can lay ra: ";
                    cin >> vID;
                    if (parkingLots[lotIndex]->removeVehicle(vID)) {
                        cout << "Da lay xe ra va giai phong bo nho xe thanh cong!" << endl;
                    } else {
                        cout << "Khong tim thay xe trong bai do nay!" << endl;
                    }
                    break;
                }

                case 5: {
                    cout << "=== DANH SACH TAT CA BAI DO XE ===" << endl;
                    if (currentLotCount == 0) {
                        cout << "(Chua co bai do nao trong he thong)" << endl;
                        break;
                    }
                    for (int i = 0; i < lotCapacity; i++) {
                        if (parkingLots[i] != nullptr) {
                            parkingLots[i]->displayInfo();
                        }
                    }
                    break;
                }

                case 6: {
                    int lotID;
                    cout << "Nhap ma bai do can xem danh sach xe: ";
                    cin >> lotID;
                    int lotIndex = findLotIndex(lotID);
                    if (lotIndex == -1) {
                        cout << "Khong tim thay bai do!" << endl;
                        break;
                    }
                    parkingLots[lotIndex]->displayVehicles();
                    break;
                }

                case 7: {
                    string searchType;
                    cin.ignore(1000, '\n');
                    cout << "Nhap loai phuong tien can loc: ";
                    getline(cin, searchType);

                    bool found = false;
                    cout << "=== KET QUA LOC XE LOAI: " << searchType << " ===" << endl;
                    for (int i = 0; i < lotCapacity; i++) {
                        if (parkingLots[i] != nullptr) {
                            int count = parkingLots[i]->getCurrentVehicleCount();
                            for (int j = 0; j < count; j++) {
                                Vehicle* v = parkingLots[i]->getVehicleAt(j);
                                if (v != nullptr && v->getVehicleType() == searchType) {
                                    cout << "[Bai " << parkingLots[i]->getParkID() << "] ";
                                    v->display();
                                    found = true;
                                }
                            }
                        }
                    }
                    if (!found) {
                        cout << "Khong tim thay xe nao thuoc loai nay." << endl;
                    }
                    break;
                }

                case 8: {
                    double totalFee = 0.0;
                    int totalVehicles = 0;

                    for (int i = 0; i < lotCapacity; i++) {
                        if (parkingLots[i] != nullptr) {
                            int count = parkingLots[i]->getCurrentVehicleCount();
                            for (int j = 0; j < count; j++) {
                                Vehicle* v = parkingLots[i]->getVehicleAt(j);
                                if (v != nullptr) {
                                    totalFee += v->getParkingFee();
                                    totalVehicles++;
                                }
                            }
                        }
                    }

                    if (totalVehicles == 0) {
                        cout << "Hien chua co xe nao trong he thong de tinh phi trung binh." << endl;
                    } else {
                        cout << "Tong so xe: " << totalVehicles << endl;
                        cout << "Tong phi do xe: " << totalFee << " VND" << endl;
                        cout << "Phi do xe trung binh: " << (totalFee / totalVehicles) << " VND" << endl;
                    }
                    break;
                }

                case 9: {
                    cout << "Dang thoat chuong trinh va giai phong toan bo bo nho Heap..." << endl;
                    break;
                }

                default: {
                    cout << "Lua chon khong hop le! Vui long chon tu 1 den 9." << endl;
                    break;
                }
            }
        } while (choice != 9);
    }
};

int main() {
    SystemInterface app;
    app.runMenu();
    return 0;
}
