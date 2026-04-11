#pragma once

#include <vector>
#include <optional>
#include <ostream>
#include <cstddef>

// Представление взвешенного неориентированного графа с помощью матрицы смежности
class Graph
{
    public:
        explicit Graph(size_t num_vertices);

        void addEdge(size_t first_node, size_t second_node, int weight);
        std::optional<int> getWeight(size_t first_node, size_t second_node) const;
        size_t getNumVertices() const;
        
        #ifndef NDEBUG
        friend std::ostream& operator<<(std::ostream& os, const Graph& graph);
        #endif // NDEBUG

    private:
        size_t num_vertices_;
        // Использование std::optional позволяет отделить случай отсутствия ребра,
        // от ребра с нулевым весом, не прибегая к использованию константы (например, -1)
        std::vector<std::optional<int>> matrix_;
};