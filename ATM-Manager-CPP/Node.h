//
// Created by camel on 4/7/2025.
//

#ifndef CURS7_LSI_NODE_H
#define CURS7_LSI_NODE_H
// #include "Collection.h"
// #include "Collection.h"


template <typename InfoType>
class Collection;

template <typename InfoType>
class Multime;

template <typename InfoType>
class Iterator;


template <class InfoType>
class Node {
    InfoType info;
    Node<InfoType>* next;
public:
    InfoType getInfo() const {
        return info;
    }
    void setInfo(const InfoType& other) {
        info = other;
    }
    Node<InfoType>* getNext() const {
        return next;
    }
    void setNext(Node<InfoType>* n) {
        next = n;
    }

    Node(const InfoType& info, Node<InfoType>* next = nullptr)
        : info(info), next(next) {}

    friend class Collection<InfoType>;
    friend class Iterator<InfoType>;
};

#endif //CURS7_LSI_NODE_H
