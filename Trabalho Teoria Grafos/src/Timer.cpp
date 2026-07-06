#include "Timer.hpp"

void Timer::start(){

    begin=std::chrono::high_resolution_clock::now();

}

double Timer::stop(){

    auto end=std::chrono::high_resolution_clock::now();

    std::chrono::duration<double> diff=end-begin;

    return diff.count();

}