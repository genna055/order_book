//
// Created by Lorenzo Gennari on 25/12/26.
//

#include "bench.h"

#include <algorithm>
#include <chrono>
#include <iostream>
#include <random>
#include <vector>
#include "orderbook.h"

struct Request { bool isBuy; int price; int quantity; };

// Same seed = same orders in every run, so old and new versions are comparable
std::vector<Request> makeOrders(int n) {
    std::mt19937 rng(42);
    std::uniform_int_distribution<int> side(0, 1), price(9950, 10050), qty(1, 100);
    std::vector<Request> orders;
    for (int i = 0; i < n; i++)
        orders.push_back({side(rng) == 1, price(rng), qty(rng)});
    return orders;
}

void run(int depth, const std::vector<Request>& orders) {
    using Clock = std::chrono::steady_clock;
    orderbook book;
    // Fill the book first (not timed). These orders do not cross.
    for (int i = 0; i < depth; i++) {
        book.trade_buy(9900 - i % 100, 10);
        book.trade_sell(10100 + i % 100, 10);
    }

    std::vector<long long> ns;
    ns.reserve(orders.size());
    for (const Request& r : orders) {
        auto start = Clock::now();
        if (r.isBuy) book.trade_buy(r.price, r.quantity);
        else         book.trade_sell(r.price, r.quantity);
        auto end = Clock::now();
        ns.push_back(std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count());
    }

    long long total = 0;
    for (long long t : ns) total += t;
    std::sort(ns.begin(), ns.end());
    std::cout << "depth " << depth
              << " | mean " << total / ns.size()
              << " ns | p50 " << ns[ns.size() / 2]
              << " | p99 " << ns[ns.size() * 99 / 100]
              << " | p99.9 " << ns[ns.size() * 999 / 1000] << '\n';
}

int main() {
    const auto orders = makeOrders(100000);
    for (int depth : {100, 1000, 10000})
        for (int rep = 0; rep < 3; rep++)
            run(depth, orders);
}