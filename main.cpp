#include <iostream>
#include <sstream>
#include <string>

#include "MarketSimulator.h"
#include "orderbook.h"

using namespace std;

static void print_trades(const vector<Trade>& trades) {
    if (trades.empty()) { cout << "  (no trades)\n"; return; }
    for (const auto& t : trades)
        cout << "  trade: " << t.quantity << " @ " << t.price << "\n";
}

static void print_help() {
    cout << "  BUY  <price> <qty>   submit a buy  (matches first, rests remainder)\n"
         << "  SELL <price> <qty>   submit a sell (matches first, rests remainder)\n"
         << "  CANCEL <id>          cancel a resting order by id\n"
         << "  PRINT                show the order book\n"
         << "  BID | ASK            top of book\n"
         << "  SPREAD | MID         spread / midprice\n"
         << "  HELP | QUIT\n";
}

/*int main() {
    orderbook ob;
    cout << "order book ready. type HELP, or e.g. BUY 100 5 / SELL 101 3 / PRINT / QUIT\n";

    string line;
    while (getline(cin, line)) {
        istringstream iss(line);
        string cmd;
        if (!(iss >> cmd)) continue;
        for (auto& c : cmd) c = static_cast<char>(toupper(c));

        if (cmd == "QUIT" || cmd == "EXIT" || cmd == "Q") break;

        if (cmd == "HELP") { print_help(); continue; }

        if (cmd == "PRINT") { ob.print_order_book(); continue; }

        if (cmd == "BID") {
            auto [p, q] = ob.get_bid_and_quantity();
            cout << "  bid " << p << " x " << q << "\n";
            continue;
        }
        if (cmd == "ASK") {
            auto [p, q] = ob.get_ask_and_quantity();
            cout << "  ask " << p << " x " << q << "\n";
            continue;
        }
        if (cmd == "SPREAD") { cout << "  spread " << ob.spread() << "\n"; continue; }
        if (cmd == "MID")    { cout << "  mid "    << ob.midprice() << "\n"; continue; }

        if (cmd == "BUY" || cmd == "SELL") {
            int64_t price, qty;
            if (!(iss >> price >> qty)) {
                cout << "  usage: " << cmd << " <price> <qty>\n";
                continue;
            }
            int64_t before = ob.next_order_id();
            auto trades = (cmd == "BUY") ? ob.trade_buy(price, qty)
                                         : ob.trade_sell(price, qty);
            print_trades(trades);
            if (ob.next_order_id() > before)
                cout << "  resting order id=" << (ob.next_order_id() - 1) << "\n";
            else
                cout << "  fully filled, nothing rested\n";
            continue;
        }

        if (cmd == "CANCEL") {
            int64_t id;
            if (!(iss >> id)) { cout << "  usage: CANCEL <id>\n"; continue; }
            if (ob.cancel(id)) cout << "  cancelled id=" << id << "\n";
            else               cout << "  cancel failed (no such id)\n";
            continue;
        }

        cout << "  unknown command: " << cmd << " (try HELP)\n";
    }
    return 0;

    */

    int main() {
        orderbook book;
        MarketSimulator sim(book);
        sim.step();

        auto [bid, bidQty] = book.get_bid_and_quantity();
        auto [ask, askQty] = book.get_ask_and_quantity();

        std::cout << "Best bid: " << bidQty << " @ " << bid << '\n';
        std::cout << "Best ask: " << askQty << " @ " << ask << '\n';

        if (bidQty > 0 && askQty > 0 && bid >= ask)
            std::cout << "FAIL: the book is crossed\n";
        else
            std::cout << "OK: the book is not crossed\n";
    }
