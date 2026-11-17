// displays performance results

#pragma once

#include <print>
#include "CycleCounter.hpp"

//Prints the number of samples and summary of the results
inline void print_results (int samples, cycle_count average, 
                            cycle_count minimum) {
        std::println("Number of Samples: {}", samples);
        std::println("Average: {}", average);
        std::println("Minimum number of cycles: {}", minimum);
}

//Prints the beginning of an access pattern
inline void print_begin(const char* pattern) {
    std::println("{} access begin", pattern);
}

//Prints each individual CPU counter measurement
inline void print_measurement(cycle_count measurement) {
    std::println("{}, ", measurement);
}

//Prints the end of an access pattern
inline void print_end(const char* pattern) {
    std::println("{} access complete", pattern);
    }


class StatsPrinter {
public:

static void print_stats(stats_map* stats){
  for(const auto &stat : *stats)
    std::println(stdout,"{}: {}",stat.first, stat.second);
}

};