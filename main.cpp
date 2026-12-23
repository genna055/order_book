#include <iostream>
#include <vector>
#include <deque>
#include <chrono>
#include <cstdint>
using namespace std;

struct order {
    float price;
    std::chrono::year_month_day date;
    int64_t quantity;

    order(float price, int y, unsigned m, unsigned d, std::int64_t qty)
        : price(price),
          date{std::chrono::year{y}, std::chrono::month{m}, std::chrono::day{d}},
          quantity(qty) {}
};

class orderbook {
private:
    float spred,bid,ask;
    deque<order> buy,sell;

public:

    void add_buy(float price, int aa, int mm, int gg, int quantity) {
        using namespace std::chrono;
        buy.emplace_back(price, aa, static_cast<unsigned>(mm), static_cast<unsigned>(gg),
            static_cast<std::int64_t>(quantity));
    }
    void add_sell(float price,int aa,int mm,int gg,int quantity) {
        sell.emplace_back(price,aa,mm,gg,quantity);
    }
    void print_order_book() {
        for (order b: buy) {
            cout<<" "<<int(b.date.year())<<" "<<unsigned(b.date.day())<<" "<<unsigned(b.date.month())<<" "<<b.price<<" "<<b.quantity<<" ";
        }
        cout<<endl;
        for (order b: sell) {
            cout<<" "<<int(b.date.year())<<" "<<unsigned(b.date.day())<<" "<<unsigned(b.date.month())<<" "<<b.price<<" "<<b.quantity<<" ";
        }
        cout<<endl;
    }
    float spread() {
        if (buy.empty() || sell.empty())
            return 0;
        bid=buy[0].price;
        for (size_t i=0;i<buy.size();i++)
            if (buy[i].price>bid)
                bid=buy[i].price;
        ask=sell[0].price;
        for (size_t i=0;i<sell.size();i++)
            if (sell[i].price<ask)
                ask=sell[i].price;
        spred=ask-bid;
        return spred;
    }
};

int main() {
    orderbook book;
    for (int i=0;i<10;i++) {
        book.add_buy(1, 2026, 12, 23, 5);
    }
    for (int i=0;i<10;i++) {
        book.add_sell(2, 2026, 12, 23, 5);
    }
    book.print_order_book();
    cout<<"Spread: "<<book.spread()<<endl;
}