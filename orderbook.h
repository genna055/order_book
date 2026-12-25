#pragma once
#include <chrono>
#include <cstdint>
#include <deque>
#include <utility>

struct order {
    float price;
    std::chrono::year_month_day date;
    std::int64_t quantity;

    order(float price, std::int64_t qty)
        : price(price),
         // date{std::chrono::year{y}, std::chrono::month{m}, std::chrono::day{d}},
          quantity(qty) {}
};

class orderbook {
private:
    float spred, bid, ask,lastprice;
    std::deque<order> buy, sell;



public:
  void add_buy(float price,int64_t quantity);
    void trade_buy(float price,int64_t quantity);
    void add_sell(float price,int64_t quantity);
    void trade_sell(float price,int64_t quantity);
    void print_order_book();
    float spread();
    float  midprice();

    std::pair<float,float>  get_ask_and_quantity();

    std::pair<float,float> get_bid_and_quantity();
};