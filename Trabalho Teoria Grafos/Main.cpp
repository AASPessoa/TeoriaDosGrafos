#include <iostream>
#include <fstream>
#include <ctime>
#include <chrono>

#include "Grafo.hpp"
#include "AGMG.hpp"
#include "Utils.hpp"

void logCSV(
    const std::string &instance,
    const std::string &algo,
    double time,
    int cost,
    unsigned seed
)
{
    std::ofstream file("results.csv", std::ios::app);

    file
    << instance << ","
    << algo << ","
    << seed << ","
    << time << ","
    << cost
    << "\n";

    file.close();
}

int main(int argc, char* argv[])
{
    if(argc < 3)
    {
        std::cout << "Uso:\n";
        std::cout << "./gmst instancia.txt greedy\n";
        std::cout << "./gmst instancia.txt randomized 0.3\n";
        std::cout << "./gmst instancia.txt reactive 300 30\n";
        return 0;
    }

    std::string instance = argv[1];
    std::string method   = argv[2];

    unsigned seed = time(nullptr);
    Utils::initialize(seed);

    std::cout << "Seed: " << seed << "\n";

    Graph graph;

    if(!graph.load(instance))
        return 0;

    GMST solver(graph);

    auto start = std::chrono::high_resolution_clock::now();

    Solution best(graph.getNumVertices(),
                  graph.getNumGroups());

    int cost = 0;

    // -----------------------------
    // GREEDY
    // -----------------------------
    if(method == "greedy")
    {
        best = solver.greedy();
    }

    // -----------------------------
    // RANDOMIZED
    // -----------------------------
    else if(method == "randomized")
    {
        double alpha = 0.3;

        if(argc >= 4)
            alpha = atof(argv[3]);

        best = solver.randomized(alpha);
    }

    // -----------------------------
    // REACTIVE
    // -----------------------------
    else if(method == "reactive")
    {
        int iterations = 300;
        int blockSize  = 30;

        if(argc >= 4)
            iterations = atoi(argv[3]);

        if(argc >= 5)
            blockSize = atoi(argv[4]);

        std::vector<double> alphas = {0.1, 0.3, 0.5, 0.8};

        best = solver.reactive(iterations,
                               blockSize,
                               alphas);
    }

    auto end = std::chrono::high_resolution_clock::now();

    std::chrono::duration<double> diff = end - start;

    cost = best.getCost();

    std::cout << "Cost: " << cost << "\n";
    std::cout << "Time: " << diff.count() << "s\n";

    logCSV(instance,
           method,
           diff.count(),
           cost,
           seed);

    return 0;
}