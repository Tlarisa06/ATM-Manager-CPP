//
// Created by tifle on 24/03/2025.
//
#include "ATM.h"
#include "Collection.h"
#include <iostream>
#include <vector>
using namespace std;

bool cmpSuma(const Transaction &t1, const Transaction &t2){
    return (t1.getSuma() < t2.getSuma());
}
bool cmpLen(const Transaction &t1, const Transaction &t2){
    return (t1.getNrbanc() < t2.getNrbanc());
}
bool cmpData(const Transaction &t1, const Transaction &t2) {
    if (t1.getData().an < t2.getData().an) {
        return true;
    } else if (t1.getData().an > t2.getData().an) {
        return false;
    }

    if (t1.getData().luna < t2.getData().luna) {
        return true;
    } else if (t1.getData().luna > t2.getData().luna) {
        return false;
    }

    return t1.getData().zi < t2.getData().zi;
}

ATM::ATM() : collection(), transactions(cmpData), transactionId(0) {}



void ATM::sortData() {
    Multime<Transaction> temp(cmpData);
    for (int i = 0; i < transactions.size(); i++) {
        if (temp.ifExist(transactions.getElem(i))==false) {
            temp.add(transactions.getElem(i));
        }
    }
    for (int i = 0; i < temp.size(); i++) {
        temp.getElem(i).printTransaction();
    }
}

void ATM::sortLen() {
    Multime<Transaction> temp (cmpLen);
    for (int i = 0; i < transactions.size(); i++) {
        if (temp.ifExist(transactions.getElem(i))==false) {
            temp.add(transactions.getElem(i));
        }
    }
    for (int i = 0; i < temp.size(); i++) {
        temp.getElem(i).printTransaction();
    }
    // transactions.destroy();
    // transactions = Multime<Transaction>(cmpLen);
    //
    // for (int i = 0; i < temp.size(); i++) {
    //     transactions.add(temp.getElem(i));
    // }
    // transactions=temp;
}

void ATM::sortSuma() {
    Multime<Transaction> temp (cmpSuma);
    for (int i = 0; i < transactions.size(); i++) {
        Transaction trans=transactions.getElem(i);
        if (temp.ifExist(trans)==false) {
            temp.add(trans);
        }
    }
    for (int i = 0; i < temp.size(); i++) {
        temp.getElem(i).printTransaction();
    }

}

void ATM::addTransaction(int suma, int transactionID, int zi, int luna, int an) {
    int valsuma=suma;
    pereche<int> utilizate[collection.size()];
    int k = 0;
    for (int i = 0; i < collection.size(); i++) {
        Node<pereche<int>> nod = collection.getAt(i);
        int valoare=nod.getInfo().elem;
        int numarDisponibil=nod.getInfo().frecv;
        if (suma == 0) break;
        int numarFolosite = std::min(suma / valoare, numarDisponibil);

        if (numarFolosite > 0) {
            utilizate[k]={valoare, numarFolosite};
            k++;
            suma -= numarFolosite * valoare;
        }
    }
    if (suma > 0) {
        std::cout << "Fonduri insuficiente pentru aceasta tranzactie!\n";
    }
    else
        {
        int id=transactionID ;
        Transaction newTrans(id, valsuma, utilizate,k, zi, luna, an);
        if (transactions.ifExist(newTrans) == false) {
            transactions.add(newTrans);
            transactionId++;
            for (int i = 0; i < k; i++) {
                collection.remove(utilizate[i]);
            }
        }
        else {
            std::cout << "Aceasta tranzactie exista deja\n";
        }
    }

}

void ATM::printBalance() {
    std::cout << "Sold ATM: \n";
    for (int i = 0; i < collection.size(); i++) {
        std::cout << "Bancnota: " << collection.getAt(i).getInfo().elem
                  << " | Disponibile: " << collection.getAt(i).getInfo().frecv << "\n";
    }
}

void ATM::printTransactions() const {
    if (transactions.size()==0) {
        std::cout << "Nu au fost gasite tranzactii!\n";
    }
    else{
        std::cout << "Istoric tranzactii: \n";
         for (int i = 0; i < transactions.size(); i++) {
             transactions.getElem(i).printTransaction();
        }
}
}

void ATM::addCollection(int elem, int frecv) {
    pereche pereche={elem, frecv};
    collection.add(pereche);
}
