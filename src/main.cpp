#include "core/memory_pool.hpp"
#include <iostream>
#include <cstdint>

struct Order {
    uint64_t order_id;
    uint32_t quantity;
    double price;
    char side;
};

int main() {
    std:: cout << " ZeroHeap Engine Warmup " << std::endl;

    zeroheap::core::MemoryPool order_pool(sizeof(Order), 3);

    void* mem1 = order_pool.allocate();
    void* mem2 = order_pool.allocate();
    void* mem3 = order_pool.allocate();

    Order* order1 = new (mem1) Order{1001, 50, 150.25, 'B'};
    Order* order2 = new (mem2) Order{1002, 30, 200.75, 'S'};
    Order* order3 = new (mem3) Order{1003, 75, 175.50, 'B'};

    std::cout << "Allocated Order 1 ID: " << order1->order_id << " at memory address: " << order1 << std::endl;
    std::cout << "Allocated Order 2 ID: " << order2->order_id << " at memory address: " << order2 << std::endl;
    std::cout << "Allocated Order 3 ID: " << order3->order_id << " at memory address: " << order3 << std::endl;

    try {
        std::cout << "Attempting to allocate a fourth order (should fail)..." << std::endl;
        void* mem4 = order_pool.allocate();
        (void)mem4;
    } catch (const std::bad_alloc& e) {
        std::cout << "Success! Pool blocked overflow as expected: " << e.what() << std::endl;
    }

    std::cout << "Deallocating Order 2 to free up a slot..." << std::endl;
    order_pool.deallocate(mem2);

    void* mem5 = order_pool.allocate();
    Order* order5 = new (mem5) Order{1005, 60, 180.00, 'B'};
    std::cout << "Allocated New Order 5 at recycled address: " << order5 << " (Should match Order 2's old address!)" << std::endl;

    return 0;
}