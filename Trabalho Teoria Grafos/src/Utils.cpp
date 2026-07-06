#include "Utils.hpp"

std::mt19937 Utils::generator;

void Utils::initialize(unsigned seed){

    generator.seed(seed);

}