#ifndef ORDERBOOK_H
#define ORDERBOOK_H

#include <map>
#include <deque>
#include "Order.h"

class OrderBook
{
private:
    std::map<long long int, std::deque<Order>, std::greater<long long int>> bids;
    std::map<long long int, std::deque<Order>> asks;

public:
    void addOrder(Order &order);

    void printOrderBook();
};

#endif