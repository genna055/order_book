#include <iostream>
#include "orderbook.h"
#include<math.h>
using namespace std;

void orderbook::trade_buy(float price,float quantity) {
    int i=0;
    float minimum;
    while (quantity>0) {
        float ask=get_ask_and_quantity().first;

        if (ask>price)
            break;
        else {
            minimum=min(quantity,get_ask_and_quantity().second);
            for (order s:buy) {
                if (s.price==price) {
                    s.quantity-=minimum;
                    //quantity=qunatit
                    if (s.quantity==0) {

                        buy.erase(buy.begin()+i);
                    }
                }

                i++;
            }
            lastprice=ask;



        }
    }
}

void orderbook::add_buy(float price, float quantity) {
    buy.emplace_back(price, quantity);
}
void orderbook::add_sell(float price, float quantity) {
    sell.emplace_back(price, quantity);
}


void orderbook::trade_sell(float price,float quantity) {
    int i=0;
    float minimum;
    while (quantity>0) {
        float bid=get_bid_and_quantity().first;
        sell.emplace_back(price, quantity);
        if (bid>price)
            break;
        else {
            minimum=min(quantity,get_bid_and_quantity().second);
            for (order s:sell) {
                if (s.price==price) {
                    s.quantity-=minimum;
                    if (s.quantity==0) {

                        sell.erase(sell.begin()+i);
                    }
                }

                i++;
            }
            lastprice=bid;



        }
    }
}

void orderbook::print_order_book() {
    for (order b : buy) {
        cout<<b.price<<" "<<b.quantity<<" ";
    }
    cout<<endl;
    for (order b : sell) {
        cout<<b.price<<" "<<b.quantity<<" ";
    }
    cout<<endl;
}

pair<float,float> orderbook:: get_ask_and_quantity() {
    ask=sell[0].price;
    float quantity;
    for (size_t i=0;i<sell.size();i++)
        if (sell[i].price<ask) {
            ask=sell[i].price;
            quantity=sell[i].quantity;
        }
    return {ask,quantity};
}
pair<float,float> orderbook::get_bid_and_quantity() {
    bid=buy[0].price;
    float quantity;
    for (size_t i=0;i<buy.size();i++)
        if (buy[i].price>bid) {
            bid=buy[i].price;
            quantity=buy[i].quantity;
        }

    return {bid,quantity};
}
float orderbook::spread() {
    if (buy.empty() || sell.empty())
        return 0;

    spred=get_ask_and_quantity().first-get_bid_and_quantity().first;
    return spred;
}
float orderbook:: midprice() {
    return ((get_ask_and_quantity().first+get_bid_and_quantity().first)/2);

}