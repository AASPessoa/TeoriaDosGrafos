#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <string>
#include "Aresta.hpp"

class Graph {

private:

    int numVertices;
    int numEdges;
    int numGroups;

    // Lista de arestas
    std::vector<Edge> edges;

    // Lista de adjacência
    std::vector<std::vector<Edge>> adjacencyList;

    // Matriz de pesos
    std::vector<std::vector<int>> weight;

    // Grupo de cada vértice
    std::vector<int> vertexGroup;

    // Vértices de cada grupo
    std::vector<std::vector<int>> groups;

public:

    Graph();

    bool load(const std::string &filename);

    int getNumVertices() const;

    int getNumEdges() const;

    int getNumGroups() const;

    const std::vector<Edge>& getEdges() const;

    int getVertexGroup(int vertex) const;

    const std::vector<int>& getGroupVertices(int group) const;
    
    int getWeight(int u,int v) const;


    const std::vector<Edge>& getNeighbors(int vertex) const;

};

#endif