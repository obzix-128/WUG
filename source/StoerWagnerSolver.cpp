#include "StoerWagnerSolver.hpp"
#include <limits>
#include <stdexcept>
#include <iomanip>
#include <iostream>

StoerWagnerSolver::StoerWagnerSolver(const Graph& graph) 
    : num_vertices_(graph.getNumVertices()), working_matrix_(), active_nodes_(), in_a_(), weights_()
    #ifndef NDEBUG
      , debug_log_() 
    #endif // NDEBUG
{
    working_matrix_.assign(num_vertices_ * num_vertices_, std::nullopt);
    active_nodes_.assign(num_vertices_, 1);
    in_a_.assign(num_vertices_, false);
    weights_.assign(num_vertices_, 0);

    for (size_t i = 0; i < num_vertices_; ++i)
    {
        for (size_t j = 0; j < num_vertices_; ++j)
        {
            working_matrix_[i * num_vertices_ + j] = graph.getWeight(i, j);
        }
    }

    #ifndef NDEBUG
    debug_log_.open("debug_stoer_wagner.txt", std::ios::out | std::ios::trunc);
    if (debug_log_.is_open())
    {
        debug_log_ << "--- Инициализация алгоритма Штёра-Вагнера ---\n";
        dumpState();
    }
    #endif // NDEBUG
}

StoerWagnerSolver::~StoerWagnerSolver()
{
    #ifndef NDEBUG
    if (debug_log_.is_open())
    {
        debug_log_.close();
    }
    #endif // NDEBUG
}

#ifndef NDEBUG
void StoerWagnerSolver::dumpState()
{
    if (!debug_log_.is_open()) return;

    debug_log_ << "Состояние матрицы:\n";
    for (size_t i = 0; i < num_vertices_; ++i)
    {
        for (size_t j = 0; j < num_vertices_; ++j)
        {
            if (!active_nodes_[i] || !active_nodes_[j])
            {
                debug_log_ << std::setw(4) << "*";
            }
            else if (working_matrix_[i * num_vertices_ + j].has_value())
            {
                debug_log_ << std::setw(4) << working_matrix_[i * num_vertices_ + j].value();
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
#endif // NDEBUG

void StoerWagnerSolver::mergeVertices(size_t first_node, size_t second_node)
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
    for (size_t i = 0; i < num_vertices_; ++i)
    {
        if (i != first_node && i != second_node && active_nodes_[i])
        {
            if (working_matrix_[second_node * num_vertices_ + i].has_value())
            {
                if (working_matrix_[first_node * num_vertices_ + i].has_value())
                {
                    // Если от i-ой вершины идут ребра и к первой и ко второй вершине 
                    working_matrix_[first_node * num_vertices_ + i] = working_matrix_[first_node * num_vertices_ + i].value() + working_matrix_[second_node * num_vertices_ + i].value();
                }
                else
                {
                    // Если от i-ой вершины ребро шло ко второй вершине
                    working_matrix_[first_node * num_vertices_ + i] = working_matrix_[second_node * num_vertices_ + i].value();
                }
                // Поддерживаем симметричность матрицы
                working_matrix_[i * num_vertices_ + first_node] = working_matrix_[first_node * num_vertices_ + i];
            }
        }
    }
    
    // Помечаем вершину неактивной
    active_nodes_[second_node] = 0;
}

size_t StoerWagnerSolver::getFirstActiveNode() const
{
    for (size_t i = 0; i < num_vertices_; ++i)
    {
        if (active_nodes_[i])
        {
            return i;
        }
    }
    throw std::logic_error("Не найдено ни одной активной вершины.");
}

size_t StoerWagnerSolver::findMaxWeightNode() const
{
    int64_t max_weight = -1;
    size_t max_vertex = 0;

    for (size_t i = 0; i < num_vertices_; ++i)
    {
        if (active_nodes_[i] && !in_a_[i])
        {
            if (weights_[i] > max_weight)
            {
                max_weight = weights_[i];
                max_vertex = i;
            }
        }
    }
    
    return max_vertex;
}

void StoerWagnerSolver::updateWeights(size_t newly_added_node)
{
    for (size_t i = 0; i < num_vertices_; ++i)
    {
        if (active_nodes_[i] && !in_a_[i] && working_matrix_[newly_added_node * num_vertices_ + i].has_value())
        {
            weights_[i] += working_matrix_[newly_added_node * num_vertices_ + i].value();
        }
    }
}

StoerWagnerSolver::PhaseResult StoerWagnerSolver::runMinimumCutPhase()
{
    in_a_.assign(num_vertices_, false);
    weights_.assign(num_vertices_, 0);

    size_t active_count = 0;
    for (size_t i = 0; i < num_vertices_; ++i)
    {
        if (active_nodes_[i])
        {
            active_count++;
        }
    }

    size_t start_node = getFirstActiveNode();
    in_a_[start_node] = true;
    updateWeights(start_node);
    
    #ifndef NDEBUG
    if (debug_log_.is_open())
    {
        debug_log_ << "  [Фаза] Старт множества A с вершины: " << start_node << "\n";
    }
    #endif // NDEBUG

    size_t prev_added = start_node;
    size_t last_added = start_node;

    for (size_t step = 1; step < active_count; ++step)
    {
        size_t max_vertex = findMaxWeightNode();

        in_a_[max_vertex] = true;
        prev_added = last_added;
        last_added = max_vertex;

        #ifndef NDEBUG
        if (debug_log_.is_open())
        {
            debug_log_ << "  [Фаза] Добавлена вершина: " << max_vertex 
                       << " (вес связи с A: " << weights_[max_vertex] << ")\n";
        }
        #endif // NDEBUG

        updateWeights(max_vertex);
    }

    PhaseResult result;
    result.s = prev_added;
    result.t = last_added;
    result.cut_weight = weights_[last_added];

    return result;
}

int64_t StoerWagnerSolver::findMinCut()
{
    int64_t min_cut = std::numeric_limits<int64_t>::max();
    size_t active_vertices = 0;

    for (size_t i = 0; i < num_vertices_; ++i)
    {
        if (active_nodes_[i])
        {
            active_vertices++;
        }
    }

    while (active_vertices > 1)
    {
        PhaseResult phase_result = runMinimumCutPhase();

        #ifndef NDEBUG
        if (debug_log_.is_open())
        {
            debug_log_ << "Фаза завершена. Найдены s = " << phase_result.s 
                       << ", t = " << phase_result.t << "\n";
            debug_log_ << "Вес разреза фазы: " << phase_result.cut_weight << "\n";
        }
        #endif // NDEBUG

        if (phase_result.cut_weight < min_cut)
        {
            min_cut = phase_result.cut_weight;
        }

        #ifndef NDEBUG
        if (debug_log_.is_open())
        {
            debug_log_ << "Текущий глобальный минимальный разрез: " << min_cut << "\n";
            debug_log_ << "Выполняется слияние вершин " << phase_result.s << " и " << phase_result.t << "...\n";
        }
        #endif // NDEBUG

        mergeVertices(phase_result.s, phase_result.t);
        active_vertices--;

        #ifndef NDEBUG
        if (debug_log_.is_open())
        {
            dumpState();
        }
        #endif // NDEBUG
    }

    #ifndef NDEBUG
    if (debug_log_.is_open())
    {
        debug_log_ << "=== Алгоритм завершен. Итоговый ответ: " << min_cut << " ===\n";
    }
    #endif // NDEBUG

    return min_cut;
}