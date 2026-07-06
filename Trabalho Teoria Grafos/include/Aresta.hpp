#ifndef EDGE_H
#define EDGE_H

class Edge{

public:

    int u;
    int v;
    int weight;

    Edge();

    Edge(int u,int v,int w);

    bool operator<(const Edge &other) const;

    bool operator==(const Edge &other) const;

};

#endif