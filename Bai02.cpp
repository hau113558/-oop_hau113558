
#include <iostream>
#include <string>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <limits>
using namespace std;


class Vehicle {
private:
    int vehicleID;
    string vehicleType;
    string entryTime;
    int parkingDuration;
    double parkingFee;

public:
    Vehicle() {
        vehicleID = 0;
        vehicleType = "";
        entryTime = "";
        parkingDuration = 0;
        parkingFee = 0;
    }

    Vehicle(int id, string type, string time, int duration) {
        vehicleID = id;
        vehicleType = type;
        entryTime = time;
        parkingDuration = duration;
        parkingFee = calculateFee();
    }

    int getVehicleID() const {
        return vehicleID;
    }

    string getVehicleType() const {
        return vehicleType;
    }

    string getEntryTime() const {
        return entryTime;
    }

    int getParkingDuration() const {
        return parkingDuration;
    }

    double getParkingFee() const {
        return parkingFee;
    }

    void setVehicleID(int id) {
        vehicleID = id;
    }

    void setVehicleType(string type) {
        vehicleType = type;
        parkingFee = calculateFee();
    }

    void setEntryTime(string time) {
        entryTime = time;
    }

    void setParkingDuration(int duration) {
        parkingDuration = duration;
        parkingFee = calculateFee();
    }

    double calculateFee() const {
        double rate = 5000;

        if (vehicleType == "Xe may")
            rate = 5000;
        else if (vehicleType == "O to")
            rate = 15000;
        else if (vehicleType == "Xe dap")
            rate = 2000;

        return parkingDuration * rate;
    }

    void display() const {
        cout << left
             << setw(12) << vehicleID
             << setw(15) << vehicleType
             << setw(18) << entryTime
             << setw(15) << parkingDuration
             << setw(15) << fixed << setprecision(0)
             << parkingFee << endl;
    }
};


class ParkingLot {
private:
    int parkID;
    char size;

    static const int MAX_VEHICLES = 3;
    Vehicle vehicles[MAX_VEHICLES];

    int currentVehicleCount;

public:
    ParkingLot() {
        parkID = 0;
        size = 'S';
        currentVehicleCount = 0;
    }

    ParkingLot(int id, char s) {
        parkID = id;
        size = s;
        currentVehicleCount = 0;
    }

    int getParkID() const {
        return parkID;
    }

    char getSize() const {
        return size;
    }

    int getCurrentVehicleCount() const {
        return currentVehicleCount;
    }

    int getCapacity() const {
        if (size == 'S') return 1;
        if (size == 'M') return 2;
        return 3;
    }

    const Vehicle& getVehicleAt(int index) const {
        return vehicles[index];
    }

    bool isFull() const {
        return currentVehicleCount >= getCapacity();
    }

    int findVehicleIndex(int vID) const {
        for (int i = 0; i < currentVehicleCount; i++) {
            if (vehicles[i].getVehicleID() == vID) {
                return i;
            }
        }
        return -1;
    }

    bool addVehicle(const Vehicle& v) {
        if (isFull())
            return false;

        vehicles[currentVehicleCount] = v;
        currentVehicleCount++;

        return true;
    }

    bool removeVehicle(int vID) {
        int index = findVehicleIndex(vID);

        if (index == -1)
            return false;

        for (int i = index; i < currentVehicleCount - 1; i++) {
            vehicles[i] = vehicles[i + 1];
        }

        currentVehicleCount--;

        return true;
    }

    void displayLotInfo() const {
        cout << "\nBai do ID: " << parkID;
        cout << "\nKich thuoc: " << size;
        cout << "\nSo xe hien tai: " << currentVehicleCount;
        cout << "/" << getCapacity();

        if (currentVehicleCount == 0) {
            cout << "\nBai do chua co xe.\n";
            return;
        }

        cout << "\n--------------------------------------------------------------\n";
        cout << left
             << setw(12) << "Ma xe"
             << setw(15) << "Loai xe"
             << setw(18) << "Gio vao"
             << setw(15) << "So gio"
             << setw(15) << "Phi do" << endl;

        for (int i = 0; i < currentVehicleCount; i++) {
            vehicles[i].display();
        }
    }
};


class SystemInterface {
private:
    static const int MAX_LOTS = 10;

    ParkingLot parkingLots[MAX_LOTS];
    int currentLotCount;

public:
    SystemInterface() {
        currentLotCount = 0;
    }

    bool isParkIDExists(int pID) const {
        for (int i = 0; i < currentLotCount; i++) {
            if (parkingLots[i].getParkID() == pID)
                return true;
        }
        return false;
    }

    bool isVehicleIDExists(int vID) const {
        for (int i = 0; i < currentLotCount; i++) {
            if (parkingLots[i].findVehicleIndex(vID) != -1)
                return true;
        }
        return false;
    }

    int generateRandomID() {
        return 100 + rand() % 900;
    }

    int inputInt(string message) {
        int value;

        while (true) {
            cout << message;
            cin >> value;

            if (cin.fail()) {
                cout << "Du lieu khong hop le! Vui long nhap lai.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            else {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return value;
            }
        }
    }

  
    void createParkingLot() {
        if (currentLotCount >= MAX_LOTS) {
            cout << "He thong da du 10 bai do!\n";
            return;
        }

        int id = inputInt("Nhap ma bai do: ");

        if (isParkIDExists(id)) {
            cout << "Ma bai do bi trung! Tu dong tao ma moi.\n";

            do {
                id = generateRandomID();
            } while (isParkIDExists(id));

            cout << "Ma bai do moi: " << id << endl;
        }

        char s;

        do {
            cout << "Nhap kich thuoc (S/M/L): ";
            cin >> s;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (s >= 'a' && s <= 'z')
                s = s - 32;

            if (s != 'S' && s != 'M' && s != 'L')
                cout << "Kich thuoc khong hop le!\n";

        } while (s != 'S' && s != 'M' && s != 'L');

        parkingLots[currentLotCount] = ParkingLot(id, s);
        currentLotCount++;

        cout << "Tao bai do thanh cong!\n";
    }

   
    void addNewVehicle() {
        if (currentLotCount == 0) {
            cout << "Chua co bai do nao!\n";
            return;
        }

        int id = inputInt("Nhap ma xe: ");

        if (isVehicleIDExists(id)) {
            cout << "Ma xe bi trung! Tu dong tao ma moi.\n";

            do {
                id = generateRandomID();
            } while (isVehicleIDExists(id));

            cout << "Ma xe moi: " << id << endl;
        }

        string type, time;

        cout << "Nhap loai xe (Xe may/O to/Xe dap): ";
        getline(cin, type);

        cout << "Nhap gio vao: ";
        getline(cin, time);

        int duration;

        do {
            duration = inputInt("Nhap thoi gian do (gio): ");

            if (duration <= 0)
                cout << "Thoi gian phai lon hon 0!\n";

        } while (duration <= 0);

        Vehicle v(id, type, time, duration);

      
        for (int i = 0; i < currentLotCount; i++) {
            if (!parkingLots[i].isFull()) {
                parkingLots[i].addVehicle(v);

                cout << "Them xe thanh cong vao bai "
                     << parkingLots[i].getParkID() << endl;
                cout << "Phi do xe: " << v.calculateFee() << " VND\n";
                return;
            }
        }

        cout << "Tat ca cac bai do deu da day!\n";
    }

    
    void deleteParkingLot() {
        int id = inputInt("Nhap ma bai do can xoa: ");

        int index = -1;

        for (int i = 0; i < currentLotCount; i++) {
            if (parkingLots[i].getParkID() == id) {
                index = i;
                break;
            }
        }

        if (index == -1) {
            cout << "Khong tim thay bai do!\n";
            return;
        }

       
        for (int i = index; i < currentLotCount - 1; i++) {
            parkingLots[i] = parkingLots[i + 1];
        }

        currentLotCount--;

        cout << "Xoa bai do thanh cong!\n";
    }


    void removeVehicleFromLot() {
        int id = inputInt("Nhap ma xe can xoa: ");

        for (int i = 0; i < currentLotCount; i++) {
            if (parkingLots[i].removeVehicle(id)) {
                cout << "Da lay xe ra khoi bai do!\n";
                return;
            }
        }

        cout << "Khong tim thay xe!\n";
    }

    void displayAllLots() const {
        if (currentLotCount == 0) {
            cout << "He thong chua co bai do!\n";
            return;
        }

        for (int i = 0; i < currentLotCount; i++) {
            parkingLots[i].displayLotInfo();
        }
    }

   
    void displayVehiclesByLot() const {
        int id;

        cout << "Nhap ma bai do: ";
        cin >> id;

        if (cin.fail()) {
            cout << "Ma bai do khong hop le!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        for (int i = 0; i < currentLotCount; i++) {
            if (parkingLots[i].getParkID() == id) {
                parkingLots[i].displayLotInfo();
                return;
            }
        }

        cout << "Khong tim thay bai do!\n";
    }

   
    void displayVehiclesByType() const {
        string type;

        cout << "Nhap loai xe can tim: ";
        getline(cin, type);

        bool found = false;

        cout << "\nDanh sach xe loai: " << type << endl;

        for (int i = 0; i < currentLotCount; i++) {
            for (int j = 0;
                 j < parkingLots[i].getCurrentVehicleCount(); j++) {

                const Vehicle& v = parkingLots[i].getVehicleAt(j);

                if (v.getVehicleType() == type) {
                    cout << "Bai do: "
                         << parkingLots[i].getParkID() << endl;
                    v.display();
                    found = true;
                }
            }
        }

        if (!found)
            cout << "Khong tim thay xe phu hop!\n";
    }

   
    void calculateAverageFee() const {
        int totalVehicles = 0;
        double totalFee = 0;

        cout << "\n===== THONG KE THEO TUNG BAI DO =====\n";

        for (int i = 0; i < currentLotCount; i++) {
            int count = parkingLots[i].getCurrentVehicleCount();
            double sum = 0;

            for (int j = 0; j < count; j++) {
                sum += parkingLots[i].getVehicleAt(j).getParkingFee();
            }

            cout << "Bai " << parkingLots[i].getParkID();

            if (count > 0)
                cout << " - Phi trung binh: "
                     << fixed << setprecision(0) << sum / count << " VND\n";
            else
                cout << " - Chua co xe\n";

            totalVehicles += count;
            totalFee += sum;
        }

        cout << "\n===== THONG KE TOAN HE THONG =====\n";

        if (totalVehicles > 0) {
            cout << "So xe: " << totalVehicles << endl;
            cout << "Tong phi: " << totalFee << " VND\n";
            cout << "Phi trung binh: "
                 << totalFee / totalVehicles << " VND\n";
        }
        else {
            cout << "Chua co xe trong he thong!\n";
        }

       
        cout << "\n===== PHI TRUNG BINH THEO LOAI XE =====\n";

        for (int i = 0; i < currentLotCount; i++) {
            for (int j = 0;
                 j < parkingLots[i].getCurrentVehicleCount(); j++) {

                const Vehicle& v = parkingLots[i].getVehicleAt(j);

                bool appeared = false;

               
                for (int a = 0; a <= i; a++) {
                    int limit = parkingLots[a].getCurrentVehicleCount();

                    if (a == i)
                        limit = j;

                    for (int b = 0; b < limit; b++) {
                        if (parkingLots[a].getVehicleAt(b).getVehicleType()
                            == v.getVehicleType()) {
                            appeared = true;
                            break;
                        }
                    }

                    if (appeared) break;
                }

                if (appeared) continue;

                double sum = 0;
                int count = 0;

                for (int a = 0; a < currentLotCount; a++) {
                    for (int b = 0;
                         b < parkingLots[a].getCurrentVehicleCount(); b++) {

                        const Vehicle& other =
                            parkingLots[a].getVehicleAt(b);

                        if (other.getVehicleType() == v.getVehicleType()) {
                            sum += other.getParkingFee();
                            count++;
                        }
                    }
                }

                cout << v.getVehicleType()
                     << ": " << sum / count << " VND\n";
            }
        }
    }

    void runMenu() {
        int choice;

        do {
            cout << "\n========== QUAN LY BAI DO XE ==========\n";
            cout << "1. Tao bai do xe moi\n";
            cout << "2. Them xe vao bai do\n";
            cout << "3. Xoa mot bai do xe\n";
            cout << "4. Lay xe ra khoi bai do\n";
            cout << "5. Hien thi tat ca bai do xe\n";
            cout << "6. Hien thi xe theo bai do\n";
            cout << "7. Liet ke xe theo loai phuong tien\n";
            cout << "8. Thong ke phi do xe trung binh\n";
            cout << "9. Thoat chuong trinh\n";
            cout << "=======================================\n";

            choice = inputInt("Nhap lua chon: ");

            switch (choice) {
            case 1:
                createParkingLot();
                break;

            case 2:
                addNewVehicle();
                break;

            case 3:
                deleteParkingLot();
                break;

            case 4:
                removeVehicleFromLot();
                break;

            case 5:
                displayAllLots();
                break;

            case 6:
                displayVehiclesByLot();
                break;

            case 7:
                displayVehiclesByType();
                break;

            case 8:
                calculateAverageFee();
                break;

            case 9:
                cout << "Da thoat chuong trinh!\n";
                break;

            default:
                cout << "Lua chon khong hop le!\n";
            }

        } while (choice != 9);
    }
};


int main() {
    srand(time(0));

    SystemInterface system;
    system.runMenu();

    return 0;
}

