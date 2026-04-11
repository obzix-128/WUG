#pragma once

#include "Graph.hpp"

#ifdef _DEBUG
#include <fstream>
#endif

class StoerWagnerSolver
{
    public:
        explicit StoerWagnerSolver(const Graph& graph);
        ~StoerWagnerSolver();

        // Запускает алгоритм и возвращает вес минимального разреза
        int findMinCut();

        friend void testMergeVertices();

    private:
        int num_vertices_;

        // Копия матрицы для работы алгоритма (нужна, так как в ходе алгоритма будем объединять вершины)
        std::vector<std::vector<std::optional<int>>> working_matrix_;
        
        // Чтобы не реаллоцировать матрицу, будем помечать неактивные вершины
        std::vector<bool> active_nodes_;

        struct PhaseResult 
        {
            int s;
            int t;
            int cut_weight;
        };

        PhaseResult runMinimumCutPhase();
        void mergeVertices(int first_node, int second_node);

        // Вспомогательные методы, используемые в runMinimumCutPhase
        int getFirstActiveNode() const;
        int findMaxWeightNode(const std::vector<int>& weights, const std::vector<bool>& in_a) const;
        void updateWeights(int newly_added_node, const std::vector<bool>& in_a, std::vector<int>& weights) const;
        
        #ifdef _DEBUG
        std::ofstream debug_log_; 
        void dumpState();         
        #endif // _DEBUG
};