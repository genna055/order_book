#pragma once
#include "orderbook.h"

class MarketSimulator {
private:
    orderbook& ob;
public:
    explicit MarketSimulator(orderbook& book) : ob(book) {}
    void step();
};