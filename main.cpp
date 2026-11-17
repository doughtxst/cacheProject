//main.cpp


#include "includes/CycleCounter.hpp"
#include "includes/MemoryAccessPatterns.hpp"
#include "includes/StatsPrinter.hpp"
#include "includes/ExportOutput.hpp"
//#include "includes/ExecutionTime.hpp"


#include <array>
#include <unordered_map>
#include <string>

#include <print>

#if __has_builtin(__builtin_readcyclecounter)
#else
# error "__builtin_readcyclecounter not available"
#endif

using namespace std;

int main() {

  static const int SAMPLES = 1000;
  
  stats_map *stats = new unordered_map<string, cycle_count>();

  CycleCounter::calculate_stats(SAMPLES, stats);
  StatsPrinter::print_stats(stats);


// create arrays to store cycle measurements
cycle_count linearResults[SAMPLES] = {};
cycle_count randomResults[SAMPLES] = {};

//arrays to store execution times
long long linearTimes[SAMPLES] = {};
long long randomTimes[SAMPLES] = {};
  

  //basic_data_struct basic_array[32] = new basic_data_struct[32]{};
  const int size = 128;
  array<uint16_t, size>* basic_array = new array<uint16_t, size>{};
  MemoryAccessPatterns::basic_linear_access<uint16_t, size>(*basic_array, size,linearResults, linearTimes);
  delete basic_array;

  array<uint16_t, size>* random_array = new array<uint16_t, size>{};
  MemoryAccessPatterns::basic_random_access<uint16_t, size>(*random_array, size,randomResults, randomTimes);
  delete random_array;

  //calls export function
  ExportOutput output;

  output.exportCSV(stats, SAMPLES);

  //export measurement times
  output.exportMeasurement("Linear", linearResults, linearTimes, size);
  output.exportMeasurement("Random", randomResults, randomTimes, size);


  delete stats; //to prevent memory leak

  return 0;
}

