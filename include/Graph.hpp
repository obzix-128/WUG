#pragma once

#include <vector>

class Graph
{
    private:
        int num_vertices_;
        std::vector<std::vector<int>> matrix_;

    public:
        explicit Graph(int num_vertices);

        void addEdge(int first_node, int second_node, int weight);
        int getWeight(int first_node, int second_node) const;
        int getNumVertices() const;

        void print() const;
};
