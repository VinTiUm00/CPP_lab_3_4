#include <iostream>
#include <map>
#include "pool_allocator.hpp"
#include "simple_container.hpp"

int factorial(int n) {
    return (n <= 1) ? 1 : n * factorial(n - 1);
}

int main() {
    // 1–2
    std::map<int, int> m1;
    for (int i = 0; i < 10; ++i)
        m1[i] = factorial(i);

    // 3–4
    std::map<int, int, std::less<int>,
        PoolAllocator<std::pair<const int, int>>> m2(
            std::less<int>(), PoolAllocator<std::pair<const int, int>>(10)
        );

    for (int i = 0; i < 10; ++i)
        m2[i] = factorial(i);

    // 5
    for (const auto& [k, v] : m2)
        std::cout << k << " " << v << std::endl;

    // 6–7
    SimpleContainer<int> c1;
    for (int i = 0; i < 10; ++i)
        c1.push_back(i);

    // 8–9
    SimpleContainer<int, PoolAllocator<int>> c2(
        PoolAllocator<int>(10)
    );
    for (int i = 0; i < 10; ++i)
        c2.push_back(i);

    // 10
    for (int v : c2)
        std::cout << v << " ";
    std::cout << std::endl;

    return 0;
}
