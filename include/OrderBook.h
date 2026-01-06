#ifndef ORDERBOOK_H
#define ORDERBOOK_H

#include <map>
#include <vector>
#include "Order.h"

class OrderBook {
    private:
        std::map<long long int, std::vector<Order>, std::greater<long long int>> bids;
        std::map<long long int, std::vector<Order>> asks;

    public:
        void addOrder(Order& order);

        void matchOrders();

        void printOrderBook();
};

#endif