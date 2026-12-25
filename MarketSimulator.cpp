//
// Created by Lorenzo Gennari on 25/12/26.
//

#include "MarketSimulator.h"
#include "orderbook.h"

double fair_value() {

    fair=ob.midprice();

    return fair;
}


