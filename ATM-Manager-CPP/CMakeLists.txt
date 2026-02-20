cmake_minimum_required(VERSION 3.30)
project(Lab5SD)

set(CMAKE_CXX_STANDARD 20)

add_executable(Lab5SD main.cpp
        ATM.cpp
        ATM.h
        Collection.h
        Collection.tpp
        Multime.h
        Multime.tpp
        Transaction.cpp
        Transaction.h
        Node.cpp
        Node.h
        main.cpp
        Iterator.h
)
