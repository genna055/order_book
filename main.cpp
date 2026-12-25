#include <iostream>
#include "orderbook.h"

int main() {
    orderbook ob;

    std::cout << "--- Adding initial orders ---\n";
    ob.add_buy(99.0f, 10);
    ob.add_buy(100.0f, 5);
    ob.add_sell(101.0f, 8);
    ob.add_sell(103.0f, 12);
    ob.print_order_book();

    std::cout << "Spread: " << ob.spread() << "\n";
    std::cout << "Midprice: " << ob.midprice() << "\n";

    auto ask = ob.get_ask_and_quantity();
    auto bid = ob.get_bid_and_quantity();
    std::cout << "Best ask: " << ask.first << " (qty: " << ask.second << ")\n";
    std::cout << "Best bid: " << bid.first << " (qty: " << bid.second << ")\n";

    std::cout << "\n--- Testing trade_buy ---\n";
    ob.trade_buy(101.5f, 4);
    ob.print_order_book();

    std::cout << "\n--- Testing trade_sell ---\n";
    ob.trade_sell(99.5f, 3);
    ob.print_order_book();

    return 0;
}