#ifndef UTILS_H
#define UTILS_H

#include <random>

class Utils{

public:

    static std::mt19937 generator;

    static void initialize(unsigned seed);

};

#endif