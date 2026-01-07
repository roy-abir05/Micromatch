#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include "../include/OrderBook.h"

void printHelp()
{
    std::cout << "Commands:\n"
              << "  buy <quantity> <price>   (e.g., buy 10 100)\n"
              << "  sell <quantity> <price>  (e.g., sell 10 120)\n"
              << "  print                    (Show the Order Book)\n"
              << "  exit                     (Quit)\n";
}

void runBenchmark(int count)
{
    std::cout << "\n[BENCHMARK] Generating " << count << " random orders..." << std::endl;

    // 1. Pre-generate orders to avoid measuring RNG time
    std::vector<Order> orders;
    orders.reserve(count);

    for (int i = 0; i < count; ++i)
    {
        // Randomize Buy/Sell, Price (90-110), Quantity (1-100)
        OrderType type = (rand() % 2 == 0) ? OrderType::BUY : OrderType::SELL;
        long long int price = 1e15 + (rand() % (long long int)5e14);
        int qty = 1 + (rand() % 1000000000);
        orders.emplace_back(i, type, price, qty);
    }

    OrderBook book; // Create a fresh book for the test

    std::cout << "[BENCHMARK] Starting execution..." << std::endl;

    // 2. Start Timer
    auto start = std::chrono::high_resolution_clock::now();

    // 3. BLAST OFF
    for (Order &o : orders)
    {
        book.addOrder(o);
    }

    // 4. Stop Timer
    auto end = std::chrono::high_resolution_clock::now();

    // 5. Calculate Stats
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    double seconds = duration.count() / 1000000.0;
    double ops = count / seconds;

    std::cout << "\n--------------------------------------------------\n";
    std::cout << "  Execution Time: " << duration.count() << " microseconds\n";
    std::cout << "  Throughput:     " << (int)ops << " orders/second\n";
    std::cout << "  Avg Latency:    " << (duration.count() / (double)count) << " microseconds/order\n";
    std::cout << "--------------------------------------------------\n";
}

int main()
{
    OrderBook book;
    std::string command;
    int orderId = 1;

    // Seed random for benchmark
    srand(time(0));

    std::cout << "MicroMatch Exchange initialized.\nType 'help' for commands.\n";

    while (true)
    {
        std::cout << "> ";
        if (!(std::cin >> command))
            break; // Handle Ctrl+D or EOF

        if (command == "exit")
        {
            break;
        }
        else if (command == "print")
        {
            book.printOrderBook();
        }
        else if (command == "help")
        {
            printHelp();
        }
        else if (command == "buy" || command == "sell")
        {
            int quantity;
            long long price;

            // Basic input validation
            if (std::cin >> quantity >> price)
            {
                OrderType type = (command == "buy") ? OrderType::BUY : OrderType::SELL;
                Order order(orderId++, type, price, quantity);
                book.addOrder(order);
            }
            else
            {
                std::cout << "Invalid format. Usage: " << command << " <quantity> <price>\n";
                // Clear error flags and ignore bad input
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
        }
        else if (command == "benchmark")
        {
            int count;
            if (std::cin >> count)
            {
                runBenchmark(count);
            }
            else
            {
                std::cout << "Invalid count.\n";
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
        }
        else
        {
            std::cout << "Unknown command. Type 'help'.\n";
            // Consume remainder of line to reset the prompt
            std::string dummy;
            std::getline(std::cin, dummy);
        }
    }

    return 0;
}