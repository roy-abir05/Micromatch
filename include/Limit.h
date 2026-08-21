#pragma once

struct Order;

struct Limit{

    long long int price;
    long long int total_volume{0};
    long long int order_count{0};

    Order* head{nullptr};
    Order* tail{nullptr};

    Limit* parent{nullptr};
    Limit* left_child{nullptr};
    Limit* right_child{nullptr};
};