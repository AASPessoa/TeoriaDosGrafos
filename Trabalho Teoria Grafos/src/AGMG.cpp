#include "AGMG.hpp"
#include "Grupo.hpp"
#include "Utils.hpp"
#include <climits>
#include <algorithm>
#include <random>

GMST::GMST(Graph &graph): graph(graph){

}

int GMST::evaluateVertex(int vertex,const Solution &) const
{

    int sum=0;

    for(const Edge &e :
        graph.getNeighbors(vertex))
    {

        sum+=e.weight;

    }

    return sum;

}

Solution GMST::greedy()
{

    Solution solution(

        graph.getNumVertices(),

        graph.getNumGroups()

    );

    while((int)solution.getSelectedVertices().size() < graph.getNumGroups())
    {

        int bestGroup=-1;

        int bestVertex=-1;

        int bestCost=INT_MAX;

        for(int g=0; g<graph.getNumGroups(); g++)
        {

            if(solution.groupCovered(g))
                continue;

            for(int v: graph.getGroupVertices(g))
            {

                int cost=insertionCost(v,solution);

                if(cost<bestCost)
                {

                    bestCost=cost;

                    bestGroup=g;

                    bestVertex=v;

                }

            }

        }

        solution.selectVertex(

            bestVertex,

            bestGroup

        );

    }

    buildMST(solution);

    return solution;

}

int GMST::insertionCost(int vertex,const Solution& solution) const
{

    const auto& selected =solution.getSelectedVertices();

    if(selected.empty())
        return 0;

    int best = INT_MAX;

    for(int u : selected)
    {
        best = std::min(best,graph.getWeight(vertex,u));
    }

    return best;
}

void GMST::buildMST(Solution &solution)
{
    std::vector<Edge> candidateEdges;

    // 1. filtrar apenas arestas entre vértices escolhidos
    for(const Edge &e : graph.getEdges())
    {
        if(solution.isSelected(e.u) && solution.isSelected(e.v))
        {
            candidateEdges.push_back(e);
        }
    }

    // 2. ordenar por peso
    std::sort(candidateEdges.begin(),candidateEdges.end());

    // 3. Union-Find
    UnionFind uf(graph.getNumVertices());

    int totalCost = 0;

    // 4. Kruskal
    for(const Edge &e : candidateEdges)
    {
        if(uf.unite(e.u, e.v))
        {
            solution.addEdge(e);
            totalCost += e.weight;
        }
    }

    solution.setCost(totalCost);
}

int GMST::calculateTreeCost(const Solution &solution) const
{
    int cost = 0;

    for(const Edge &e : solution.getTree())
    {
        cost += e.weight;
    }

    return cost;
}

Solution GMST::randomized(double alpha)
{
    Solution solution(
        graph.getNumVertices(),
        graph.getNumGroups()
    );

    std::mt19937 &gen = Utils::generator;
    while((int)solution.getSelectedVertices().size() < graph.getNumGroups())
    {
        int bestCost = INT_MAX;
        int worstCost = 0;

        // ----------------------------
        // 1. AVALIA TODOS OS CANDIDATOS
        // ----------------------------
        struct Candidate {
            int group;
            int vertex;
            int cost;
        };

        std::vector<Candidate> candidates;

        for(int g = 0; g < graph.getNumGroups(); g++)
        {
            if(solution.groupCovered(g))
                continue;

            for(int v : graph.getGroupVertices(g))
            {
                int cost = insertionCost(v, solution);

                candidates.push_back({g, v, cost});

                if(cost < bestCost)
                    bestCost = cost;

                if(cost > worstCost)
                    worstCost = cost;
            }
        }

        // ----------------------------
        // 2. DEFINE LIMITE DA RCL
        // ----------------------------
        double threshold = bestCost + alpha * (worstCost - bestCost);

        std::vector<Candidate> RCL;

        for(const auto &c : candidates)
        {
            if(c.cost <= threshold)
                RCL.push_back(c);
        }

        // ----------------------------
        // 3. ESCOLHA ALEATÓRIA DA RCL
        // ----------------------------
        std::uniform_int_distribution<int> dist(0, RCL.size() - 1);

        Candidate chosen = RCL[dist(gen)];

        solution.selectVertex(chosen.vertex,chosen.group);
    }

    buildMST(solution);

    return solution;
}

double chooseAlpha(const std::vector<double>& alphas,const std::vector<double>& prob){
    std::mt19937 &gen = Utils::generator;
    std::discrete_distribution<int> dist(prob.begin(), prob.end());

    return alphas[dist(gen)];
}

Solution GMST::reactive(int iterations,int blockSize,std::vector<double> alphas)
{
    alphas = {0.1, 0.3, 0.5, 0.8};

    int k = alphas.size();

    quality.assign(k, 0.0);
    
    prob.assign(k, 1.0 / k);
    
    count.assign(k, 0);

    std::mt19937 &gen = Utils::generator;

    std::vector<double> quality(k, 0.0);
    std::vector<int> count(k, 0);
    std::vector<double> prob(k, 1.0 / k);

    Solution bestSolution(graph.getNumVertices(),graph.getNumGroups());

    for(int iter = 0; iter < iterations; iter++)
    {
        int alphaIndex = std::discrete_distribution<int>(prob.begin(), prob.end())(gen);

        double alpha = alphas[alphaIndex];

        Solution sol = randomized(alpha);

        count[alphaIndex]++;

        quality[alphaIndex] += sol.getCost();

        if(bestSolution.getCost() == 0 || sol.getCost() < bestSolution.getCost())
        {
            bestSolution = sol;
        }

        // -----------------------------
        // Atualização a cada bloco
        // -----------------------------
        if((iter + 1) % blockSize == 0)
        {
            double sumQuality = 0;

            for(double q : quality)
                sumQuality += q;

            for(int i = 0; i < k; i++)
            {
                if(count[i] > 0)
                    quality[i] /= count[i];

                // inverso do custo (melhor = maior peso)
                prob[i] = (1.0 / (quality[i] + 1e-9));
            }

            // normalização
            double sumProb = 0;
            for(double p : prob)
                sumProb += p;

            for(double &p : prob)
                p /= sumProb;

            // reset parcial
            fill(quality.begin(), quality.end(), 0);
            fill(count.begin(), count.end(), 0);
        }
    }

    return bestSolution;
}

