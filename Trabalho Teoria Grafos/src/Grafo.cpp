#include "Grafo.hpp"

#include <fstream>
#include <iostream>

Graph::Graph() {

    numVertices = 0;
    numEdges = 0;
    numGroups = 0;

}

bool Graph::load(const std::string &filename){

    std::ifstream file(filename);

    if(!file){

        std::cout<<"Erro ao abrir "<<filename<<std::endl;
        return false;

    }

    /*
       Formato esperado

       n m g

       grupo(v1)
       grupo(v2)
       ...

       u v peso
       ...
    */

    file >> numVertices >> numEdges >> numGroups;

    const int INF = 1000000000;

    adjacencyList.clear();

    adjacencyList.resize(numVertices+1);

    weight.assign(numVertices+1,std::vector<int>(numVertices+1,INF));

    for(int i=1;i<=numVertices;i++){
        weight[i][i]=0;
    }


    vertexGroup.resize(numVertices+1);

    groups.clear();
    groups.resize(numGroups);

    for(int v=1; v<=numVertices; v++){

        int g;

        file >> g;

        vertexGroup[v]=g;

        groups[g].push_back(v);

    }

    edges.clear();

    for(int i=0;i<numEdges;i++){

        int u,v,w;

        file>>u>>v>>w;

        Edge e(u,v,w);

        edges.push_back(e);

        adjacencyList[u].push_back(e);

        adjacencyList[v].push_back(Edge(v,u,w));

        weight[u][v]=w;

        weight[v][u]=w;

    }

    file.close();

    return true;

}

int Graph::getNumVertices() const{

    return numVertices;

}

int Graph::getNumEdges() const{

    return numEdges;

}

int Graph::getNumGroups() const{

    return numGroups;

}

const std::vector<Edge>& Graph::getEdges() const{

    return edges;

}

int Graph::getVertexGroup(int vertex) const{

    return vertexGroup[vertex];

}

const std::vector<int>& Graph::getGroupVertices(int group) const{

    return groups[group];

}

int Graph::getWeight(int u,int v) const{

    return weight[u][v];

}

const std::vector<Edge>& Graph::getNeighbors(int vertex) const{

    return adjacencyList[vertex];

}