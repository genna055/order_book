#include <algorithm>
#include <iostream>
#include "orderbook.h"
using namespace std;

vector<Trade> orderbook::trade_buy(int64_t price, int64_t quantity) {
    vector<Trade> trades;
    while (quantity > 0 && !sell.empty()) {
        auto level = sell.begin();              // lowest sell price
        if (level->first > price) break;
        order& best = level->second.front();    // oldest order at that price

        int64_t traded = min(quantity, best.quantity);
        quantity -= traded;
        best.quantity -= traded;
        trades.push_back({best.price, traded});

        if (best.quantity == 0) level->second.pop_front();
        if (level->second.empty()) sell.erase(level);
    }
    if (quantity > 0) add_buy(price, quantity);
    return trades;
}

vector<Trade> orderbook::trade_sell(int64_t price, int64_t quantity) {
    vector<Trade> trades;
    while (quantity > 0 && !buy.empty()) {
        auto level = buy.begin();               // highest buy price
        if (level->first < price) break;
        order& best = level->second.front();

        int64_t traded = min(quantity, best.quantity);
        quantity -= traded;
        best.quantity -= traded;
        trades.push_back({best.price, traded});

        if (best.quantity == 0) level->second.pop_front();
        if (level->second.empty()) buy.erase(level);
    }
    if (quantity > 0) add_sell(price, quantity);
    return trades;
}

void orderbook::add_buy(int64_t price, int64_t quantity) {
    buy[price].emplace_back(price, quantity);
}

void orderbook::add_sell(int64_t price, int64_t quantity) {
    sell[price].emplace_back(price, quantity);
}

void orderbook::print_order_book() {
    for (const auto& [price, orders] : buy)
        for (const order& o : orders)
            cout << price << " " << o.quantity << " ";
    cout << endl;
    for (const auto& [price, orders] : sell)
        for (const order& o : orders)
            cout << price << " " << o.quantity << " ";
    cout << endl;
}

pair<float, float> orderbook::get_ask_and_quantity() {
    if (sell.empty()) return {0, 0};
    const order& o = sell.begin()->second.front();
    return {o.price, o.quantity};
}

pair<float, float> orderbook::get_bid_and_quantity() {
    if (buy.empty()) return {0, 0};
    const order& o = buy.begin()->second.front();
    return {o.price, o.quantity};
}

float orderbook::spread() {
    if (buy.empty() || sell.empty()) return 0;
    return sell.begin()->first - buy.begin()->first;
}

float orderbook::midprice() {
    if (buy.empty() || sell.empty()) return 0;
    return (sell.begin()->first + buy.begin()->first) / 2.0f;
}