//
// Created by camel on 4/7/2025.
//

#ifndef CURS7_LSI_COLECTIE_H
#define CURS7_LSI_COLECTIE_H

#include <stdexcept>

// #include "Multime.h"
#include "Node.h"

template <typename E>
struct pereche {
    E elem;
    int frecv;
};
template <class E>
class Collection {
private:
    Node<E>* head;
    int len;

public:
    Collection();
    ~Collection();
    void add(E info);
    void remove(E info);
    bool search(E info);
    int size();
    int nrOccurrences(E info);
    void destroy();
    Node<E> getAt(int position);
    Iterator<E> iterator() const;


    friend class Iterator<E>;
    friend class Node<E>;
};


#include "Collection.tpp"
#endif //CURS7_LSI_COLECTIE_H
