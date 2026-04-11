#pragma once

#include <vector>
#include <optional>
#include <ostream>

class Graph
{
    public:
        explicit Graph(int num_vertices);

        void addEdge(int first_node, int second_node, int weight);
        std::optional<int> getWeight(int first_node, int second_node) const;
        int getNumVertices() const;

        friend std::ostream& operator<<(std::ostream& os, const Graph& graph);

    private:
        int num_vertices_;
        std::vector<std::vector<std::optional<int>>> matrix_;
};
