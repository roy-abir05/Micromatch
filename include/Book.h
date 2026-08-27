#pragma once

#include "Order.h"
#include "Limit.h"
#include <vector>
#include <map>
#include <unordered_map>

#define POOL_SIZE 1000000

struct Book
{
    std::vector<Order> orders;
    Order *free_list_head{nullptr};
    std::map<long long int, Limit *> ask;
    std::map<long long int, Limit *, std::greater<long long int>> bid;
    std::unordered_map<long long int, Order *> order_map;
    Limit *highest_bid{nullptr};
    Limit *lowest_ask{nullptr};

    Book();
    void add_order(long long int id, bool is_buy, long long int price, long long int quantity);
    void cancel_order(long long int id);
};