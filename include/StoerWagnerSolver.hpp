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

        int findMinCut();

        friend void testMergeVertices();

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

        #ifdef _DEBUG
        std::ofstream debug_log_; 
        void dumpState();         
        #endif // _DEBUG
};