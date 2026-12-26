#pragma once
#include <cstdint>
#include <deque>
#include <functional>
#include <map>
#include <unordered_map>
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
    std::int64_t makerId;
};

class orderbook {
private:
    std::map<std::int64_t, std::deque<order>, std::greater<std::int64_t>> buy;
    std::map<std::int64_t, std::deque<order>> sell;


    std::unordered_map<std::int64_t, std::pair<bool, std::int64_t>> index; // id -> (is_buy, price)
    std::int64_t next_id = 1;
    std::int64_t add_buy(std::int64_t price, std::int64_t quantity);   // ← return the id
    std::int64_t add_sell(std::int64_t price, std::int64_t quantity);


public:
    void print_order_book();
    int64_t spread();
     float midprice();
    std::pair<float, float> get_ask_and_quantity();

    std::pair<float, float> get_bid_and_quantity();
    std::vector<Trade> trade_buy(std::int64_t price, std::int64_t quantity);
    std::vector<Trade> trade_sell(std::int64_t price, std::int64_t quantity);

    std::int64_t next_order_id() const { return next_id; }
    bool cancel(std::int64_t id);

};