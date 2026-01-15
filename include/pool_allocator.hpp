#pragma once

#include <cstddef>
#include <vector>
#include <new>

template <typename T>
class PoolAllocator {
public:
    using value_type = T;

    template <typename U>
    friend class PoolAllocator;

    explicit PoolAllocator(std::size_t blockSize = 10) noexcept
        : block_size(blockSize) {}

    // rebind-конструктор
    template <typename U>
    PoolAllocator(const PoolAllocator<U>& other) noexcept
        : block_size(other.block_size)
    {}

    T* allocate(std::size_t n) {
        if (n > block_size) {
            throw std::bad_alloc();
        }

        if (!current_block || free_index + n > block_size) {
            allocate_block();
        }

        T* ptr = current_block + free_index;
        free_index += n;
        return ptr;
    }

    void deallocate(T*, std::size_t) noexcept {}

    ~PoolAllocator() noexcept {
        for (void* block : blocks) {
            ::operator delete(block);
        }
    }

    template <typename U>
    struct rebind {
        using other = PoolAllocator<U>;
    };

private:
    void allocate_block() {
        current_block = static_cast<T*>(
            ::operator new(sizeof(T) * block_size)
        );
        blocks.push_back(current_block);
        free_index = 0;
    }

    std::size_t block_size;
    std::vector<void*> blocks;
    T* current_block{nullptr};
    std::size_t free_index{0};
};

template <typename T, typename U>
bool operator==(const PoolAllocator<T>&, const PoolAllocator<U>&) noexcept {
    return true;
}

template <typename T, typename U>
bool operator!=(const PoolAllocator<T>&, const PoolAllocator<U>&) noexcept {
    return false;
}
