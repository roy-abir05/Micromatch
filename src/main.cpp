#include <iostream>
#include "../include/OrderBook.h"

int main() {
    OrderBook book;

    // 1. Setup the Market (Sellers are waiting)
    std::cout << "[1] Adding Sellers..." << std::endl;
    Order o1(1, OrderType::SELL, 100, 10); // Sell 10 @ $100
    Order o2(2, OrderType::SELL, 102, 20); // Sell 20 @ $102
    book.addOrder(o1);
    book.addOrder(o2);

    book.printOrderBook();

    // 2. The Aggressor Arrives
    // A Buyer wants 15 shares and is willing to pay up to $105.
    // Logic: He should get 10 shares @ $100 (Best Price), then 5 shares @ $102.
    std::cout << "\n[2] Incoming Aggressive BUY (15 @ 105)..." << std::endl;
    Order o3(3, OrderType::BUY, 105, 15); 
    book.addOrder(o3);

    // 3. Final State
    std::cout << "\n[3] Final Book State:" << std::endl;
    book.printOrderBook();

    return 0;
}