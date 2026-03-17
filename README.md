# MicroMatch: Low-Latency Order Matching Engine

A high-performance Limit Order Book (LOB) implementation in C++ designed to simulate the matching logic of modern equity exchanges.

## Key Features

- **Price-Time Priority:** Matches orders based on best price, then FIFO logic.
- **Efficient Data Structures:**
  - `std::map`: Used for Price Levels to keep the book sorted ($O(\log N)$ insertion/deletion).
  - Utilizes a `std::unordered_map<OrderID, OrderIterator>` to provide $O(1)$ time complexity for order cancellations and modifications, bypassing the need for a linear search through the book
  - `std::deque`: Used for Order Queues to enable $O(1)$ front-of-queue execution.
- **Support for Order Types:**
  - Limit Orders (Good-Till-Cancelled)
  - Market Order simulation (via aggressive Limit pricing)
- **Maker-Taker Execution:** Prevents book crossing by executing at the resting (Maker) price.

## Performance Benchmarks

Tested on AMD Ryzen 5 5500U (12) @ 2.10 GHz, Single-Threaded:

- **Throughput:** ~12.3 Million orders/second
- **Latency:** ~80 nanoseconds per order
- **Conditions:** 1,000,000 randomized orders, 64-bit price range ($10^{15}$), mixed Buy/Sell operations.

## Complexity Analysis

| Operation       | Time Complexity  | Logic                                        |
| --------------- | ---------------- | -------------------------------------------- |
| **Add Order**   | $O(\log M)$      | $M$ = Number of Price Levels (Map insertion) |
| **Match Order** | $O(1)$ amortized | Best price is always at `.begin()`           |
| **Cancel/Fill** | $O(1)$           | `std::deque::pop_front()`                    |

## Build & Run

**Requirements:** `g++` (C++17 standard)

```bash
# Build the engine using the optimized Makefile
make

# Run the simulation
./market_engine
```
