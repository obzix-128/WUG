#pragma once

#include "Graph.hpp"

class StoerWagnerSolver
{
    public:
        explicit StoerWagnerSolver(const Graph& graph);

        int findMinCut();

    private:
        int num_vertices_;
        std::vector<std::vector<std::optional<int>>> working_matrix_;
        std::vector<bool> active_nodes_;

        struct PhaseResult 
        {
            int s;
            int t;
            int cut_weight;
        };

        PhaseResult runMinimumCutPhase();
        void mergeVertices(int first_node, int second_node);
};