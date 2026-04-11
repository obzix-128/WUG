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

    // Слияние вершин
    for (int i = 0; i < num_vertices_; ++i)
    {
        if (i != first_node && i != second_node && active_nodes_[i])
        {
            if (working_matrix_[second_node][i].has_value())
            {
                if (working_matrix_[first_node][i].has_value())
                {
                    // Если от i-ой вершины идут ребра и к первой и ко второй вершине 
                    working_matrix_[first_node][i] = working_matrix_[first_node][i].value() + working_matrix_[second_node][i].value();
                }
                else
                {
                    // Если от i-ой вершины ребро шло ко второй вершине
                    working_matrix_[first_node][i] = working_matrix_[second_node][i].value();
                }
                // Поддерживаем симметричность матрицы
                working_matrix_[i][first_node] = working_matrix_[first_node][i];
            }
        }
    }
    
    // Помечаем вершину неактивной
    active_nodes_[second_node] = false;
}

int StoerWagnerSolver::getFirstActiveNode() const
{
    for (int i = 0; i < num_vertices_; ++i)
    {
        if (active_nodes_[i])
        {
            return i;
        }
    }
    throw std::logic_error("Не найдено ни одной активной вершины.");
}

int StoerWagnerSolver::findMaxWeightNode(const std::vector<int>& weights, const std::vector<bool>& in_a) const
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
    
    return max_vertex;
}

void StoerWagnerSolver::updateWeights(int newly_added_node, const std::vector<bool>& in_a, std::vector<int>& weights) const
{
    for (int i = 0; i < num_vertices_; ++i)
    {
        if (active_nodes_[i] && !in_a[i] && working_matrix_[newly_added_node][i].has_value())
        {
            weights[i] += working_matrix_[newly_added_node][i].value();
        }
    }
}

StoerWagnerSolver::PhaseResult StoerWagnerSolver::runMinimumCutPhase()
{
    // Создаём пустое множество A
    std::vector<bool> in_a(num_vertices_, false);

    // weights[i] хранит сумму весов ребер от вершины i ко всем вершинам во множестве A
    std::vector<int> weights(num_vertices_, 0);

    int active_count = 0;
    for (int i = 0; i < num_vertices_; ++i)
    {
        if (active_nodes_[i])
        {
            active_count++;
        }
    }

    int start_node = getFirstActiveNode();
    in_a[start_node] = true;
    updateWeights(start_node, in_a, weights);
    
    #ifdef _DEBUG
    if (debug_log_.is_open())
    {
        debug_log_ << "  [Фаза] Старт множества A с вершины: " << start_node << "\n";
    }
    #endif // _DEBUG

    int prev_added = -1;
    int last_added = start_node;

    for (int step = 1; step < active_count; ++step)
    {
        int max_vertex = findMaxWeightNode(weights, in_a);

        in_a[max_vertex] = true;
        prev_added = last_added;
        last_added = max_vertex;

        #ifdef _DEBUG
        if (debug_log_.is_open())
        {
            debug_log_ << "  [Фаза] Добавлена вершина: " << max_vertex 
                       << " (вес связи с A: " << weights[max_vertex] << ")\n";
        }
        #endif // _DEBUG

        updateWeights(max_vertex, in_a, weights);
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