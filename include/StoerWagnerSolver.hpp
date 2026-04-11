#pragma once

#include "Graph.hpp"
#include <cstdint>

#ifndef NDEBUG
#include <fstream>
#endif

class StoerWagnerSolver
{
    public:
        explicit StoerWagnerSolver(const Graph& graph);
        ~StoerWagnerSolver();

        // Запускает алгоритм и возвращает вес минимального разреза
        int64_t findMinCut();

        friend void testMergeVertices();

    private:
        size_t num_vertices_;

        // Копия матрицы для работы алгоритма (нужна, так как в ходе алгоритма будем объединять вершины)
        std::vector<std::optional<int64_t>> working_matrix_;
        
        // Чтобы не реаллоцировать матрицу, будем помечать неактивные вершины
        std::vector<uint8_t> active_nodes_;

        std::vector<bool> in_a_;
        std::vector<int64_t> weights_;

        struct PhaseResult 
        {
            size_t s;
            size_t t;
            int64_t cut_weight;
        };

        PhaseResult runMinimumCutPhase();
        void mergeVertices(size_t first_node, size_t second_node);

        // Вспомогательные методы, используемые в runMinimumCutPhase
        size_t getFirstActiveNode() const;
        size_t findMaxWeightNode() const;
        void updateWeights(size_t newly_added_node);
        
        #ifndef NDEBUG
        std::ofstream debug_log_; 
        void dumpState();         
        #endif // NDEBUG
};