//
// Created by Lorenzo Gennari on 23/12/26.
//

#ifndef ORDER_BOOK_ORDERBOOK_H
#define ORDER_BOOK_ORDERBOOK_H

struct order {
public:
    order(float price, int y, unsigned m, unsigned d, std::int64_t qty);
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
};



#endif //ORDER_BOOK_ORDERBOOK_H
