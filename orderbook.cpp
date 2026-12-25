#include <algorithm>
#include <iostream>
#include "orderbook.h"
using namespace std;

vector<Trade> orderbook::trade_buy(int64_t price, int64_t quantity) {
    vector<Trade> trades;
    while (quantity > 0 && !sell.empty()) { //facciamo che il tuo limite è 102, l algorimto magari all inizo trova 5 da 100, e esegue, poi continua ad esmepio 101 ec ecc fino al tuo limit
        auto level = sell.begin();
        if (level->first > price) break;
        order& best = level->second.front();

        int64_t traded = min(quantity, best.quantity);
        quantity -= traded;
        best.quantity -= traded;
        trades.push_back({best.price, traded});

        if (best.quantity == 0) {
            index.erase(best.id);
            level->second.pop_front();
        }
        if (level->second.empty()) sell.erase(level);
    }
    if (quantity > 0) add_buy(price, quantity);
    return trades;
}

vector<Trade> orderbook::trade_sell(int64_t price, int64_t quantity) {
    vector<Trade> trades;
    while (quantity > 0 && !buy.empty()) {
        auto level = buy.begin();
        if (level->first < price) break;
        order& best = level->second.front();

        int64_t traded = min(quantity, best.quantity);
        quantity -= traded;
        best.quantity -= traded;
        trades.push_back({best.price, traded});

        if (best.quantity == 0) {
            index.erase(best.id);           // ← ADD
            level->second.pop_front();
        }
        if (level->second.empty()) buy.erase(level);
    }
    if (quantity > 0) add_sell(price, quantity);
    return trades;
}


int64_t orderbook::add_buy(int64_t price, int64_t quantity) {
    int64_t id = next_id++;
    order o(price, quantity);
    o.id = id;
    buy[price].push_back(o);
    index[id] = {true, price};
    return id;
}

int64_t orderbook::add_sell(int64_t price, int64_t quantity) {
    int64_t id = next_id++;
    order o(price, quantity);
    o.id = id;
    sell[price].push_back(o);
    index[id] = {false, price};
    return id;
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

int64_t orderbook::spread() {
    if (buy.empty() || sell.empty()) return 0;
    return sell.begin()->first - buy.begin()->first;
}

int64_t orderbook::midprice() {
    if (buy.empty() || sell.empty()) return 0;
    return (sell.begin()->first + buy.begin()->first) / 2.0f;
}
bool orderbook::cancel(int64_t id) {
    auto hit = index.find(id);
    if (hit == index.end()) return false;

    bool    is_buy = hit->second.first;
    int64_t price  = hit->second.second;
    index.erase(hit);

    if (is_buy) {
        auto level = buy.find(price);
        if (level == buy.end()) return false;
        auto& dq = level->second;
        for (auto it = dq.begin(); it != dq.end(); ++it) {
            if (it->id == id) {
                dq.erase(it);
                if (dq.empty()) buy.erase(level);
                return true;
            }
        }
    } else {
        auto level = sell.find(price);
        if (level == sell.end()) return false;
        auto& dq = level->second;
        for (auto it = dq.begin(); it != dq.end(); ++it) {
            if (it->id == id) {
                dq.erase(it);
                if (dq.empty()) sell.erase(level);
                return true;
            }
        }
    }
    return false;
}
void orderbook::print_order_book() {
    cout << "BUY :";
    for (const auto& [price, orders] : buy)
        for (const order& o : orders)
            cout << "  [" << price << " id=" << o.id << " qty=" << o.quantity << "]";
    cout << endl;
    cout << "SELL:";
    for (const auto& [price, orders] : sell)
        for (const order& o : orders)
            cout << "  [" << price << " id=" << o.id << " qty=" << o.quantity << "]";
    cout << endl;
}
