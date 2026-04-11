#include "Graph.hpp"
#include "StoerWagnerSolver.hpp" 
#include <iostream>
#include <cassert>
#include <stdexcept>

#define RUN_TEST(test_func) \
    do \
    { \
        std::cout << "[ RUN      ] " << #test_func << std::endl; \
        test_func(); \
        std::cout << "[       OK ] " << #test_func << std::endl; \
    } while (0)

void testGraphCreation()
{
    Graph g(3);
    assert(g.getNumVertices() == 3);
    
    for (int i = 0; i < 3; ++i)
    {
        for (int j = 0; j < 3; ++j)
        {
            assert(!g.getWeight(i, j).has_value());
        }
    }
}

void testAddEdgeSymmetry()
{
    Graph g(4);
    g.addEdge(0, 2, 15);
    g.addEdge(1, 3, 7);

    assert(g.getWeight(0, 2).has_value() && g.getWeight(0, 2).value() == 15);
    assert(g.getWeight(2, 0).has_value() && g.getWeight(2, 0).value() == 15);
    
    assert(g.getWeight(1, 3).has_value() && g.getWeight(1, 3).value() == 7);
    assert(g.getWeight(3, 1).has_value() && g.getWeight(3, 1).value() == 7);
    
    assert(!g.getWeight(0, 1).has_value());
}

void testExceptions()
{
    bool caught_invalid_arg = false;
    try
    {
        Graph g(-1);
    } 
    catch (const std::invalid_argument&)
    {
        caught_invalid_arg = true;
    }
    assert(caught_invalid_arg);

    Graph g(2);
    bool caught_out_of_range = false;
    try
    {
        g.addEdge(0, 5, 10);
    } 
    catch (const std::out_of_range&)
    {
        caught_out_of_range = true;
    }
    assert(caught_out_of_range);
}

void testManualGraphPrint()
{
    Graph g(4);
    g.addEdge(0, 1, 10);
    g.addEdge(0, 2, 20);
    g.addEdge(1, 3, 30);
    g.addEdge(2, 3, 40);
    
    std::cout << "\n--- Ручной граф (4 вершины) ---\n";
    std::cout << g;
    std::cout << "-------------------------------\n";
}

void testMergeVertices()
{
    Graph g(4);
    g.addEdge(0, 1, 10);
    g.addEdge(0, 2, 20);
    g.addEdge(1, 2, 30); 
    g.addEdge(2, 3, 40); 

    StoerWagnerSolver solver(g);

    solver.mergeVertices(0, 2);

    assert(!solver.active_nodes_[2]);

    assert(solver.working_matrix_[0][1].has_value());
    assert(solver.working_matrix_[0][1].value() == 40);
    assert(solver.working_matrix_[1][0].value() == 40); 

    assert(solver.working_matrix_[0][3].has_value());
    assert(solver.working_matrix_[0][3].value() == 40);
    
    assert(!solver.working_matrix_[0][0].has_value());
}

void testWikipediaGraph()
{
    // Граф из статьи Википедии "Алгоритм Штёра — Вагнера"
    // Вершины: 1..8 (в коде 0..7)
    // Минимальный разрез должен быть равен 4 (разрезаются ребра 2-3 и 6-7)
    
    Graph g(8);
    
    g.addEdge(0, 1, 2); // 1-2
    g.addEdge(0, 4, 3); // 1-5
    g.addEdge(1, 2, 3); // 2-3
    g.addEdge(1, 4, 2); // 2-5
    g.addEdge(1, 5, 2); // 2-6
    g.addEdge(2, 3, 4); // 3-4
    g.addEdge(2, 6, 2); // 3-7
    g.addEdge(3, 6, 2); // 4-7
    g.addEdge(3, 7, 2); // 4-8
    g.addEdge(4, 5, 3); // 5-6
    g.addEdge(5, 6, 1); // 6-7
    g.addEdge(6, 7, 3); // 7-8

    StoerWagnerSolver solver(g);
    int min_cut = solver.findMinCut();

    // Главная проверка алгоритма
    assert(min_cut == 4);
    
    std::cout << "\n--- Граф из Википедии ---\n";
    std::cout << "Ожидаемый минимальный разрез: 4\n";
    std::cout << "Вычисленный минимальный разрез: " << min_cut << "\n";
    std::cout << "-------------------------\n";
}

int main() 
{
    std::cout << std::unitbuf;
    std::cout << "Starting tests...\n";
    
    RUN_TEST(testGraphCreation);
    RUN_TEST(testAddEdgeSymmetry);
    RUN_TEST(testExceptions);
    RUN_TEST(testMergeVertices);
    RUN_TEST(testManualGraphPrint);
    RUN_TEST(testWikipediaGraph);

    std::cout << "\nAll tests passed successfully!" << std::endl;
    return 0;
}