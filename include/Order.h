#ifndef ORDER_H
#define ORDER_H

#include <chrono>

enum class OrderType {
    BUY,
    SELL
};

struct Order{
    int id;
    OrderType type;
    long long int price;
    int quantity;
    std::chrono::system_clock::time_point timestamp;

    Order(int _id, OrderType _type, long long int _price, int _quantity)
        : id(_id), type(_type), price(_price), quantity(_quantity) {
            timestamp = std::chrono::system_clock::now();
    }
};

#endif