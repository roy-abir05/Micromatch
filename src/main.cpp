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

int main()
{
    OrderBook book;
    std::string command;
    int orderId = 1;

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