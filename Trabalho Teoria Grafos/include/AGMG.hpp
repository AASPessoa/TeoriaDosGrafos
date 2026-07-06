#ifndef GMST_H
#define GMST_H

#include "Grafo.hpp"
#include "Solucao.hpp"

class GMST{

private:

    Graph &graph;

    std::vector<double> alphas;

    std::vector<double> quality;

    std::vector<double> prob;

    std::vector<int> count;

    int evaluateVertex(int vertex,const Solution &solution) const;

    int calculateTreeCost(const Solution &solution) const;

    void buildMST(Solution &solution);

public:

    GMST(Graph &graph);

    Solution greedy();

    int insertionCost(int vertex,const Solution& solution) const;

    Solution randomized(double alpha);

    Solution reactive(int iterations,int blockSize,std::vector<double> alphas);


};

#endif