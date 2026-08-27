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
            Limit *new_limit = new Limit{price, 0, 0, new_order, nullptr};
            bid[new_order->price] = new_limit;
            new_order->parent_limit = new_limit;
        }
        else
        {
            new_order->parent_limit = it->second;
        }

        if (highest_bid == nullptr || highest_bid->price < price)
            highest_bid = new_order->parent_limit;
    }
    else
    {
        std::map<long long, Limit *>::iterator it = ask.find(new_order->price);
        if (it == ask.end())
        {
            Limit *new_limit = new Limit{price, 0, 0, new_order, nullptr};
            ask[new_order->price] = new_limit;
            new_order->parent_limit = new_limit;
        }
        else
        {
            new_order->parent_limit = it->second;
        }

        if (lowest_ask == nullptr || lowest_ask->price > price)
            lowest_ask = new_order->parent_limit;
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

void Book::cancel_order(long long int id)
{
    auto it = order_map.find(id);
    if (it == order_map.end())
        return;

    Order *order = it->second;

    order->parent_limit->total_volume -= order->quantity;
    --order->parent_limit->order_count;

    if (order->parent_limit->head == order)
    {
        order->parent_limit->head = order->next;
        if (order->next == nullptr)
        {
            if (order->is_buy)
            {
                bid.erase(order->price);
                if (order->parent_limit == highest_bid)
                    highest_bid = bid.size() > 0 ? bid.begin()->second : nullptr;
            }
            else
            {
                ask.erase(order->price);
                if (order->parent_limit == lowest_ask)
                    lowest_ask = ask.size() > 0 ? ask.begin()->second : nullptr;
            }

            delete order->parent_limit;
        }
    }
    else if (order->parent_limit->tail == order)
    {
        order->parent_limit->tail = order->prev;
    }

    if (order->prev != nullptr)
        order->prev->next = order->next;
    if (order->next != nullptr)
        order->next->prev = order->prev;

    order_map.erase(id);

    order->next = free_list_head;
    free_list_head = order;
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