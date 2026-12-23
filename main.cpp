#include <iostream>
#include <vector>
#include <deque>
#include <chrono>
#include <cstdint>

#include "orderbook.h"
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
}