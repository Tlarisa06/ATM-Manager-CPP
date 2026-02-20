//
// Created by tifle on 03/04/2025.
//
#include <iostream>
#include "Multime.h"
// #include "Transaction.h"

template<typename E>
Multime<E>::Multime(Comparator<E> cmpFunc):head(nullptr), len(0) {
    cmp = cmpFunc;
}

template<typename E>
Multime<E>::~Multime() {
    destroy();
}

template <typename E>
void Multime<E>::destroy() {
    Node<E>* current = head;
    while (current != nullptr) {
        Node<E>* nextNode = current->getNext();
        delete current;
        current = nextNode;
    }
    head = nullptr;
    len = 0;
}

template<typename E>
int Multime<E>::search(const E& e) const {
    Node<E>* current = head;
    int count = 0;
    while (current != nullptr) {
        if (!cmp(current->getInfo(), e)&&!cmp(e, current->getInfo())) // egal
            return count;
        if (!cmp(current->getInfo(), e)) {
            return count;
        }
        count++;
        current = current->getNext();
    }
    return count;
}

template<typename E>
bool Multime<E>::ifExist(const E& e) const {
    Node<E>* current = head;
    while (current != nullptr) {
        if (current->getInfo()==e) {
            return true;
        }
        current = current->getNext();
    }
    return false;
}

template<typename E>
void Multime<E>::add(const E& e) {
    if (ifExist(e)) return;
    int poz = search(e);
    if (head == nullptr || cmp(e, head->getInfo())) {
        auto * newNode = new Node<E>(e, head);
        head = newNode;
        len++;
        return;
    }

    Node<E>* current = head;
    for (int i = 0; i < poz-1; i++) {
        current = current->getNext();
    }
    auto * newNode = new Node<E>(e, current->getNext());
    current->setNext(newNode);
    len++;
}

template<typename E>
int Multime<E>::remove(const E& e) {
    if (!ifExist(e))
        return 0;
    int poz = search(e);
    if (poz==0) {
        delete head;
    }
    Node<E>* current = head;
    for (int i = 0; i < poz-1; i++) {
        current = current->getNext();
    }
    Node<E>* next = current->getNext();
    current->setNext(next->getNext());
    delete next;
    return 1;
}

template<typename E>
int Multime<E>::size() const {
    return len;
}

template <typename E>
E Multime<E>::getElem(int position) const {
    if (position < 0 || position >= len) {
        throw std::out_of_range("Pozitie invalida");
    }

    Node<E>* current = head;
    int index = 0;
    while (index < position) {
        current = current->getNext();
        index++;
    }
    Node<E> node = *current;
    return node.getInfo();
}

template<typename E>
Multime<E>& Multime<E>::operator=(const Multime<E>& other) {
    if (this == &other) {
        return *this;
    }
    destroy();
    Node<E>* current = other.head;
    while (current != nullptr) {
        add(current->getInfo());
        current = current->getNext();
    }
    return *this;
}


