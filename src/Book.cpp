#include "../include/Book.h"

void Book::add_order(long long int id, bool is_buy, long long int price, long long int quantity)
{
    Order *new_order = free_list_head;
    free_list_head = free_list_head->next;

    new_order->id = id;
    new_order->is_buy = is_buy;
    new_order->price = price;
    new_order->quantity = quantity;
    new_order->timestamp = std::chrono::system_clock::now();

    if (is_buy)
    {
        std::map<long long, Limit *, std::greater<long long>>::iterator it = bid.find(new_order->price);
        if (it == bid.end())
        {
            Limit* new_limit = new Limit{price, 0, 0, new_order, nullptr};
    bid[new_order->price] = new_limit;
    new_order->parent_limit = new_limit;
        }
        else{
            new_order->parent_limit = it->second;
        }
    }
    else
    {
        std::map<long long, Limit *>::iterator it = ask.find(new_order->price);
        if (it == ask.end())
        {
            Limit* new_limit = new Limit{price, 0, 0, new_order, nullptr};
            ask[new_order->price] = new_limit;
            new_order->parent_limit = new_limit;
        }
        else{
            new_order->parent_limit = it->second;
        }
    }

    new_order->prev = new_order->parent_limit->tail;
    new_order->parent_limit->tail = new_order;
    if (new_order->prev != nullptr)
    {
        new_order->prev->next = new_order;
    }
    new_order->next = nullptr;

    order_map[id] = new_order;
    new_order->parent_limit->total_volume += quantity;
    ++new_order->parent_limit->order_count;
}

Book::Book()
{
    orders.resize(POOL_SIZE);

    for (int i = 1; i < POOL_SIZE; ++i)
    {
        orders[i - 1].next = &orders[i];
    }

    free_list_head = &orders[0];
}