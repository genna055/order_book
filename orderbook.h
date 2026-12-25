#pragma once
#include <cstdint>
#include <deque>
#include <functional>
#include <map>
#include <utility>
#include <vector>

struct order {
    std::int64_t price;
    std::int64_t quantity;
    std::int64_t id = 0;
    order(std::int64_t price, std::int64_t qty) : price(price), quantity(qty) {}
};

struct Trade {
    std::int64_t price;
    std::int64_t quantity;
};

class orderbook {
private:
    // begin() is always the best price on both sides
    std::map<std::int64_t, std::deque<order>, std::greater<std::int64_t>> buy; // highest first
    std::map<std::int64_t, std::deque<order>> sell;                            // lowest first

public:
    void print_order_book();
    float spread();
    float midprice();
    std::pair<float, float> get_ask_and_quantity();
    std::pair<float, float> get_bid_and_quantity();
    std::vector<Trade> trade_buy(std::int64_t price, std::int64_t quantity);
    std::vector<Trade> trade_sell(std::int64_t price, std::int64_t quantity);
    void add_buy(std::int64_t price, std::int64_t quantity);
    void add_sell(std::int64_t price, std::int64_t quantity);
};