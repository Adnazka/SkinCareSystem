#include <iostream>
#include "skincare.h"
using namespace std;

void createList(ListParent &L) {
    L.first = nullptr;
}

void dealokasiSemua(ListParent &L) {
    adrParent P;
    while (L.first != nullptr) {
        P = L.first;
        L.first = P->nextParent;
        deleteAllChild(P);
        P->nextParent = nullptr;
        delete P;
    }
}

adrParent createParent(InfoParent x) {
    adrParent P = new ElmParent;
    P->info = x;
    P->nextParent = nullptr;
    P->firstChild = nullptr;   
    return P;
}

adrParent findParent(ListParent L, string kategori) {
    adrParent P = L.first;
    while (P != nullptr && P->info.kategori != kategori) {
        P = P->nextParent;
    }
    return P;              
}

void insertParent(ListParent &L, adrParent P) {
    adrParent Q;
    if (findParent(L, P->info.kategori) != nullptr) {
        cout << "[!] Tipe kulit \"" << P->info.kategori
             << "\" sudah ada, data ditolak." << endl;
        delete P;
    } else if (L.first == nullptr) {
        L.first = P;
    } else {
        Q = L.first;
        while (Q->nextParent != nullptr) {
            Q = Q->nextParent;
        }
        Q->nextParent = P;
    }
}

void deleteParent(ListParent &L, string kategori) {
    adrParent P, prev;
    if (L.first == nullptr) {
        cout << "[!] List kosong, tidak ada yang dihapus." << endl;
    } else {
        P = L.first;
        prev = nullptr;
        while (P != nullptr && P->info.kategori != kategori) {
            prev = P;
            P = P->nextParent;
        }
        if (P == nullptr) {
            cout << "[!] Tipe kulit \"" << kategori << "\" tidak ditemukan." << endl;
        } else {
            deleteAllChild(P);             
            if (prev == nullptr) {        
                L.first = P->nextParent;     
            } else {
                prev->nextParent = P->nextParent; 
            }
            P->nextParent = nullptr;
            cout << "[OK] Tipe kulit \"" << P->info.kategori
                 << "\" beserta seluruh produknya dihapus." << endl;
            delete P;                       
        }
    }
}

void printParent(ListParent L) {
    adrParent P;
    int no = 1;
    if (L.first == nullptr) {
        cout << "[!] Belum ada data tipe kulit." << endl;
    } else {
        P = L.first;
        while (P != nullptr) {
            cout << no << ". " << P->info.kategori << endl;
            cout << "   Deskripsi     : " << P->info.deskripsi << endl;
            cout << "   Jumlah produk : " << hitungChild(P) << endl;
            no++;
            P = P->nextParent;
        }
    }
}

adrChild createChild(InfoChild x) {
    adrChild C = new ElmChild;
    C->info = x;
    C->nextChild = nullptr;
    return C;
}

adrChild findChild(adrParent P, string brand, string jenis) {
    adrChild C;
    if (P == nullptr) {
        return nullptr;
    }
    C = P->firstChild;
    while (C != nullptr && !(C->info.brand == brand && C->info.jenis == jenis)) {
        C = C->nextChild;
    }
    return C;
}

void insertChild(adrParent P, adrChild C) {
    adrChild Q;
    if (P == nullptr) {
        cout << "[!] Tipe kulit tidak ditemukan, produk tidak dapat ditambahkan." << endl;
        delete C;
    } else if (findChild(P, C->info.brand, C->info.jenis) != nullptr) {
        cout << "[!] Produk " << C->info.brand << " (" << C->info.jenis
             << ") sudah ada pada " << P->info.kategori << ", data ditolak." << endl;
        delete C;
    } else if (P->firstChild == nullptr) {
        P->firstChild = C;
    } else {
        Q = P->firstChild;
        while (Q->nextChild != nullptr) {
            Q = Q->nextChild;
        }
        Q->nextChild = C;
    }
}

void deleteChild(adrParent P, string brand, string jenis) {
    adrChild C, prev;
    if (P == nullptr) {
        cout << "[!] Tipe kulit tidak ditemukan." << endl;
    } else if (P->firstChild == nullptr) {
        cout << "[!] Tipe kulit ini belum memiliki produk." << endl;
    } else {
        C = P->firstChild;
        prev = nullptr;
        while (C != nullptr && !(C->info.brand == brand && C->info.jenis == jenis)) {
            prev = C;
            C = C->nextChild;
        }
        if (C == nullptr) {
            cout << "[!] Produk " << brand << " (" << jenis << ") tidak ditemukan." << endl;
        } else {
            if (prev == nullptr) {
                P->firstChild = C->nextChild;   
            } else {
                prev->nextChild = C->nextChild;
            }
            C->nextChild = nullptr;
            cout << "[OK] Produk " << C->info.brand << " (" << C->info.jenis << ") dihapus." << endl;
            delete C;
        }
    }
}

void printChild(adrParent P) {
    adrChild C;
    int no = 1;
    if (P == nullptr) {
        cout << "[!] Tipe kulit tidak ditemukan." << endl;
    } else if (P->firstChild == nullptr) {
        cout << "   (belum ada rekomendasi produk)" << endl;
    } else {
        C = P->firstChild;
        while (C != nullptr) {
            cout << "   " << no << ". Brand: " << C->info.brand
                 << " | Jenis: " << C->info.jenis
                 << " | Kandungan: " << C->info.kandungan << endl;
            no++;
            C = C->nextChild;
        }
    }
}

void deleteAllChild(adrParent P) {
    adrChild C;
    while (P->firstChild != nullptr) {
        C = P->firstChild;
        P->firstChild = C->nextChild;
        C->nextChild = nullptr;
        delete C;
    }
}

int hitungChild(adrParent P) {
    int n = 0;
    adrChild C = P->firstChild;
    while (C != nullptr) {
        n++;
        C = C->nextChild;
    }
    return n;
}

void printAll(ListParent L) {
    adrParent P;
    if (L.first == nullptr) {
        cout << "[!] Data masih kosong." << endl;
    } else {
        P = L.first;
        while (P != nullptr) {                       
            cout << "[" << P->info.kategori << "] " << P->info.deskripsi << endl;
            printChild(P);                      
            cout << endl;
            P = P->nextParent;
        }
    }
}
