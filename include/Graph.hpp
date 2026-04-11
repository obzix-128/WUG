#pragma once

#include <vector>
#include <optional>
#include <ostream>

// Представление взвешенного неориентированного графа с помощью матрицы смежности
class Graph
{
    public:
        explicit Graph(int num_vertices);

        void addEdge(int first_node, int second_node, int weight);
        std::optional<int> getWeight(int first_node, int second_node) const;
        int getNumVertices() const;
        
        #ifdef _DEBUG
        friend std::ostream& operator<<(std::ostream& os, const Graph& graph);
        #endif // _DEBUG

    private:
        int num_vertices_;
        // Использование std::optional позволяет отделить случай отсутствия ребра,
        // от ребра с нулевым весом, не прибегая к использованию константы (например, -1)
        std::vector<std::vector<std::optional<int>>> matrix_;
};
