//
// Created by Lorenzo Gennari on 24/12/26.
//

#include <iostream>
#include "orderbook.h"
#include<math.h>
using namespace std;
#include "person.h"


void person::add_buy(float price, float quantity) {
    mybuy.push_back({price,quantity});

}

void person::add_sell(float price, float quantity) {
    mysell.push_back({price,quantity});

}

void person::trade_buy(float price, float quantity) {
    int i=0;
        for (pair<float,float>s: mybuy) {
            if (price==price && quantity==quantity )
                mybuy.erase(mybuy.begin()+i);
            i++;
        }

}
void person::trade_sell(float price, float quantity) {
    int i=0;
    for (pair<float,float>s: mysell) {
        if (price==price && quantity==quantity )
            mysell.erase(mysell.begin()+i);
        i++;
    }

}
