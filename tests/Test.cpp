#include "Graph.hpp"
#include <iostream>
#include <cassert>
#include <stdexcept>

// Макрос для запуска тестов: печатает название ПЕРЕД запуском и сбрасывает буфер
#define RUN_TEST(test_func) \
    do { \
        std::cout << "[ RUN      ] " << #test_func << std::endl; \
        test_func(); \
        std::cout << "[       OK ] " << #test_func << std::endl; \
    } while (0)

void test_graph_creation() {
    Graph g(3);
    assert(g.getNumVertices() == 3);
    // Проверка весов...
}

void test_add_edge_symmetry() {
    Graph g(4);
    g.addEdge(0, 2, 15);
    assert(g.getWeight(0, 2) == 15);
    assert(g.getWeight(2, 0) == 15);
}

void test_exceptions() {
    bool caught = false;
    try {
        Graph g(0);
    } catch (const std::invalid_argument&) {
        caught = true;
    }
    assert(caught);
}

int main() {
    // Отключаем синхронизацию с stdio и включаем unitbuf, 
    // чтобы каждое выражение сразу летело в терминал
    std::cout << std::unitbuf;

    std::cout << "Starting tests...\n";
    
    RUN_TEST(test_graph_creation);
    RUN_TEST(test_add_edge_symmetry);
    RUN_TEST(test_exceptions);

    std::cout << "\nAll tests passed successfully!" << std::endl;
    return 0;
}