//
// Created by Lorenzo Gennari on 25/12/26.
//

#include "MarketSimulator.h"
#include "orderbook.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;
#include<random>

void MarketSimulator:: step() {

    int threshold=30;
    double offer;
    std::mt19937 rng(42);

    std::uniform_int_distribution<int64_t> d(0, 42);
    int64_t quantity = d(rng);

    std::uniform_int_distribution<int64_t> k(0, 100);
    int64_t aggr_or_no=k(rng);

    int buy_or_sell;
    buy_or_sell=rand()%2;  // 0 buy, 1 sell

    if (aggr_or_no<=threshold && buy_or_sell==0) {
        offer=ob.get_ask_and_quantity().first+1;
        //ob.trade_buy(offer,min(ob.));
        //trova elemento con questo valore;

    }
}



