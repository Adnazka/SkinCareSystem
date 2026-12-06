#ifndef SKINCARE_H
#define SKINCARE_H

#include <string>
#include <iostream>
using namespace std;

struct InfoParent {
    string kategori;   
    string deskripsi;  
};

struct InfoChild {
    string brand;      
    string jenis;      
    string kandungan;  
};                     

typedef struct ElmParent* adrParent;
typedef struct ElmChild*  adrChild;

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
void      deleteParent(ListParent &L, string kategori);
adrParent findParent(ListParent L, string kategori);
void      printParent(ListParent L);

adrChild createChild(InfoChild x);
void     insertChild(adrParent P, adrChild C);
void     deleteChild(adrParent P, string brand, string jenis);
adrChild findChild(adrParent P, string brand, string jenis);
void     printChild(adrParent P);

void deleteAllChild(adrParent P);
int  hitungChild(adrParent P);

void printAll(ListParent L);

#endif
