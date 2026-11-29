#ifndef SKINCARE_H
#define SKINCARE_H

#include <string>
#include <cstddef>
using namespace std;

struct InfoParent {
    string idTipe;        
    string namaTipe;      
    string karakteristik; 
    string masalahUtama;  
};

struct InfoChild {
    string idProduk;      
    string namaProduk;
    string merek;     
    string kandungan;
    int    harga;
    float  rating;        
};

struct ElmParent;
struct ElmChild;
typedef ElmParent* adrParent;
typedef ElmChild*  adrChild;

struct ElmChild {
    InfoChild info;
    adrChild  nextChild;   
};

struct ElmParent {
    InfoParent info;
    adrParent  nextParent; 
    adrChild   firstChild; 
};

struct ListParent {
    adrParent first;
};

void createList(ListParent &L);
void dealokasiSemua(ListParent &L);

adrParent createParent(InfoParent x);
void      insertParent(ListParent &L, adrParent P);
void      deleteParent(ListParent &L, string id);
adrParent findParent(ListParent L, string id);
void      printParent(ListParent L);

adrChild createChild(InfoChild x);
void     insertChild(adrParent P, adrChild C);
void     deleteChild(adrParent P, string idProduk);
adrChild findChild(adrParent P, string idProduk);
void     printChild(adrParent P);

void deleteAllChild(adrParent P);
int  hitungChild(adrParent P);

void printAll(ListParent L);

#endif