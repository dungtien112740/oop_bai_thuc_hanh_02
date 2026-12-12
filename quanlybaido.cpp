#include <iostream>
#include <string>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <cctype>
#include <limits>
using namespace std;

int nhap_so(const string& loi_nhac) {
    int x;
    while (true) {
        cout << loi_nhac;
        if (cin >> x) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
        cout << "Gia tri khong hop le! Vui long nhap so nguyen.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

int nhap_so_trong_khoang(const string& loi_nhac, int min_val, int max_val) {
    while (true) {
        int x = nhap_so(loi_nhac);
        if (x >= min_val && x <= max_val) {
            return x;
        }
        cout << "Vui long nhap gia tri trong khoang [" << min_val << " - " << max_val << "].\n";
    }
}

char nhap_kich_thuoc() {
    char kt;
    while (true) {
        cout << "Kich thuoc (S/M/L): ";
        if (cin >> kt) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            kt = static_cast<char>(toupper(static_cast<unsigned char>(kt)));
            if (kt == 'S' || kt == 'M' || kt == 'L') {
                return kt;
            }
        } else {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cout << "Kich thuoc khong hop le! Chi nhap S, M hoac L.\n";
    }
}

string nhap_loai_xe() {
    string loai;
    while (true) {
        cout << "Loai (Car/Motorcycle/Bicycle): ";
        if (cin >> loai) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (loai == "Car" || loai == "Motorcycle" || loai == "Bicycle") {
                return loai;
            }
        } else {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cout << "Loai xe khong hop le! Vui long nhap Car, Motorcycle hoac Bicycle.\n";
    }
}

class phuong_tien {
private:
    int ma_xe;
    string loai_xe;
    int gio_vao;
    int tg_do;
    double phi_do;

public:
    phuong_tien();
    phuong_tien(int ma, const string& loai, int gio, int tg);

    int lay_ma_xe() const;
    string lay_loai_xe() const;
    int lay_gio_vao() const;
    int lay_tg_do() const;
    double lay_phi_do() const;

    void dat_ma_xe(int ma);
    void dat_loai_xe(const string& loai);
    void dat_gio_vao(int gio);
    void dat_tg_do(int tg);

    double tinh_phi();
    double tinh_phi() const;
    void hien_thi() const;
};

phuong_tien::phuong_tien() : ma_xe(0), loai_xe(""), gio_vao(0), tg_do(0), phi_do(0.0) {}

phuong_tien::phuong_tien(int ma, const string& loai, int gio, int tg)
    : ma_xe(ma), loai_xe(loai), gio_vao(gio), tg_do(tg), phi_do(0.0) {
    tinh_phi();
}

int phuong_tien::lay_ma_xe() const { return ma_xe; }
string phuong_tien::lay_loai_xe() const { return loai_xe; }
int phuong_tien::lay_gio_vao() const { return gio_vao; }
int phuong_tien::lay_tg_do() const { return tg_do; }
double phuong_tien::lay_phi_do() const { return phi_do; }

void phuong_tien::dat_ma_xe(int ma) { ma_xe = ma; }
void phuong_tien::dat_loai_xe(const string& loai) { loai_xe = loai; tinh_phi(); }
void phuong_tien::dat_gio_vao(int gio) { gio_vao = gio; tinh_phi(); }
void phuong_tien::dat_tg_do(int tg) { tg_do = tg; tinh_phi(); }

double phuong_tien::tinh_phi() const {
    double gia = (loai_xe == "Car") ? 6.0 : (loai_xe == "Motorcycle") ? 4.0 : 2.0;
    bool cao_diem = (gio_vao >= 6 && gio_vao <= 9) || (gio_vao >= 15 && gio_vao <= 18);
    double tong = 0.0;
    for (int h = 0; h < tg_do; ++h) {
        if (h < 2) tong += gia * (cao_diem ? 1.30 : 0.95);
        else       tong += gia * 0.90;
    }
    return tong;
}

double phuong_tien::tinh_phi() {
    phi_do = static_cast<const phuong_tien*>(this)->tinh_phi();
    return phi_do;
}

void phuong_tien::hien_thi() const {
    cout << "  ID: " << ma_xe << " | " << loai_xe
         << " | " << gio_vao << "h | " << tg_do << "h"
         << " | Phi: $" << fixed << setprecision(2) << phi_do << "\n";
}

class bai_xe {
private:
    int ma_bai;
    char kich_thuoc;
    static const int so_xe = 3;
    phuong_tien pt[so_xe];
    int tong_xe;

    int suc_chua_toi_da() const;

public:
    bai_xe();
    bai_xe(int ma, char kt);

    int lay_ma() const;
    char lay_kich_thuoc() const;
    int lay_tong_xe() const;
    bool da_day() const;
    bool them(const phuong_tien& v);
    bool xoa(int ma_xe);
    int tim_xe(int ma_xe) const;
    bool chua(int ma_xe) const;
    void hien_thi() const;
    bool co_loai(const string& loai, int& dem, double& tong) const;
    void hien_thi_theo_loai(const string& loai) const;
};

bai_xe::bai_xe() : ma_bai(0), kich_thuoc('S'), tong_xe(0) {}

bai_xe::bai_xe(int ma, char kt) : ma_bai(ma), kich_thuoc(kt), tong_xe(0) {}

int bai_xe::suc_chua_toi_da() const {
    return (kich_thuoc == 'S') ? 1 : (kich_thuoc == 'M') ? 2 : 3;
}

int bai_xe::lay_ma() const { return ma_bai; }
char bai_xe::lay_kich_thuoc() const { return kich_thuoc; }
int bai_xe::lay_tong_xe() const { return tong_xe; }

bool bai_xe::da_day() const {
    return tong_xe >= suc_chua_toi_da();
}

bool bai_xe::them(const phuong_tien& v) {
    if (da_day()) return false;
    pt[tong_xe] = v;
    tong_xe++;
    return true;
}

int bai_xe::tim_xe(int ma_xe) const {
    for (int i = 0; i < tong_xe; ++i) {
        if (pt[i].lay_ma_xe() == ma_xe) {
            return i;
        }
    }
    return -1;
}

bool bai_xe::xoa(int ma_xe) {
    int idx = tim_xe(ma_xe);
    if (idx == -1) return false;
    for (int i = idx; i < tong_xe - 1; ++i) {
        pt[i] = pt[i + 1];
    }
    tong_xe--;
    return true;
}

bool bai_xe::chua(int ma_xe) const {
    return tim_xe(ma_xe) != -1;
}

void bai_xe::hien_thi() const {
    cout << "Bai " << ma_bai << " [" << kich_thuoc << "] "
         << tong_xe << "/" << suc_chua_toi_da() << " xe\n";
    for (int i = 0; i < tong_xe; ++i) {
        pt[i].hien_thi();
    }
}

void bai_xe::hien_thi_theo_loai(const string& loai) const {
    int dem_loai = 0;
    for (int i = 0; i < tong_xe; ++i) {
        if (pt[i].lay_loai_xe() == loai) {
            dem_loai++;
        }
    }
    cout << "Bai " << ma_bai << " [" << kich_thuoc << "] "
         << dem_loai << "/" << suc_chua_toi_da() << " xe (" << loai << ")\n";
    for (int i = 0; i < tong_xe; ++i) {
        if (pt[i].lay_loai_xe() == loai) {
            pt[i].hien_thi();
        }
    }
}

bool bai_xe::co_loai(const string& loai, int& dem, double& tong) const {
    dem = 0;
    tong = 0.0;
    for (int i = 0; i < tong_xe; ++i) {
        if (pt[i].lay_loai_xe() == loai) {
            dem++;
            tong += pt[i].lay_phi_do();
        }
    }
    return dem > 0;
}

class SystemInterface {
private:
    static const int so_bai = 10;
    bai_xe bai[so_bai];
    int tong_bai;

public:
    SystemInterface();
    void runMenu();
    bool co_trung_bai(int ID) const;
    bool co_trung_xe(int ID) const;
    int sinh_ma_bai() const;
    int sinh_ma_xe() const;
};

SystemInterface::SystemInterface() : tong_bai(0) {}

bool SystemInterface::co_trung_bai(int ID) const {
    for (int i = 0; i < tong_bai; ++i) {
        if (bai[i].lay_ma() == ID) return true;
    }
    return false;
}

bool SystemInterface::co_trung_xe(int ID) const {
    for (int i = 0; i < tong_bai; ++i) {
        if (bai[i].chua(ID)) return true;
    }
    return false;
}

int SystemInterface::sinh_ma_bai() const {
    int ID;
    do {
        ID = rand() % 9000 + 1000;
    } while (co_trung_bai(ID));
    return ID;
}

int SystemInterface::sinh_ma_xe() const {
    int ID;
    do {
        ID = rand() % 9000 + 1000;
    } while (co_trung_xe(ID));
    return ID;
}

void SystemInterface::runMenu() {
    int chon = 0;
    int ma_bai, ma_xe, gio, tg, pos, dem, d;
    char kt;
    string loai;
    string loai_arr[3] = {"Car", "Motorcycle", "Bicycle"};
    bool ok;
    double tong, s;

    while (chon != 9) {
        cout << "\n===== QUAN LY BAI DO XE =====\n";
        cout << "1. Tao bai do\n";
        cout << "2. Them xe\n";
        cout << "3. Xoa bai do\n";
        cout << "4. Lay xe ra\n";
        cout << "5. Hien thi tat ca bai do\n";
        cout << "6. Hien thi xe theo bai\n";
        cout << "7. Liet ke xe theo loai\n";
        cout << "8. Bao cao phi trung binh\n";
        cout << "9. Thoat\n";
        chon = nhap_so("Chon: ");

        switch (chon) {
        case 1:
            if (tong_bai >= so_bai) {
                cout << "Khong the them bai (da dat toi da " << so_bai << " bai)!\n";
                break;
            }
            ma_bai = nhap_so("Ma bai: ");
            kt = nhap_kich_thuoc();
            if (co_trung_bai(ma_bai)) {
                ma_bai = sinh_ma_bai();
                cout << "Canh bao: Ma bai da ton tai! Tu dong gan ma ngau nhien: " << ma_bai << "\n";
            }
            bai[tong_bai] = bai_xe(ma_bai, kt);
            tong_bai++;
            cout << "Da tao bai " << ma_bai << "\n";
            break;

        case 2: {
            if (tong_bai == 0) {
                cout << "Chua co bai do nao trong he thong!\n";
                break;
            }
            ma_xe = nhap_so("Ma xe: ");
            loai = nhap_loai_xe();
            gio = nhap_so_trong_khoang("Gio vao (0-23): ", 0, 23);
            tg = nhap_so_trong_khoang("Thoi luong (1-23): ", 1, 23);
            if (co_trung_xe(ma_xe)) {
                ma_xe = sinh_ma_xe();
                cout << "Canh bao: Ma xe da ton tai! Tu dong gan ma ngau nhien: " << ma_xe << "\n";
            }
            phuong_tien xe_moi(ma_xe, loai, gio, tg);
            ok = false;
            for (int i = 0; i < tong_bai; ++i) {
                if (bai[i].them(xe_moi)) {
                    ok = true;
                    cout << "Da them xe " << ma_xe << " vao bai " << bai[i].lay_ma()
                         << " | Phi: $" << fixed << setprecision(2) << xe_moi.lay_phi_do() << "\n";
                    break;
                }
            }
            if (!ok) {
                cout << "Canh bao: Tat ca cac bai do deu da day!\n";
            }
            break;
        }

        case 3:
            ma_bai = nhap_so("Ma bai can xoa: ");
            pos = -1;
            for (int i = 0; i < tong_bai; ++i) {
                if (bai[i].lay_ma() == ma_bai) {
                    pos = i;
                    break;
                }
            }
            if (pos != -1) {
                for (int i = pos; i < tong_bai - 1; ++i) {
                    bai[i] = bai[i + 1];
                }
                tong_bai--;
                cout << "Da xoa bai " << ma_bai << "\n";
            } else {
                cout << "Khong tim thay bai do " << ma_bai << "\n";
            }
            break;

        case 4:
            ma_xe = nhap_so("Ma xe can lay ra: ");
            ok = false;
            for (int i = 0; i < tong_bai; ++i) {
                if (bai[i].xoa(ma_xe)) {
                    ok = true;
                    cout << "Da lay xe " << ma_xe << " ra khoi bai " << bai[i].lay_ma() << "\n";
                    break;
                }
            }
            if (!ok) {
                cout << "Khong tim thay xe " << ma_xe << "\n";
            }
            break;

        case 5:
            if (tong_bai == 0) {
                cout << "Chua co bai do nao!\n";
                break;
            }
            for (int i = 0; i < tong_bai; ++i) {
                bai[i].hien_thi();
            }
            break;

        case 6:
            ma_bai = nhap_so("Ma bai: ");
            ok = false;
            for (int i = 0; i < tong_bai; ++i) {
                if (bai[i].lay_ma() == ma_bai) {
                    bai[i].hien_thi();
                    ok = true;
                    break;
                }
            }
            if (!ok) {
                cout << "Khong tim thay bai do " << ma_bai << "\n";
            }
            break;

        case 7:
            loai = nhap_loai_xe();
            ok = false;
            for (int i = 0; i < tong_bai; ++i) {
                if (bai[i].co_loai(loai, dem, tong)) {
                    bai[i].hien_thi_theo_loai(loai);
                    ok = true;
                }
            }
            if (!ok) {
                cout << "Khong co xe loai " << loai << " nao trong he thong.\n";
            }
            break;

        case 8:
            if (tong_bai == 0) {
                cout << "Chua co bai do nao!\n";
                break;
            }
            cout << "--- Toan he thong ---\n";
            for (int t = 0; t < 3; ++t) {
                dem = 0;
                tong = 0.0;
                for (int i = 0; i < tong_bai; ++i) {
                    bai[i].co_loai(loai_arr[t], d, s);
                    dem += d;
                    tong += s;
                }
                cout << loai_arr[t] << ": ";
                if (dem == 0) cout << "khong co xe\n";
                else cout << dem << " xe | TB: $" << fixed << setprecision(2) << tong / dem << "\n";
            }
            cout << "--- Chi tiet theo tung bai ---\n";
            for (int i = 0; i < tong_bai; ++i) {
                cout << "Bai " << bai[i].lay_ma() << " [" << bai[i].lay_kich_thuoc() << "]:\n";
                for (int t = 0; t < 3; ++t) {
                    bai[i].co_loai(loai_arr[t], d, s);
                    cout << "  " << loai_arr[t] << ": ";
                    if (d == 0) cout << "khong co xe\n";
                    else cout << d << " xe | TB: $" << fixed << setprecision(2) << s / d << "\n";
                }
            }
            break;

        case 9:
            cout << "bye bye...\n";
            break;

        default:
            cout << "Lua chon khong hop le! Vui long chon tu 1 den 9.\n";
            break;
        }
    }
}

int main() {
    srand(static_cast<unsigned int>(time(0)));
    SystemInterface sys;
    sys.runMenu();
    return 0;
}
