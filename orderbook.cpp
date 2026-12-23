#include <iostream>
#include "orderbook.h"
using namespace std;

void orderbook::add_buy(float price, int aa, int mm, int gg, int quantity) {
    buy.emplace_back(price, aa, mm, gg, quantity);
}

void orderbook::add_sell(float price, int aa, int mm, int gg, int quantity) {
    sell.emplace_back(price, aa, mm, gg, quantity);
}

void orderbook::print_order_book() {
    for (order b : buy) {
        cout<<" "<<int(b.date.year())<<" "<<unsigned(b.date.day())<<" "<<unsigned(b.date.month())<<" "<<b.price<<" "<<b.quantity<<" ";
    }
    cout<<endl;
    for (order b : sell) {
        cout<<" "<<int(b.date.year())<<" "<<unsigned(b.date.day())<<" "<<unsigned(b.date.month())<<" "<<b.price<<" "<<b.quantity<<" ";
    }
    cout<<endl;
}

float orderbook:: get_ask() {
    ask=sell[0].price;
    for (size_t i=0;i<sell.size();i++)
        if (sell[i].price<ask)
            ask=sell[i].price;
    return ask;
}
float orderbook::get_bid() {
    bid=buy[0].price;
    for (size_t i=0;i<buy.size();i++)
        if (buy[i].price>bid)
            bid=buy[i].price;
    return bid;
}
float orderbook::spread() {
    if (buy.empty() || sell.empty())
        return 0;

    spred=get_ask()-get_bid();
    return spred;
}
float orderbook:: midprice() {
    return ((get_ask()+get_bid())/2);

}