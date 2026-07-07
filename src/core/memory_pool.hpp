#pragma once

#include <vector>
#include <cstddef>
#include <iostream>

namespace zeroheap::core {

    class MemoryPool {
    public:
        explicit MemoryPool(size_t object_size, size_t pool_size);
        ~MemoryPool();

        MemoryPool(const MemoryPool&) = delete;
        MemoryPool& operator=(const MemoryPool&) = delete;

        void* allocate();

        void deallocate(void* ptr);
    
    private:
        struct Node {
            Node* next;
        };

        size_t object_size_;
        size_t pool_size_;
        void* pool_data_;
        Node* next_free_node_;
    };

}