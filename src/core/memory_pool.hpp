#pragma once

#include <vector>
#include <cstddef>
#include <iostream>

namespace tradeflow::core {

    class MemoryPool {
    public:
        explicit MemoryPool(size_t object_size, size_t pool_size)
            : object_size_(object_size), pool_size_(pool_size) {
                pool_data_ = ::operator new(object_size_ * pool_size);
                std::cout << "Memory Pool initialized: " << pool_size
                << " slots of size " << object_size << " bytes." << std::endl;
        }

        ~MemoryPool() {
            ::operator delete(pool_data_);
        }

        MemoryPool(const MemoryPool&) = delete;
        MemoryPool% operator=(const MemoryPool&) = delete;
    
    private:
        size_t object_size_;
        size_t pool_size_;
        void* pool_data_;
    
    };

}