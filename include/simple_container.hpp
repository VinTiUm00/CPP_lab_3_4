#pragma once
#include <memory>
#include <iterator>

template <typename T, typename Allocator = std::allocator<T>>
class SimpleContainer {
private:
    struct Node {
        T value;
        Node* next;
    };

    using NodeAllocator =
        typename std::allocator_traits<Allocator>::template rebind_alloc<Node>;

public:
    class Iterator {
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;

        explicit Iterator(Node* n) : node(n) {}

        T& operator*() { return node->value; }
        Iterator& operator++() {
            node = node->next;
            return *this;
        }
        bool operator!=(const Iterator& other) const {
            return node != other.node;
        }

    private:
        Node* node;
    };

    SimpleContainer() = default;

    explicit SimpleContainer(const Allocator& alloc)
        : allocator(alloc) {}

    void push_back(const T& value);

    Iterator begin() { return Iterator(head); }
    Iterator end() { return Iterator(nullptr); }

    bool empty() const { return size_ == 0; }
    std::size_t size() const { return size_; }

private:
    Node* head{nullptr};
    Node* tail{nullptr};
    std::size_t size_{0};
    NodeAllocator allocator;
};
