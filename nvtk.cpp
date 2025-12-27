#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

// =========================================================
// 1. TINH KE THUA (Inheritance) & DONG GOI (Encapsulation)
// =========================================================

// Lop co so truu tuong
class BaseEntity {
protected:
    string id;
    string name;

public:
    virtual ~BaseEntity() {}

    // Getter/Setter (Tinh dong goi)
    string getId() const { return id; }
    void setId(string val) { id = val; }
    string getName() const { return name; }
    void setName(string val) { name = val; }

    // Phuong thuc thuan ao (Tinh da hinh)
    virtual void inputData() = 0;
    virtual void displayData() const = 0;
};

// Lop Lop Hoc ke thua tu BaseEntity
class LopHoc : public BaseEntity {
private:
    string chuyenNganh;
    string loaiLop; // CNTT / Ngoai ngu

public:
    void inputData() {
        cout << "Nhap ma lop: "; getline(cin >> ws, id);
        cout << "Nhap ten lop: "; getline(cin, name);
        cout << "Nhap chuyen nganh: "; getline(cin, chuyenNganh);
        cout << "Nhap loai lop (CNTT/Ngoai ngu): "; getline(cin, loaiLop);
    }

    void displayData() const {
        cout << left << setw(10) << id << " | " << setw(15) << name 
             << " | " << setw(15) << chuyenNganh << " | " << loaiLop << endl;
    }
};

// Lop Sinh Vien ke thua tu BaseEntity
class SinhVien : public BaseEntity {
private:
    string ngaySinh, email, sdt;

public:
    void inputData() {
        cout << "Nhap ma SV: "; getline(cin >> ws, id);
        cout << "Nhap ten SV: "; getline(cin, name);
        cout << "Nhap ngay sinh: "; getline(cin, ngaySinh);
        cout << "Nhap email: "; getline(cin, email);
        cout << "Nhap SDT: "; getline(cin, sdt);
    }

    void displayData() const {
        cout << left << setw(10) << id << " | " << setw(15) << name 
             << " | " << setw(12) << ngaySinh << " | " << setw(20) << email 
             << " | " << sdt << endl;
    }
};

// =========================================================
// 2. TINH DA HINH (Polymorphism) qua Template Manager
// =========================================================

template <typename T>
class Manager {
private:
    vector<T*> list; 

public:
    // Ham huy de giai phong bo nho
    ~Manager() {
        for (int i = 0; i < (int)list.size(); ++i) {
            delete list[i];
        }
        list.clear();
    }

    // Chuc nang 1: Hien thi
    void display() {
        if (list.empty()) {
            cout << "=> Danh sach dang trong!\n";
            return;
        }
        cout << "\n--- KET QUA HIEN THI ---\n";
        for (int i = 0; i < (int)list.size(); ++i) {
            list[i]->displayData();
        }
    }

    // Chuc nang 2: Them moi
    void add() {
        T* newItem = new T();
        newItem->inputData();
        list.push_back(newItem);
        cout << "=> Them moi thanh cong!\n";
    }

    // Chuc nang 3: Xoa
    void remove() {
    	string targetId;
        cout << "Nhap ma can xoa: "; cin >> targetId;
        for (int i = 0; i < (int)list.size(); ++i) {
            if (list[i]->getId() == targetId) {
                delete list[i];
                list.erase(list.begin() + i);
                cout << "=> Da xoa thanh cong.\n";
                return;
            }
        }
        cout << "=> Khong tim thay ma vua nhap!\n";
    }

    // Chuc nang 4: Cap nhat
    void update() {
        string targetId;
        cout << "Nhap ma can cap nhat: "; cin >> targetId;
        for (int i = 0; i < (int)list.size(); ++i) {
            if (list[i]->getId() == targetId) {
                cout << "Nhap thong tin moi:\n";
                list[i]->inputData();
                cout << "=> Cap nhat thanh cong!\n";
                return;
            }
        }
        cout << "=> Khong tim thay ma vua nhap!\n";
    }
};

// =========================================================
// 3. MENU HE THONG
// =========================================================

template <typename M>
void subMenu(string title, M& mgr) {
    int choice;
    do {
        cout << "\n=== QUAN LY " << title << " ===\n";
        cout << "1. Hien thi danh sach\n";
        cout << "2. Them moi\n";
        cout << "3. Xoa\n";
        cout << "4. Cap nhat\n";
        cout << "0. Quay lai Menu chinh\n";
        cout << "Lua chon cua ban: "; 
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            choice = -1;
        }

        switch (choice) {
            case 1: mgr.display(); break;
            case 2: mgr.add(); break;
            case 3: mgr.remove(); break;
            case 4: mgr.update(); break;
            case 0: break;
            default: cout << "Lua chon khong hop le!\n";
        }
    } while (choice != 0);
}

int main() {
    Manager<LopHoc> classMgr;
    Manager<SinhVien> studentMgr;
    int mainChoice;

    do {
        cout << "\n********** RIKKEI EDU SYSTEM **********\n";
        cout << "1. Quan ly Lop hoc\n";
        cout << "2. Quan ly Sinh vien\n";
        cout << "0. Thoat chuong trinh\n";
        cout << "****************************************\n";
        cout << "Chon chuc nang: "; 
        
        // Kiem tra dau vao de tranh lap vo tan neu nhap chu cai
        if (!(cin >> mainChoice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            mainChoice = -1;
        }

        if (mainChoice == 1) {
            subMenu("LOP HOC", classMgr);
        } else if (mainChoice == 2) {
            subMenu("SINH VIÊN", studentMgr);
        } else if (mainChoice == 0) {
            cout << "Tam biet!\n";
        } else {
            cout << "Lua chon khong hop le!\n";
        }
        
    } while (mainChoice != 0);

    return 0;
}