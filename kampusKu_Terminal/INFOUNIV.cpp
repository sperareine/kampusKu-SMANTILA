#include <iostream>
#include <fstream>   // membaca file (ifstream)
#include <sstream>   // memecah string (stringstream)
#include <string>
#include <vector>    // menyimpan banyak data
using namespace std;

// STRUCT: wadah untuk 1 data universitas
struct Universitas {
    string nama;
    string alamat;
    string akreditasi;
    string kampus;      // item dipisah ';'
    string keunggulan;  // item dipisah ';'
    string jalurMasuk;  // item dipisah ';'  contoh: "SNBP; SNBT; Mandiri: Jalur 1, Jalur 2"
    string fakultas;    // item dipisah ';'  contoh: "Fakultas Teknik (FT): Sipil, Mesin; ..."
};

struct Faq {
    string tanya;
    string jawab;
};

// VECTOR: array yang ukurannya bisa bertambah otomatis
vector<Universitas> daftarUniv;
vector<Faq> daftarFaq;

// ===== Deklarasi fungsi =====
string trim(const string& s);
vector<string> pecah(const string& teks, char pemisah);
bool muatUniversitas(const string& namaFile);
bool muatFaq(const string& namaFile);
int bacaPilihan(int minPilihan, int maxPilihan);
void garis();
void cetakPoin(const string& teks, const string& tanda, bool bertingkat);
void tampilkanProfil(const Universitas& u);
void menuDataUniv();
void menuDetailUniv(const Universitas& u);
void menuFaq();

// ===== Fungsi bantu =====

string trim(const string& s) {
    size_t awal = s.find_first_not_of(" \t\r\n");
    if (awal == string::npos) return "";
    size_t akhir = s.find_last_not_of(" \t\r\n");
    return s.substr(awal, akhir - awal + 1);
}

// Memecah "a;b;c" menjadi vector berisi {"a","b","c"}
vector<string> pecah(const string& teks, char pemisah) {
    vector<string> hasil;
    string potongan;
    stringstream ss(teks);
    while (getline(ss, potongan, pemisah)) {
        hasil.push_back(trim(potongan));
    }
    return hasil;
}

void garis() {
    cout << "========================================" << endl;
}

// Mencetak daftar poin yang menjorok.
//  - Item dipisah tanda ';'
//  - Jika bertingkat = true dan item berisi ':', maka bagian sebelum ':'
//    menjadi poin utama, dan bagian sesudahnya (dipisah ',') menjadi sub-poin.
void cetakPoin(const string& teks, const string& tanda, bool bertingkat) {
    vector<string> item = pecah(teks, ';');
    for (size_t i = 0; i < item.size(); i++) {
        if (item[i].empty()) continue;

        size_t posisi = item[i].find(':');
        if (bertingkat && posisi != string::npos) {
            string judul = trim(item[i].substr(0, posisi));
            string isi   = trim(item[i].substr(posisi + 1));

            cout << "   " << tanda << " " << judul << endl;

            vector<string> sub = pecah(isi, ',');
            for (size_t j = 0; j < sub.size(); j++) {
                if (!sub[j].empty()) {
                    cout << "        * " << sub[j] << endl;
                }
            }
        } else {
            cout << "   " << tanda << " " << item[i] << endl;
        }
    }
}

// Membaca angka dari pengguna sampai valid (minPilihan - maxPilihan)
int bacaPilihan(int minPilihan, int maxPilihan) {
    int pilihan;
    cout << "Masukkan pilihan Anda: ";
    cin >> pilihan;
    while (cin.fail() || pilihan < minPilihan || pilihan > maxPilihan) {
        if (cin.eof()) return minPilihan;   // input habis (hindari loop tak berujung)
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Pilihan tidak valid! Masukkan angka (" << minPilihan
             << "-" << maxPilihan << "): ";
        cin >> pilihan;
    }
    cin.ignore(1000, '\n');   // buang sisa enter
    return pilihan;
}

// ===== MEMBACA FILE =====

bool muatUniversitas(const string& namaFile) {
    ifstream file(namaFile);
    if (!file.is_open()) {
        cout << "Gagal membuka file: " << namaFile << endl;
        return false;
    }

    daftarUniv.clear();

    string baris;
    getline(file, baris);   // baris 1 = header, dilewati
    int nomorBaris = 1;

    while (getline(file, baris)) {
        nomorBaris++;
        if (trim(baris).empty()) continue;

        vector<string> bagian = pecah(baris, '\t');   // kolom dipisah Tab
        if (bagian.size() < 7) {
            cout << "Baris " << nomorBaris << " dilewati (hanya "
                 << bagian.size() << " kolom, butuh 7): " << baris << endl;
            continue;
        }

        Universitas u;
        u.nama       = bagian[0];
        u.alamat     = bagian[1];
        u.akreditasi = bagian[2];
        u.kampus     = bagian[3];
        u.keunggulan = bagian[4];
        u.jalurMasuk = bagian[5];
        u.fakultas   = bagian[6];
        daftarUniv.push_back(u);
    }

    file.close();
    cout << daftarUniv.size() << " universitas berhasil dimuat." << endl;
    return true;
}

bool muatFaq(const string& namaFile) {
    ifstream file(namaFile);
    if (!file.is_open()) {
        cout << "Gagal membuka file: " << namaFile << endl;
        return false;
    }

    daftarFaq.clear();

    string baris;
    while (getline(file, baris)) {
        if (trim(baris).empty()) continue;
        vector<string> bagian = pecah(baris, '|');   // pertanyaan|jawaban|jawaban lanjutan...
        if (bagian.size() < 2) continue;

        string jawab = bagian[1];
        for (size_t i = 2; i < bagian.size(); i++) {
            jawab += "\n   " + bagian[i];   // potongan berikutnya turun ke baris baru
        }
        daftarFaq.push_back({bagian[0], jawab});
    }

    file.close();
    cout << daftarFaq.size() << " FAQ berhasil dimuat." << endl;
    return true;
}

// ===== MAIN =====
int main() {
    bool univOk = muatUniversitas("DATAuniv.tsv");
    bool faqOk  = muatFaq("faq.txt");
    if (!univOk || !faqOk) {
        cout << "Pastikan file data ada di folder yang sama dengan program." << endl;
    }

    int pilihan;
    do {
        cout << endl;
        garis();
        cout << "          KAMPUSKU" << endl;
        garis();
        cout << "MENU UTAMA" << endl;
        cout << "1. Data universitas" << endl;
        cout << "2. FAQ" << endl;
        cout << "3. Exit" << endl;
        garis();

        pilihan = bacaPilihan(1, 3);

        switch (pilihan) {
            case 1:
                menuDataUniv();
                break;
            case 2:
                menuFaq();
                break;
            case 3:
                cout << "Terima kasih telah menggunakan program ini!" << endl;
                break;
        }
    } while (pilihan != 3);

    return 0;
}

// ===== MENU: DAFTAR UNIVERSITAS =====
void menuDataUniv() {
    if (daftarUniv.empty()) {
        cout << "\nData universitas belum tersedia." << endl;
        return;
    }

    int jumlah = daftarUniv.size();
    int pilihan;

    do {
        cout << endl;
        garis();
        cout << "           DATA UNIVERSITAS" << endl;
        garis();
        for (int i = 0; i < jumlah; i++) {
            cout << i + 1 << ". " << daftarUniv[i].nama << endl;
        }
        cout << "0. Kembali ke menu utama" << endl;
        garis();

        pilihan = bacaPilihan(0, jumlah);

        if (pilihan != 0) {
            menuDetailUniv(daftarUniv[pilihan - 1]);   // index vector mulai dari 0
        }
    } while (pilihan != 0);
}

// ===== TAMPILAN PROFIL 1 UNIVERSITAS (menjorok) =====
void tampilkanProfil(const Universitas& u) {
    cout << endl;
    garis();
    cout << u.nama << endl;
    cout << u.alamat << endl;
    cout << u.akreditasi << endl;

    cout << endl << "Kampus:" << endl;
    cetakPoin(u.kampus, "-", false);

    cout << endl << "Keunggulan:" << endl;
    cetakPoin(u.keunggulan, "-", false);

    cout << endl << "Jalur masuk:" << endl;
    cetakPoin(u.jalurMasuk, "-", true);

    cout << endl << "Fakultas:" << endl;
    cetakPoin(u.fakultas, ">", true);

    garis();
}

// ===== MENU: DETAIL 1 UNIVERSITAS =====
void menuDetailUniv(const Universitas& u) {
    tampilkanProfil(u);

    string sisa;
    cout << "Tekan Enter untuk kembali ke daftar universitas...";
    getline(cin, sisa);
}

// ===== MENU: FAQ =====
void menuFaq() {
    if (daftarFaq.empty()) {
        cout << "\nData FAQ belum tersedia." << endl;
        return;
    }

    int jumlah = daftarFaq.size();
    int pilihan;

    do {
        cout << endl;
        garis();
        cout << "                 FAQ" << endl;
        garis();
        for (int i = 0; i < jumlah; i++) {
            cout << i + 1 << ". " << daftarFaq[i].tanya << endl;
        }
        cout << "0. Kembali ke menu utama" << endl;
        garis();

        pilihan = bacaPilihan(0, jumlah);

        if (pilihan != 0) {
            cout << endl;
            garis();
            cout << "Q: " << daftarFaq[pilihan - 1].tanya << endl;
            cout << "A: " << daftarFaq[pilihan - 1].jawab << endl;
            garis();
        }
    } while (pilihan != 0);
}
