#include "core/memory_pool.hpp"

namespace zeroheap::core {

    MemoryPool::MemoryPool(size_t object_size, size_t pool_size)
        : object_size_(object_size < sizeof(Node) ? sizeof(Node) : object_size),
            pool_size_(pool_size),
            pool_data_(nullptr),
            next_free_node_(nullptr) {

        pool_data_ = ::operator new(object_size_ * pool_size_);

        char* current_byte = static_cast<char*>(pool_data_);
        next_free_node_ = reinterpret_cast<Node*>(current_byte);

        Node* current_node = next_free_node_;
        for (size_t i = 0; i < pool_size_ - 1; i++) {
            current_byte += object_size_;
            current_node->next = reinterpret_cast<Node*>(current_byte);
            current_node = current_node->next;
        }
        
        current_node->next = nullptr;

        std::cout << "[ZeroHeap] Pre=allocated " << pool_size_ << " slots of " << object_size_
                    << " bytes each." << std::endl;

    }

    MemoryPool::~MemoryPool() {
        ::operator delete(pool_data_);
        std::cout << "[ZeroHeap] Memory Pool slab freed." << std::endl;
    }

    void* MemoryPool::allocate() {
        if (next_free_node_ == nullptr) {
            throw std::bad_alloc();
        }

        Node* allocated_node = next_free_node_;
        next_free_node_ = next_free_node_->next;

        return static_cast<void*>(allocated_node);
    }

    void MemoryPool::deallocate(void* ptr) {
        if (ptr == nullptr) return;

        Node* returned_node = static_cast<Node*>(ptr);

        returned_node->next = next_free_node_;
        next_free_node_ = returned_node;
    }

}