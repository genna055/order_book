#pragma once
#include <chrono>
#include <cstdint>
#include <deque>

struct order {
    float price;
    std::chrono::year_month_day date;
    std::int64_t quantity;

    order(float price, int y, unsigned m, unsigned d, std::int64_t qty)
        : price(price),
          date{std::chrono::year{y}, std::chrono::month{m}, std::chrono::day{d}},
          quantity(qty) {}
};

class orderbook {
private:
    float spred, bid, ask;
    std::deque<order> buy, sell;

public:
    void add_buy(float price, int aa, int mm, int gg, int quantity);
    void add_sell(float price, int aa, int mm, int gg, int quantity);
    void print_order_book();
    float spread();
    float  midprice();
    float  get_ask();
    float get_bid();
};