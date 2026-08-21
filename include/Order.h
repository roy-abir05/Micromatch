#pragma once

#include <chrono>

struct Limit;

struct Order{
    long long int id;
    bool is_buy;
    long long int price;
    long long int quantity;
    std::chrono::system_clock::time_point timestamp;

    Order* prev{nullptr};
    Order* next{nullptr};

    Limit* parent_limit{nullptr};
};