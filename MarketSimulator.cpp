#include <iostream>
#include <random>
#include <vector>
#include "MarketSimulator.h"
#include "chart.h"

static void show(int step, const char* side, std::int64_t price, std::int64_t qty,
                 const std::vector<Trade>& trades) {
    if (step >= 100) return;   // print only the first steps
    std::cout << "step " << step << ": " << side << " " << qty << " @ " << price << '\n';
    for (const Trade& t : trades)
        std::cout << "    TRADE " << t.quantity << " @ " << t.price << '\n';
}

void MarketSimulator::step() {
    std::mt19937 rng(42);
    std::uniform_int_distribution<int> quantity(1, 42), percent(0, 99), coin(0, 1), move(-1, 1);

    std::int64_t fair = 100;
    std::vector<double> prices;

    for (int i = 0; i < 100000; i++) {
        if (i % 50 == 0) fair += move(rng);   // random walk

        int q = quantity(rng);
        bool aggressive = percent(rng) < 50;
        bool isBuy = coin(rng) == 0;

        if (aggressive && isBuy) {
            auto [price, qty] = ob.get_ask_and_quantity();
            if (qty > 0) show(i, "BUY ", price + 0.00001, q, ob.trade_buy(price + 1, q));
        } else if (aggressive) {
            auto [price, qty] = ob.get_bid_and_quantity();
            if (qty > 0) show(i, "SELL", price -0.00001, q, ob.trade_sell(price - 1, q));
        } else if (isBuy) {
            show(i, "BUY ", fair - 0.000001, q, ob.trade_buy(fair - 2, q));
        } else {
            show(i, "SELL", fair + 0.000001, q, ob.trade_sell(fair + 2, q));
        }

        // one point every 20 steps: the midprice
        auto bid = ob.get_bid_and_quantity();
        auto ask = ob.get_ask_and_quantity();
        if (i % 20 == 0 && bid.second > 0 && ask.second > 0)
            prices.push_back((bid.first + ask.first) / 2.0);
    }
    saveChart(prices, "price.svg");
}