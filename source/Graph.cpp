#include "Graph.hpp"
#include <iostream>
#include <iomanip> // Для вывода
#include <stdexcept> // Для исключений

Graph::Graph(int num_vertices) : num_vertices_(num_vertices), matrix_()
{
    if (num_vertices <= 0)
    {
        throw std::invalid_argument("Количество вершин должно быть положительным.");
    }
    matrix_.assign(num_vertices, std::vector<int>(num_vertices, 0));
}

void Graph::addEdge(int first_node, int second_node, int weight)
{
    if (first_node < 0 || second_node < 0 || 
        first_node >= num_vertices_ || second_node >= num_vertices_)
    {
        throw std::out_of_range("Индекс вершины выходит за границы графа.");
    }
    matrix_[first_node][second_node] = weight;
    matrix_[second_node][first_node] = weight;
}

int Graph::getWeight(int first_node, int second_node) const
{
    if (first_node < 0 || second_node < 0 || 
        first_node >= num_vertices_ || second_node >= num_vertices_)
    {
        throw std::out_of_range("Индекс вершины выходит за границы графа.");
    }
    return matrix_[first_node][second_node];
}

int Graph::getNumVertices() const
{
    return num_vertices_;
}

void Graph::print() const
{
    for (int i = 0; i < num_vertices_; ++i)
    {
        for(int j = 0; j < num_vertices_; ++j)
        {
            std::cout << std::setw(4) << matrix_[i][j] << " ";
        }
        std::cout << "\n";
    }
}
