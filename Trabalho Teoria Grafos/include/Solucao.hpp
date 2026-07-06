#ifndef SOLUTION_H
#define SOLUTION_H

#include <vector>
#include "Aresta.hpp"

class Solution{

private:

    std::vector<int> selectedVertices;

    std::vector<bool> selected;

    std::vector<bool> coveredGroups;

    std::vector<Edge> tree;

    int totalCost;

    std::vector<int> representative;

public:

    Solution();

    Solution(int numVertices,int numGroups);

    void selectVertex(int vertex,int group);

    bool isSelected(int vertex) const;

    bool groupCovered(int group) const;

    void clear();

    void addEdge(const Edge &edge);

    void setCost(int cost);

    int getCost() const;

    const std::vector<int>& getSelectedVertices() const;

    const std::vector<Edge>& getTree() const;

    int getRepresentative(int group) const;

};

#endif