//
// Created by Lorenzo Gennari on 25/12/26.
//

#ifndef ORDER_BOOK_MARKETSIMULATOR_H
#define ORDER_BOOK_MARKETSIMULATOR_H
#pragma once
#include <cstdint>
#include <deque>
#include <functional>
#include <map>
#include <unordered_map>
#include <vector>

#include "orderbook.h"
using namespace std;


class MarketSimulator {
private:
    orderbook& ob;
    double fair;

public:
    void step();
       srand(time(0));

};


#endif //ORDER_BOOK_MARKETSIMULATOR_H
