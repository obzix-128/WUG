#include "Graph.hpp"
#include "StoerWagnerSolver.hpp" 
#include <iostream>
#include <cassert>
#include <stdexcept>
#include <limits>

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
    
    for (size_t i = 0; i < 3; ++i)
    {
        for (size_t j = 0; j < 3; ++j)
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

void testGraphThrowsOnNegativeVertices()
{
    bool caught_invalid_arg = false;
    try
    {
        Graph g(0); 
    } 
    catch (const std::invalid_argument&)
    {
        caught_invalid_arg = true;
    }
    assert(caught_invalid_arg);
}


void testAddEdgeThrowsOnOutOfBounds()
{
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

#ifndef NDEBUG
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
#endif // NDEBUG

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

    assert(solver.working_matrix_[0 * solver.num_vertices_ + 1].has_value());
    assert(solver.working_matrix_[0 * solver.num_vertices_ + 1].value() == 40);
    assert(solver.working_matrix_[1 * solver.num_vertices_ + 0].value() == 40); 

    assert(solver.working_matrix_[0 * solver.num_vertices_ + 3].has_value());
    assert(solver.working_matrix_[0 * solver.num_vertices_ + 3].value() == 40);
    
    assert(!solver.working_matrix_[0 * solver.num_vertices_ + 0].has_value());
}

void testWikipediaGraph()
{
    // Граф из статьи Википедии "Алгоритм Штёра — Вагнера"
    // Вершины: 1..8 (в коде 0..7)
    // Минимальный разрез должен быть равен 4 
    Graph g(8);
    g.addEdge(0, 1, 2); 
    g.addEdge(0, 4, 3); 
    g.addEdge(1, 2, 3); 
    g.addEdge(1, 4, 2); 
    g.addEdge(1, 5, 2); 
    g.addEdge(2, 3, 4); 
    g.addEdge(2, 6, 2); 
    g.addEdge(3, 6, 2); 
    g.addEdge(3, 7, 2); 
    g.addEdge(4, 5, 3); 
    g.addEdge(5, 6, 1); 
    g.addEdge(6, 7, 3); 
    StoerWagnerSolver solver(g);

    int64_t min_cut = solver.findMinCut();

    assert(min_cut == 4);
}

void testOverwriteEdgeWeight()
{
    Graph g(2);
    g.addEdge(0, 1, 10);
    assert(g.getWeight(0, 1).has_value() && g.getWeight(0, 1).value() == 10);
    
    g.addEdge(0, 1, 25);
    assert(g.getWeight(0, 1).has_value() && g.getWeight(0, 1).value() == 25);

    assert(g.getWeight(1, 0).has_value() && g.getWeight(1, 0).value() == 25);
}

void testMatrixBoundaries()
{
    size_t V = 3;
    Graph g(V);
    
    g.addEdge(0, 0, 100); 
    g.addEdge(V - 1, V - 1, 200);
    
    assert(g.getWeight(0, 0).has_value() && g.getWeight(0, 0).value() == 100);
    assert(g.getWeight(V - 1, V - 1).has_value() && g.getWeight(V - 1, V - 1).value() == 200);
}

void testSelfLoops()
{
    Graph g(2);
    g.addEdge(1, 1, 50);
    
    assert(g.getWeight(1, 1).has_value() && g.getWeight(1, 1).value() == 50);
    assert(!g.getWeight(0, 1).has_value());
}

void testOutOfBoundsNegative()
{
    Graph g(2);
    bool caught = false;

    try
    {
        g.addEdge(static_cast<size_t>(-1), 0, 10);
    }
    catch (const std::out_of_range&)
    {
        caught = true;

    }

    assert(caught);
}

void testZeroVertices()
{
    bool caught = false;
    try
    {
        Graph g(0);
    }
    catch (const std::invalid_argument&)
    {
        caught = true;
    }
    assert(caught);
}

void testTwoVertices()
{
    Graph g(2);
    g.addEdge(0, 1, 42);
    StoerWagnerSolver solver(g);

    assert(solver.findMinCut() == 42);
}

void testDisconnectedGraph()
{
    Graph g(3);
    StoerWagnerSolver solver(g);

    assert(solver.findMinCut() == 0);
}

void testTwoComponents()
{
    Graph g(4);
    g.addEdge(0, 1, 10);
    g.addEdge(2, 3, 10);
    StoerWagnerSolver solver(g);

    assert(solver.findMinCut() == 0);
}

void testBarbellGraph()
{
    Graph g(6);
    g.addEdge(0, 1, 10); g.addEdge(1, 2, 10); g.addEdge(0, 2, 10);
    g.addEdge(3, 4, 10); g.addEdge(4, 5, 10); g.addEdge(3, 5, 10);
    g.addEdge(2, 3, 1);
    StoerWagnerSolver solver(g);

    assert(solver.findMinCut() == 1);
}

void testStarGraph()
{
    Graph g(4);
    g.addEdge(0, 1, 15);
    g.addEdge(0, 2, 20);
    g.addEdge(0, 3, 5); 
    StoerWagnerSolver solver(g);

    assert(solver.findMinCut() == 5);
}

void testCycleGraph()
{
    Graph g(4);
    g.addEdge(0, 1, 10);
    g.addEdge(1, 2, 10);
    g.addEdge(2, 3, 10);
    g.addEdge(3, 0, 10);
    StoerWagnerSolver solver(g);

    assert(solver.findMinCut() == 20);
}

void testClique()
{
    size_t V = 5;
    Graph g(V);
    int weight = 10;
    for (size_t i = 0; i < V; ++i)
    {
        for (size_t j = i + 1; j < V; ++j)
        {
            g.addEdge(i, j, weight);
        }
    }
    StoerWagnerSolver solver(g);

    assert(solver.findMinCut() == static_cast<int64_t>(V - 1) * weight);
}

void testWeightOverflow()
{
    Graph g(4);
    int w = 1'000'000'000;     
    g.addEdge(0, 1, w);
    g.addEdge(0, 2, w);
    g.addEdge(0, 3, w);
    g.addEdge(1, 2, w);
    g.addEdge(1, 3, w);
    g.addEdge(2, 3, w);
    StoerWagnerSolver solver(g);
    
    int64_t min_cut = solver.findMinCut();

    assert(min_cut == 3'000'000'000LL);
}

int main() 
{
    std::cout << std::unitbuf;
    std::cout << "Starting tests...\n";
    
    RUN_TEST(testGraphCreation);
    RUN_TEST(testAddEdgeSymmetry);
    RUN_TEST(testGraphThrowsOnNegativeVertices);
    RUN_TEST(testAddEdgeThrowsOnOutOfBounds);
    RUN_TEST(testMergeVertices);
    #ifndef NDEBUG
    RUN_TEST(testManualGraphPrint);
    #endif // NDEBUG
    RUN_TEST(testWikipediaGraph);
    RUN_TEST(testOverwriteEdgeWeight);
    RUN_TEST(testMatrixBoundaries);
    RUN_TEST(testSelfLoops);
    RUN_TEST(testOutOfBoundsNegative);
    RUN_TEST(testZeroVertices);
    RUN_TEST(testTwoVertices);
    RUN_TEST(testDisconnectedGraph);
    RUN_TEST(testTwoComponents);
    RUN_TEST(testBarbellGraph);
    RUN_TEST(testStarGraph);
    RUN_TEST(testCycleGraph);
    RUN_TEST(testClique);
    RUN_TEST(testWeightOverflow);

    std::cout << "\nAll tests passed successfully!" << std::endl;
    return 0;
}