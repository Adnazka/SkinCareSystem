#include <iostream>
#include "skincare.h"
using namespace std;

string bacaString(string label) {
    string s;
    cout << label;
    getline(cin, s);
    return s;
}

int bacaInt(string label) {
    int angka;
    cout << label;
    cin >> angka;
    cin.ignore();
    return angka;
}

InfoParent inputParent() {
    InfoParent x;
    x.kategori  = bacaString("Kategori (cth Oily Skin) : ");
    x.deskripsi = bacaString("Deskripsi                : ");
    return x;
}

InfoChild inputChild() {
    InfoChild x;
    x.brand     = bacaString("Brand                : ");
    x.jenis     = bacaString("Jenis (cth Toner)    : ");
    x.kandungan = bacaString("Kandungan utama      : ");
    return x;
}

// contoh datanya
void loadDataAwal(ListParent &L) {
    insertParent(L, createParent({"Oily Skin", "Produksi minyak berlebih, pori besar, mudah berjerawat"}));
    insertParent(L, createParent({"oily skin", "Produksi minyak berlebih, pori besar, mudah berjerawat"}));

    insertParent(L, createParent({"Dry Skin", "Kurang kelembapan, terasa kasar dan mudah mengelupas"}));
    insertParent(L, createParent({"dry skin", "Kurang kelembapan, terasa kasar dan mudah mengelupas"}));

    insertParent(L, createParent({"Combination Skin", "Area T-zone berminyak, area pipi cenderung kering"}));
    insertParent(L, createParent({"combination skin", "Area T-zone berminyak, area pipi cenderung kering"}));

    insertParent(L, createParent({"Normal Skin", "Kadar minyak dan kelembapan seimbang"}));
    insertParent(L, createParent({"normal skin", "Kadar minyak dan kelembapan seimbang"}));

    insertParent(L, createParent({"Sensitive Skin", "Mudah kemerahan, perih, dan iritasi"}));
    insertParent(L, createParent({"Sensitive Skin", "Mudah kemerahan, perih, dan iritasi"}));

    insertChild(findParent(L, "Oily Skin"), createChild({"Acnes", "Facial Wash", "Salicylic Acid"}));
    insertChild(findParent(L, "Oily Skin"), createChild({"Somethinc", "Toner", "Niacinamide"}));
    insertChild(findParent(L, "Oily Skin"), createChild({"Azarine", "Sunscreen", "Zinc Oxide"}));

    insertChild(findParent(L, "Dry Skin"), createChild({"Cetaphil", "Facial Wash", "Glycerin"}));
    insertChild(findParent(L, "Dry Skin"), createChild({"CeraVe", "Moisturizer", "Ceramide"}));

    insertChild(findParent(L, "Combination Skin"), createChild({"Emina", "Moisturizer", "Aloe Vera"}));
    insertChild(findParent(L, "Combination Skin"), createChild({"Skintific", "Toner", "Hyaluronic Acid"}));
    
    insertChild(findParent(L, "Normal Skin"), createChild({"Wardah", "Facial Wash", "Green Tea Extract"}));
    insertChild(findParent(L, "Normal Skin"), createChild({"Azarine", "Sunscreen", "Titanium Dioxide"}));
    cout << "[OK] Data contoh dimuat." << endl;
}

// parent + child menu
void menuParent(ListParent &L) {
    int pil;
    string kategori;
    adrParent P;
    do {
        cout << "\n=== KELOLA TIPE KULIT ===" << endl;
        cout << "1. Tambah tipe kulit" << endl;
        cout << "2. Hapus tipe kulit" << endl;
        cout << "3. Cari tipe kulit" << endl;
        cout << "4. Tampilkan tipe kulit" << endl;
        cout << "0. Kembali" << endl;
        pil = bacaInt("Pilih: ");
        if (pil == 1) {
            insertParent(L, createParent(inputParent()));
        } else if (pil == 2) {
            deleteParent(L, bacaString("Kategori yang dihapus: "));
        } else if (pil == 3) {
            kategori = bacaString("Kategori yang dicari: ");
            P = findParent(L, kategori);
            if (P == nullptr) {
                cout << "[!] Tipe kulit \"" << kategori << "\" tidak ditemukan." << endl;
            } else {
                cout << "Ditemukan: [" << P->info.kategori << "] " << P->info.deskripsi
                     << " (" << hitungChild(P) << " produk)" << endl;
            }
        } else if (pil == 4) {
            printParent(L);
        }
    } while (pil != 0);
}

void menuChild(ListParent &L) {
    int pil;
    string kategori, brand, jenis;
    adrParent P;
    adrChild C;
    do {
        cout << "\n=== KELOLA PRODUK SKINCARE ===" << endl;
        cout << "1. Tambah produk ke tipe kulit" << endl;
        cout << "2. Hapus produk dari tipe kulit" << endl;
        cout << "3. Cari produk pada tipe kulit" << endl;
        cout << "4. Tampilkan produk per tipe kulit" << endl;
        cout << "0. Kembali" << endl;
        pil = bacaInt("Pilih: ");
        if (pil >= 1 && pil <= 4) {
            kategori = bacaString("Kategori tipe kulit: ");
            P = findParent(L, kategori);
            if (P == nullptr) {
                cout << "[!] Tipe kulit \"" << kategori << "\" tidak ditemukan." << endl;
            } else if (pil == 1) {
                insertChild(P, createChild(inputChild()));
            } else if (pil == 2) {
                brand = bacaString("Brand produk yang dihapus: ");
                jenis = bacaString("Jenis produk yang dihapus: ");
                deleteChild(P, brand, jenis);
            } else if (pil == 3) {
                brand = bacaString("Brand produk yang dicari: ");
                jenis = bacaString("Jenis produk yang dicari: ");
                C = findChild(P, brand, jenis);
                if (C == nullptr) {
                    cout << "[!] Produk " << brand << " (" << jenis
                         << ") tidak ditemukan pada " << P->info.kategori << "." << endl;
                } else {
                    cout << "Ditemukan: Brand " << C->info.brand << ", Jenis " << C->info.jenis
                         << ", Kandungan " << C->info.kandungan << endl;
                }
            } else {
                cout << "Produk untuk " << P->info.kategori << ":" << endl;
                printChild(P);
            }
        }
    } while (pil != 0);
}

// main program
int main() {
    ListParent L;
    int pil;
    createList(L);

    do {
        cout << "\n====== SKINCARE RECOMMENDATION SYSTEM ======" << endl;
        cout << "1. Kelola Tipe Kulit " << endl;
        cout << "2. Kelola Produk Skincare " << endl;
        cout << "3. Tampilkan Semua Data " << endl;
        cout << "4. Muat Data Contoh" << endl;
        cout << "0. Keluar" << endl;
        pil = bacaInt("Pilih: ");
        if (pil == 1)      menuParent(L);
        else if (pil == 2) menuChild(L);
        else if (pil == 3) { cout << endl; printAll(L); }
        else if (pil == 4) loadDataAwal(L);
    } while (pil != 0);

    dealokasiSemua(L);
    cout << "Program selesai. Memori sudah dibebaskan." << endl;
    return 0;
}
