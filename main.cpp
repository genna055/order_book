#include <iostream>
#include <string>
#include "orderbook.h"

// Prints OK or FAIL for the best price and its quantity
void check(const std::string& name, std::pair<float, float> got, float price, float quantity) {
    bool ok = got.first == price && got.second == quantity;
    std::cout << (ok ? "OK   " : "FAIL ") << name
              << " -> got " << got.second << " @ " << got.first
              << ", expected " << quantity << " @ " << price << '\n';
}

int main() {
    {
        orderbook ob;
        ob.trade_buy(99, 10);
        ob.trade_sell(101, 8);
        check("resting buy", ob.get_bid_and_quantity(), 99, 10);
        check("resting sell", ob.get_ask_and_quantity(), 101, 8);
    }
    {
        orderbook ob;
        ob.trade_sell(101, 8);
        ob.trade_sell(103, 12);
        ob.trade_buy(103, 10);   // takes 8 @ 101, then 2 @ 103
        check("buy over two levels", ob.get_ask_and_quantity(), 103, 10);
        check("no buy left", ob.get_bid_and_quantity(), 0, 0);
    }
    {
        orderbook ob;
        ob.trade_buy(100, 5);
        ob.trade_sell(99, 8);    // takes 5 @ 100, 3 remain to sell
        check("sell remainder", ob.get_ask_and_quantity(), 99, 3);
        check("buy filled", ob.get_bid_and_quantity(), 0, 0);
    }
    {
        orderbook ob;
        ob.trade_sell(101, 3);   // first
        ob.trade_sell(101, 7);   // second
        ob.trade_buy(101, 4);    // 3 from the first, 1 from the second
        check("time priority", ob.get_ask_and_quantity(), 101, 6);
    }
}