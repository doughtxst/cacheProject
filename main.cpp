//main.cpp

#include <array>
#include <unordered_map>
#include <string>

#include "includes/CycleCounter.hpp"
#include "includes/MemoryAccessPatterns.hpp"
#include "includes/StatsPrinter.hpp"
#include "includes/ExportOutput.hpp"
#include "includes/ExecutionTime.hpp"


#if __has_builtin(__builtin_readcyclecounter)
#else
# error "__builtin_readcyclecounter not available"
#endif

using namespace std;

// only need to specify packed attribute once
template<typename D>
union [[gnu::packed]] byte_padded{
  D data;
  char8_t padding[(sizeof(D) + 1)]{};
};
template<typename D>
union word_padded{
  D data;
  char8_t padding[sizeof(D) + 2]{};
};
template<typename D>
union pad_to_fill32{
  D data;
  char8_t padding[sizeof(D) + (4 - sizeof(D) % 4)]{};
};
template<typename D>
union pad_to_fill64{
  D data;
  char8_t padding[sizeof(D) + (8 - sizeof(D) % 8)]{};
};

template<typename D, const int size>
void sample_linear(cycle_count [], long long []);
template<typename P, const int size>
void sample_linear_padded(cycle_count [], long long []);
template<typename D, const int size>
void sample_invalidate(cycle_count [], long long []);
template<typename D, const int size>
void sample_invalidate_and_prefetch(cycle_count [], long long []);
template<typename D, const int size>
void sample_random(cycle_count [], long long []);
template<typename P, const int size>
void sample_random_padded(cycle_count [], long long []);
template<typename D, const int size>
void sample_localized(cycle_count[], long long[]);;


static const int SAMPLES{1}; // number of allocations (1 array allocation per sample)
static const int PASSES{2};  // number of passes  (1 access per index per pass)
static const int SIZE{256};   // number of indexes (1 access per index)
// total # of accesses (per pattern) = SAMPLES*passes*size
static const int accesses{SAMPLES*PASSES*SIZE};

// Access type
// Data types
// Sample number 
// Pass number
// Index being accessed
// Cycles to Access
// Time to access

int main() {

  static const int STATS_SAMPLES{1000}; // to create program stats
  stats_map *stats = new unordered_map<string, cycle_count>();
  // current stats are:
  // "minimum_cycles"
  // "average"

  // PLACEHOLDER
  // query system info (is it possible to do this at compile time?)

  CycleCounter::calculate_stats(STATS_SAMPLES, stats);
  StatsPrinter::print_stats(stats);


  cycle_count* linearResults = new cycle_count[accesses]{};
  long long* linearTimes = new long long[accesses]{};
  sample_invalidate<uint16_t, SIZE>(linearResults, linearTimes);
  //sample_linear_padded<pad_to_fill32<uint16_t>, size>(iterations, linearResults);
  //sample_linear_padded<byte_padded<uint64_t>, size>(iterations, linearResults);
  
  cycle_count* paddedLinearResults = new cycle_count[accesses]{};
  long long* paddedLinearTimes = new long long[accesses]{};
  sample_random_padded<byte_padded<uint16_t>, SIZE>(paddedLinearResults, paddedLinearTimes);
  
  cycle_count* paddedRandomResults = new cycle_count[accesses]{};
  long long* paddedRandomTimes = new long long[accesses]{};
  sample_random_padded<pad_to_fill64<uint16_t>, SIZE>(paddedRandomResults, paddedRandomTimes);
  
  cycle_count* localResults = new cycle_count[accesses]{};
  long long* localTimes = new long long[accesses]{};
  sample_localized<uint16_t, SIZE>(localResults, localTimes);

  ExportOutput output;
  output.exportCSV();
  output.exportMeasurement("Linear", linearResults, linearTimes, accesses);
  output.exportMeasurement("Padded Linear", paddedLinearResults, paddedLinearTimes, accesses);
  output.exportMeasurement("Padded Random", paddedRandomResults, paddedRandomTimes, accesses);
  output.exportMeasurement("Local", localResults, localTimes, accesses);

  return 0;
}

//Method for Linear/Sequential Array
template<typename D, const int size>
void sample_linear(cycle_count measurements[], long long times[]) {
  for(int i{}; i < SAMPLES; i++) {
    println("\nLinear Allocated");
    std::array<D, size>* basic_array = new std::array<D, size>{};
    MemoryAccessPatterns::basic_linear_access<D, size>(*basic_array, size, measurements);
    ExecutionTime::linear_timer<D, size>(*basic_array, size, times);
    delete basic_array;
    println("Linear access complete");
  }
  println("Linear sampling complete");
}

template<typename D, const int size>
void sample_invalidate(cycle_count measurements[], long long times[]) {
  for(int i{}; i < 1; i++) {
    println("\nLinear (invalidated) Allocated");
    std::array<D, size>* basic_array = new std::array<D, size>{};
    MemoryAccessPatterns::invd_linear_access<D, size>(*basic_array, PASSES, measurements, times);
    delete basic_array;
    println("Linear (invalidated) access complete");
  }
  println("Linear (invalidated) sampling complete");
}

template<typename D, const int size>
void sample_invalidate_and_prefetch(cycle_count measurements[], long long times[]) {
  for(int i{}; i < 1; i++) {
    println("\nLinear (invd and pf) Allocated");
    std::array<D, size>* basic_array = new std::array<D, size>{};
    MemoryAccessPatterns::pf_invd_linear_access<D, size>(*basic_array, PASSES, measurements, times);
    delete basic_array;
    println("Linear (invd and pf) access complete");
  }
  println("Linear (invd and pf) sampling complete");
}

//Method for Padded Linear/Sequential Array
template<typename P, const int size>
void sample_linear_padded(cycle_count measurements[], long long times[]) {
  for(int i{}; i < SAMPLES; i++) {
    println("\nPadded(L) Allocated");
    std::array<P, size>* padded_array = new std::array<P, size>{};
    MemoryAccessPatterns::padded_linear_access<P, size>(*padded_array, PASSES, measurements);
    ExecutionTime::padded_linear_access<P, size>(*padded_array, PASSES, times);
    delete padded_array;
    println("Padded(L) access complete");
  }
  println("Padded(L) sampling complete");
}

//Method for Random Array
template<typename D, const int size>
void sample_random(cycle_count measurements[], long long times[]){
  for(int i{}; i < SAMPLES; i++) {
    println("\nRandom Allocated");
    std::array<D, size>* random_array = new std::array<D, size>{};
    MemoryAccessPatterns::basic_random_access<D, size>(*random_array, PASSES, measurements);
    ExecutionTime::random_timer<D, size>(*random_array, PASSES, times);
    delete random_array;
    println("Random access complete");
  }
  println("Random sampling complete");
}

//Method for Padded Random Array
template<typename P, const int size>
void sample_random_padded(cycle_count measurements[], long long times[]) {
  for(int i{}; i < SAMPLES; i++) {
    println("\nPadded(R) Allocated");
    std::array<P, size>* random_array = new std::array<P, size>{};
    MemoryAccessPatterns::padded_random_access<P, size>(*random_array, PASSES, measurements);
    ExecutionTime::padded_random_access<P, size>(*random_array, PASSES, times);
    delete random_array;
    println("Padded(R) access complete");
  }
  println("Padded(R) sampling complete");
}


template<typename D, const int size>
void sample_localized(cycle_count measurements[], long long times[]){
  for(int i{}; i < SAMPLES; i++) {
    println("\nLocalized Allocated");
    std::array<D, size>* local_array = new std::array<D, size>{};
    MemoryAccessPatterns::basic_localized_access<D, size>(*local_array, PASSES, measurements, times, 8);
    delete local_array;
    println("Localized access complete");
  }
  println("Localized sampling complete");
}