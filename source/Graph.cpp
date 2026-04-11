#include "Graph.hpp"
#include <iomanip> 
#include <stdexcept> 

Graph::Graph(int num_vertices) : num_vertices_(num_vertices), matrix_()
{
    if (num_vertices <= 0)
    {
        throw std::invalid_argument("Количество вершин должно быть положительным.");
    }
    matrix_.assign(num_vertices, std::vector<std::optional<int>>(num_vertices, std::nullopt));
}

void Graph::addEdge(int first_node, int second_node, int weight)
{
    if (first_node < 0 || second_node < 0 || 
        first_node >= num_vertices_ || second_node >= num_vertices_)
    {
        throw std::out_of_range("Индекс вершины выходит за границы графа.");
    }

    // Так как граф неориентированный, матрица будет симметричной
    matrix_[first_node][second_node] = weight;
    matrix_[second_node][first_node] = weight;
}

std::optional<int> Graph::getWeight(int first_node, int second_node) const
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

#ifdef _DEBUG
std::ostream& operator<<(std::ostream& os, const Graph& graph)
{
    for (int i = 0; i < graph.num_vertices_; ++i)
    {
        for(int j = 0; j < graph.num_vertices_; ++j)
        {
            if (graph.matrix_[i][j].has_value())
            {
                os << std::setw(4) << graph.matrix_[i][j].value() << " ";
            }
            else
            {
                os << std::setw(4) << "-" << " ";
            }
        }
        os << "\n";
    }
    return os;
}
#endif // _DEBUG