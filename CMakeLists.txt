cmake_minimum_required(VERSION 4.4)
project(order_book)

set(CMAKE_CXX_STANDARD 20)

add_executable(order_book
        main.cpp
        orderbook.cpp
        person.cpp
        person.h
        )
add_executable(bench
        bench.cpp
        orderbook.cpp)