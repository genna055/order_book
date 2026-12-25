#include <iostream>
#include "orderbook.h"
#include<algorithm>
using namespace std;

void orderbook::trade_buy(float price, int64_t quantity) {
    while (quantity > 0 && !sell.empty()) {
        auto best = sell.begin();
        for (auto it = sell.begin(); it != sell.end(); ++it) {
            if (it->price < best->price)
                best = it;
        }
        if (best->price > price) break;

        int64_t traded = min(quantity, best->quantity);
        quantity -= traded;
        best->quantity -= traded;
        lastprice = best->price;

        if (best->quantity == 0) sell.erase(best);
    }
    if (quantity > 0) add_buy(price, quantity);
}
void orderbook::trade_sell(float price, int64_t quantity) {
    while (quantity > 0 && !buy.empty()) {
        auto best = buy.begin();
        for (auto it = buy.begin(); it != buy.end(); ++it) {
            if (it->price > best->price)
                best = it;
        }
        if (best->price < price) break;

        int64_t traded = min(quantity, best->quantity);
        quantity -= traded;
        best->quantity -= traded;
        lastprice = best->price;

        if (best->quantity == 0) buy.erase(best);
    }
    if (quantity > 0) add_sell(price, quantity);
}



void orderbook::add_buy(float price, int64_t quantity) {
    buy.emplace_back(price, quantity);
}
void orderbook::add_sell(float price, int64_t quantity) {
    sell.emplace_back(price, quantity);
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
    if (sell.empty()) return {0, 0};
    ask=sell[0].price;
    int64_t quantity=sell[0].quantity;
    for (size_t i=0;i<sell.size();i++)
        if (sell[i].price<ask) {
            ask=sell[i].price;
            quantity=sell[i].quantity;
        }
    return {ask,quantity};
}
pair<float,float> orderbook::get_bid_and_quantity() {
    if (buy.empty()) return {0, 0};
    bid=buy[0].price;
    int64_t quantity=buy[0].quantity;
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
    if (buy.empty() || sell.empty()) return 0;
    return ((get_ask_and_quantity().first+get_bid_and_quantity().first)/2);

}