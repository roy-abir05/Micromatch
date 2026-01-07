#include "../include/OrderBook.h"
#include <algorithm>
#include <deque>
#include <iostream>

template <typename BookType>
void matchOrders(Order &incoming, BookType &book)
{
    while (incoming.quantity > 0 && !book.empty())
    {
        auto it = book.begin();
        Order &existingOrder = it->second.front();

        if (incoming.type == OrderType::BUY && existingOrder.price > incoming.price)
            break;
        if (incoming.type == OrderType::SELL && existingOrder.price < incoming.price)
            break;

        int tradeQty = std::min(incoming.quantity, existingOrder.quantity);

#ifndef BENCHMARK_MODE
        std::cout << "  [EXEC] Trade: " << tradeQty << " @ " << existingOrder.price << std::endl;
#endif

        incoming.quantity -= tradeQty;
        existingOrder.quantity -= tradeQty;
        if (existingOrder.quantity == 0)
        {
            it->second.pop_front();
            if (it->second.empty())
            {
                book.erase(it);
            }
        }
    }
}

void OrderBook::addOrder(Order &order)
{
    if (order.type == OrderType::BUY)
    {
        matchOrders(order, asks);
        if (order.quantity > 0)
        {
            bids[order.price].push_back(order);
        }
    }
    else
    {
        matchOrders(order, bids);
        if (order.quantity > 0)
        {
            asks[order.price].push_back(order);
        }
    }
}

void OrderBook::printOrderBook()
{
    std::cout << "\n--- ORDER BOOK ---\n";
    std::cout << "ASKS (Sellers):\n";
    for (auto it = asks.rbegin(); it != asks.rend(); ++it)
    {
        for (const auto &i : it->second)
        {
            std::cout << i.price << " x " << i.quantity << std::endl;
        }
    }

    std::cout << "------------------\n";

    std::cout << "BIDS (Buyers):\n";

    for (const auto &it : bids)
    {
        for (const auto &i : it.second)
        {
            std::cout << i.price << " x " << i.quantity << std::endl;
        }
    }
}