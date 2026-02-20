//
// Created by camel on 4/7/2025.
//

#include <iostream>

#include "Collection.h"
template <typename E>

Collection<E>::Collection() : head(nullptr), len(0) {}

template <typename E>
Collection<E>::~Collection() {
    destroy();
}

template <typename E>
void Collection<E>:: add(E info) {
    if (head == nullptr) {
        auto * newNode = new Node<E>(info, nullptr);
        head = newNode;
        len++;
        return;
    }
    Node<E>* current = head;
    Node<E>* previous = nullptr;
    while (current != nullptr) {
        if (current->getInfo().elem == info.elem) {
            E temp=current->getInfo();
            temp.frecv= temp.frecv + info.frecv;
            current->setInfo(temp);
            return;
        }
        previous = current;
        current = current->getNext();
    }
    auto * newNode = new Node<E>(info, nullptr);
    previous->setNext(newNode);
    len++;
}


template <typename E>
void Collection<E>::remove(E info) {
    Node<E>* current = head;
    Node<E>* previous = nullptr;

    while (current != nullptr) {
        if (current->getInfo().elem == info.elem) {
            if ((current->getInfo().frecv - info.frecv) <= 0) {
                Node<E>* nextNode = current->getNext();
                if (previous == nullptr) {
                    head = nextNode;
                } else {
                    previous->setNext(nextNode);
                }
                delete current;
                len--;
                return;
            } else {
                E temp = current->getInfo();
                temp.frecv -= info.frecv;
                current->setInfo(temp);
                return;
            }
        }
        previous = current;
        current = current->getNext();
    }
}


template <typename E>
bool Collection<E>::search(E info) {
    Node<E>* current = head;
    while (current != nullptr) {
        if (current->getInfo().elem == info.elem && current->getInfo().frecv == info.frecv) {
            return true;
        }
        current = current->getNext();
    }
    return false;
}

template <typename E>
int Collection<E>::size() {
    return len;
}

template <typename E>
int Collection<E>::nrOccurrences(E info) {
    int count = 0;
    Node<E>* current = head;
    while (current != nullptr) {
        if (current->getInfo().elem == info.elem) {
            count++;
        }
        current = current->getNext();
    }
    return count;
}

template <typename E>
void Collection<E>::destroy() {
    Node<E>* current = head;
    while (current != nullptr) {
        Node<E>* nextNode = current->getNext();
        delete current;
        current = nextNode;
    }
    head = nullptr;
    len = 0;
}

template <typename E>
Node<E> Collection<E>:: getAt(int position) {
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
    return node;
}

template <typename E>
Iterator<E> Collection<E>:: iterator() const {
    return Iterator<E>(head);
}
