#include "StoerWagnerSolver.hpp"
#include <limits>
#include <stdexcept>
#include <iomanip>
#include <iostream>

StoerWagnerSolver::StoerWagnerSolver(const Graph& graph) 
    : num_vertices_(graph.getNumVertices()), working_matrix_(), active_nodes_()
    #ifdef _DEBUG
      , debug_log_() 
    #endif // _DEBUG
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

    #ifdef _DEBUG
    debug_log_.open("debug_stoer_wagner.txt", std::ios::out | std::ios::trunc);
    if (debug_log_.is_open())
    {
        debug_log_ << "--- Инициализация алгоритма Штёра-Вагнера ---\n";
        dumpState();
    }
    #endif // _DEBUG
}

StoerWagnerSolver::~StoerWagnerSolver()
{
    #ifdef _DEBUG
    if (debug_log_.is_open())
    {
        debug_log_.close();
    }
    #endif // _DEBUG
}

#ifdef _DEBUG
void StoerWagnerSolver::dumpState()
{
    if (!debug_log_.is_open()) return;

    debug_log_ << "Состояние матрицы:\n";
    for (int i = 0; i < num_vertices_; ++i)
    {
        for (int j = 0; j < num_vertices_; ++j)
        {
            if (!active_nodes_[i] || !active_nodes_[j])
            {
                debug_log_ << std::setw(4) << "*";
            }
            else if (working_matrix_[i][j].has_value())
            {
                debug_log_ << std::setw(4) << working_matrix_[i][j].value();
            }
            else
            {
                debug_log_ << std::setw(4) << "-";
            }
            debug_log_ << " ";
        }
        debug_log_ << "\n";
    }
    debug_log_ << "---------------------------------------------\n";
}
#endif // _DEBUG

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
    std::vector<bool> in_a(num_vertices_, false);
    std::vector<int> weights(num_vertices_, 0);

    int start_node = -1;
    int active_count = 0;
    for (int i = 0; i < num_vertices_; ++i)
    {
        if (active_nodes_[i])
        {
            if (start_node == -1)
            {
                start_node = i;
            }
            active_count++;
        }
    }

    in_a[start_node] = true;

    #ifdef _DEBUG
    if (debug_log_.is_open())
    {
        debug_log_ << "  [Фаза] Старт множества A с вершины: " << start_node << "\n";
    }
    #endif // _DEBUG

    for (int i = 0; i < num_vertices_; ++i)
    {
        if (active_nodes_[i] && !in_a[i] && working_matrix_[start_node][i].has_value())
        {
            weights[i] = working_matrix_[start_node][i].value();
        }
    }

    int prev_added = -1;
    int last_added = start_node;

    for (int step = 1; step < active_count; ++step)
    {
        int max_weight = -1;
        int max_vertex = -1;

        for (int i = 0; i < num_vertices_; ++i)
        {
            if (active_nodes_[i] && !in_a[i])
            {
                if (weights[i] > max_weight)
                {
                    max_weight = weights[i];
                    max_vertex = i;
                }
            }
        }

        in_a[max_vertex] = true;
        prev_added = last_added;
        last_added = max_vertex;

        #ifdef _DEBUG
        if (debug_log_.is_open())
        {
            debug_log_ << "  [Фаза] Добавлена вершина: " << max_vertex 
                       << " (вес связи с A: " << max_weight << ")\n";
        }
        #endif // _DEBUG

        for (int i = 0; i < num_vertices_; ++i)
        {
            if (active_nodes_[i] && !in_a[i] && working_matrix_[max_vertex][i].has_value())
            {
                weights[i] += working_matrix_[max_vertex][i].value();
            }
        }
    }

    PhaseResult result;
    result.s = prev_added;
    result.t = last_added;
    
    result.cut_weight = weights[last_added];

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

        #ifdef _DEBUG
        if (debug_log_.is_open())
        {
            debug_log_ << "Фаза завершена. Найдены s = " << phase_result.s 
                       << ", t = " << phase_result.t << "\n";
            debug_log_ << "Вес разреза фазы: " << phase_result.cut_weight << "\n";
        }
        #endif // _DEBUG

        if (phase_result.cut_weight < min_cut)
        {
            min_cut = phase_result.cut_weight;
        }

        #ifdef _DEBUG
        if (debug_log_.is_open())
        {
            debug_log_ << "Текущий глобальный минимальный разрез: " << min_cut << "\n";
            debug_log_ << "Выполняется слияние вершин " << phase_result.s << " и " << phase_result.t << "...\n";
        }
        #endif // _DEBUG

        mergeVertices(phase_result.s, phase_result.t);
        active_vertices--;

        #ifdef _DEBUG
        if (debug_log_.is_open())
        {
            dumpState();
        }
        #endif // _DEBUG
    }

    #ifdef _DEBUG
    if (debug_log_.is_open())
    {
        debug_log_ << "=== Алгоритм завершен. Итоговый ответ: " << min_cut << " ===\n";
    }
    #endif // _DEBUG

    return min_cut;
}