#include "Aresta.hpp"

Edge::Edge() {}

Edge::Edge(int u, int v, int w)
{
    this->u = u;
    this->v = v;
    this->weight = w;
}

bool Edge::operator<(const Edge &other) const
{
    return weight < other.weight;
}