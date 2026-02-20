//
// Created by tifle on 03/04/2025.
//

#ifndef MULTIME_H
#define MULTIME_H

template<typename E>
using Comparator = bool (*)(const E&, const E&);
#include "Node.h"

template<typename E>
class Multime {
private:
    Node<E>* head;
    int len;

    Comparator<E> cmp;

    int search(const E& e) const;

public:
    Multime(Comparator<E> cmpFunc);
    Multime(const Multime<E>& other);

    ~Multime();

    void destroy();
    void add(const E& e);
    int remove(const E& e);
    bool ifExist(const E& e) const;
    int size() const;
    E getElem(int position) const;
    Multime<E>& operator=(const Multime& other);

};

#include "Multime.tpp"

#endif //MULTIME_H
