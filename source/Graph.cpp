#include "Graph.hpp"
#include <iomanip> 
#include <stdexcept> 

Graph::Graph(size_t num_vertices) : num_vertices_(num_vertices), matrix_()
{
    if (num_vertices == 0)
    {
        throw std::invalid_argument("Количество вершин должно быть положительным.");
    }
    matrix_.assign(num_vertices_ * num_vertices_, std::nullopt);
}

void Graph::addEdge(size_t first_node, size_t second_node, int weight)
{
    if (first_node >= num_vertices_ || second_node >= num_vertices_)
    {
        throw std::out_of_range("Индекс вершины выходит за границы графа.");
    }

    // Так как граф неориентированный, матрица будет симметричной
    matrix_[first_node * num_vertices_ + second_node] = weight;
    matrix_[second_node * num_vertices_ + first_node] = weight;
}

std::optional<int> Graph::getWeight(size_t first_node, size_t second_node) const
{
    if (first_node >= num_vertices_ || second_node >= num_vertices_)
    {
        throw std::out_of_range("Индекс вершины выходит за границы графа.");
    }
    return matrix_[first_node * num_vertices_ + second_node];
}

size_t Graph::getNumVertices() const
{
    return num_vertices_;
}