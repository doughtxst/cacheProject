// displays performance results

#pragma once

#include <print>
#include "CycleCounter.hpp"

class StatsPrinter {
public:

static void print_stats(stats_map* stats){
  for(const auto &stat : *stats)
    std::println(stdout,"{}: {}",stat.first, stat.second);
  }
};