#include "simple_container.hpp"
#include "pool_allocator.hpp"

template <typename T, typename Allocator>
void SimpleContainer<T, Allocator>::push_back(const T& value) {
    Node* node = allocator.allocate(1);
    std::allocator_traits<NodeAllocator>::construct(
        allocator, node, Node{value, nullptr}
    );

    if (!head) {
        head = tail = node;
    } else {
        tail->next = node;
        tail = node;
    }
    ++size_;
}

template class SimpleContainer<int>;
template class SimpleContainer<int, PoolAllocator<int>>;
