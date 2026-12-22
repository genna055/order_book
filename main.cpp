#include <iostream>
#include<vector>
#include<bits/stdc++.h>
using namespace std;



class orderbook {
private:
    deque<float> buy,sell;

public:

    void add_buy(float price) {
        buy.push_back(price);
    }
    void add_sell(float price) {
        sell.push_back(price);
    }
    void print_order_book() {
        for (float b: buy) {
            cout<<" "<<b;
        }
        cout<<endl;
        for (float b: sell) {
            cout<<" "<<b;
        }

    }


};

struct order {
    int aa, mm, gg;
    long int quantity;

    order(int aa, int mm, int gg, long int quantity)
        : aa(aa), mm(mm), gg(gg), quantity(quantity) {}
};


// TIP To <b>Run</b> code, press <shortcut actionId="Run"/> or click the <icon src="AllIcons.Actions.Execute"/> icon in the gutter.

int main() {// TIP Press <shortcut actionId="RenameElement"/> when your caret is at the <b>lang</b> variable name to see how CLion can help you rename it.
    orderbook book;
    for (int i=0;i<10;i++) {
        book.add_buy(1);
    }
    for (int i=0;i<10;i++) {
        book.add_sell(2);
    }
     book.print_order_book();


}