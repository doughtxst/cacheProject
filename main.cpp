//main.cpp


#include "includes/CycleCounter.hpp"
#include "includes/MemoryAccessPatterns.hpp"
#include "includes/StatsPrinter.hpp"
#include "includes/ExportOutput.hpp"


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
  // An unordered map for storing program statistics.
  //   On the stack for now. Implicitly constructed.
  stats_map *stats = new unordered_map<string, cycle_count>();
  // current stats are:
  // "minimum_cycles"
  // "average"

  // PLACEHOLDER
  // query system info (is it possible to do this at compile time?)
  // create structs (consteval the data size)
  // *should* have assert tests with 'sizeof(struct)' to confirm

  CycleCounter::calculate_stats(SAMPLES, stats);
  StatsPrinter::print_stats(stats);


// create arrays to store cycle measurements
cycle_count linearResults[SAMPLES] = {};
cycle_count randomResults[SAMPLES] = {};

  

  //basic_data_struct basic_array[32] = new basic_data_struct[32]{};
  const int size = 128;
  array<uint16_t, size>* basic_array = new array<uint16_t, size>{};
  MemoryAccessPatterns::basic_linear_access<uint16_t, size>(*basic_array, size/*128*/,linearResults);
  delete basic_array;

  array<uint16_t, size>* random_array = new array<uint16_t, size>{};
  MemoryAccessPatterns::basic_random_access<uint16_t, size>(*random_array, size/*128*/,randomResults);
  delete random_array;

  // PLACEHOLDER
  //  create array (ON THE HEAP) with a number of elements. 
  //    Access elements of the array in a patterned loop. 
  //    Record results.
  //  delete array.
  // Repeat above for all different variations we can store/access data.
  // Storing: Memory alignment, memory structure.
  // Load/Access: Access patterns, volatile/pointer chasing, cache manipulation (prefetch and invalidate).


  //calls export function
  ExportOutput output;

  output.exportCSV(stats, SAMPLES);

  output.exportMeasurement("Linear", linearResults, SAMPLES);

  output.exportMeasurement("Random", randomResults, SAMPLES);

  delete stats; //to prevent memory leak

  return 0;
}

