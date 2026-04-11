#include "StoerWagnerSolver.hpp"
#include <limits>
#include <stdexcept>

StoerWagnerSolver::StoerWagnerSolver(const Graph& graph) 
    : num_vertices_(graph.getNumVertices()), working_matrix_(), active_nodes_()
{
    working_matrix_.assign(num_vertices_, std::vector<std::optional<int>>(num_vertices_, std::nullopt));
    active_nodes_.assign(num_vertices_, true);

    for (int i = 0; i < num_vertices_; ++i)
    {
        for (int j = 0; j < num_vertices_; ++j)
        {
            working_matrix_[i][j] = graph.getWeight(i, j);
        }
    }
}

void StoerWagnerSolver::mergeVertices(int first_node, int second_node)
{
    if (first_node == second_node)
    {
        throw std::invalid_argument("Нельзя слить вершину саму с собой.");
    }
    
    if (!active_nodes_[first_node] || !active_nodes_[second_node])
    {
        throw std::logic_error("Нельзя слить уже удаленные (неактивные) вершины.");
    }

    for (int i = 0; i < num_vertices_; ++i)
    {
        if (i != first_node && i != second_node && active_nodes_[i])
        {
            if (working_matrix_[second_node][i].has_value())
            {
                if (working_matrix_[first_node][i].has_value())
                {
                    working_matrix_[first_node][i] = working_matrix_[first_node][i].value() + working_matrix_[second_node][i].value();
                }
                else
                {
                    working_matrix_[first_node][i] = working_matrix_[second_node][i].value();
                }
                working_matrix_[i][first_node] = working_matrix_[first_node][i];
            }
        }
    }
    
    active_nodes_[second_node] = false;
}

StoerWagnerSolver::PhaseResult StoerWagnerSolver::runMinimumCutPhase()
{
    PhaseResult result = {-1, -1, 0};
    
    // TODO: Реализация поиска максимальной смежности
    
    return result;
}

int StoerWagnerSolver::findMinCut()
{
    int min_cut = std::numeric_limits<int>::max();
    int active_vertices = 0;

    for (int i = 0; i < num_vertices_; ++i)
    {
        if (active_nodes_[i])
        {
            active_vertices++;
        }
    }

    while (active_vertices > 1)
    {
        PhaseResult phase_result = runMinimumCutPhase();

        if (phase_result.cut_weight < min_cut)
        {
            min_cut = phase_result.cut_weight;
        }

        mergeVertices(phase_result.s, phase_result.t);
        active_vertices--;
    }

    return min_cut;
}