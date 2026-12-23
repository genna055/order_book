#include <iostream>
#include "orderbook.h"
#include <chrono>
using namespace std;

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
    cout<<"midprice: "<<book.midprice()<<endl;
    cout<<book.get_ask()<<" "<<book.get_bid();

}