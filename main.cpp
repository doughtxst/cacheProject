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

//Function declatations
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
void sample_localized(cycle_count[], long long[]);

//Experiment settings
static const int SAMPLES{2}; // number of allocations (1 array allocation per sample)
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

//1. Linear Array
  cycle_count* linearResults = new cycle_count[accesses]{};
  long long* linearTimes = new long long[accesses]{};
  sample_linear<uint16_t, SIZE>(linearResults, linearTimes);

 //2. Invalidated Linear Array 
cycle_count* invalidatedResults = new cycle_count[accesses]{};
long long* invalidatedTimes = new long long[accesses]{};
sample_invalidate<uint16_t, SIZE>(invalidatedResults, invalidatedTimes);

//3. Prefetch & Invalidated Linear Array
cycle_count* prefetchResults = new cycle_count[accesses]{};
long long* prefetchTimes = new long long[accesses]{};
sample_invalidate_and_prefetch<uint16_t, SIZE>(prefetchResults, prefetchTimes);

//4. Padded Linear Array
  cycle_count* paddedLinearResults = new cycle_count[accesses]{};
  long long* paddedLinearTimes = new long long[accesses]{};
  sample_linear_padded<byte_padded<uint16_t>, SIZE>(paddedLinearResults, paddedLinearTimes);
  
 //5. Padded Random Array 
  cycle_count* paddedRandomResults = new cycle_count[accesses]{};
  long long* paddedRandomTimes = new long long[accesses]{};
  sample_random_padded<pad_to_fill64<uint16_t>, SIZE>(paddedRandomResults, paddedRandomTimes);
  
//6. Padded Localized Array   
  cycle_count* localResults = new cycle_count[accesses]{};
  long long* localTimes = new long long[accesses]{};
  sample_localized<uint16_t, SIZE>(localResults, localTimes);

  //6. Random Array   
  cycle_count* randomResults = new cycle_count[accesses]{};
  long long* randomTimes = new long long[accesses]{};
  sample_random<uint16_t, SIZE>(randomResults, randomTimes);


 //Export all measurements to CSV 
  ExportOutput output;
  output.exportCSV();

  output.exportMeasurement("Linear", "uint16_t",
                             linearResults, linearTimes,
                             SAMPLES, PASSES, SIZE);

  output.exportMeasurement("Invalidated Linear", "uint16_t",
                             invalidatedResults, invalidatedTimes,
                             SAMPLES, PASSES, SIZE);

  output.exportMeasurement("Prefetch & Invalidated Linear", "uint16_t",
                             prefetchResults, prefetchTimes,
                             SAMPLES, PASSES, SIZE);

  output.exportMeasurement("Padded Linear", "byte_padded<uint16_t>",
                             paddedLinearResults, paddedLinearTimes,
                             SAMPLES, PASSES, SIZE);

  output.exportMeasurement("Padded Random", "pad_to_fill64<uint16_t>",
                             paddedRandomResults, paddedRandomTimes,
                             SAMPLES, PASSES, SIZE);

  output.exportMeasurement("Local", "uint16_t",
                             localResults, localTimes,
                             SAMPLES, PASSES, SIZE);   
                             
  output.exportMeasurement("Random", "uint16_t",
                             randomResults, randomTimes,
                             SAMPLES, PASSES, SIZE);                             

  
 // free allocated memory
  delete stats;

  delete[] linearResults;
  delete[] linearTimes;

  delete[] invalidatedResults;
  delete[] invalidatedTimes;

  delete[] prefetchResults;
  delete[] prefetchTimes;

  delete[] paddedLinearResults;
  delete[] paddedLinearTimes;

  delete[] paddedRandomResults;
  delete[] paddedRandomTimes;

  delete[] localResults;
  delete[] localTimes;

  delete[] randomResults;
  delete[] randomTimes;

return 0;
}

//Method for Linear/Sequential Array
template<typename D, const int size>
void sample_linear(cycle_count measurements[], long long times[]) {
  for(int i{}; i < SAMPLES; i++) {
    println("\nLinear Allocated");
    std::array<D, size>* basic_array = new std::array<D, size>{};
    MemoryAccessPatterns::basic_linear_access<D, size>(*basic_array, PASSES, &measurements[i*PASSES*SIZE]);
    ExecutionTime::linear_timer<D, size>(*basic_array, PASSES, &times[i*PASSES*SIZE]);
    delete basic_array;
    println("Linear access complete");
  }
  println("Linear sampling complete");
}


//Method for Invalidated Linear/Sequential Array
template<typename D, const int size>
void sample_invalidate(cycle_count measurements[], long long times[]) {
  for(int i{}; i < SAMPLES; i++) {
    println("\nLinear (invalidated) Allocated");
    std::array<D, size>* basic_array = new std::array<D, size>{};
    MemoryAccessPatterns::invd_linear_access<D, size>(*basic_array, PASSES, &measurements[i*PASSES*SIZE]);
    ExecutionTime::invd_linear_access<D, size>(*basic_array, PASSES, &times[i*PASSES*SIZE]);
    delete basic_array;
    println("Linear (invalidated) access complete");
  }
  println("Linear (invalidated) sampling complete");
}


//Method for Prefetch & Invalidated Linear/Sequential Array
template<typename D, const int size>
void sample_invalidate_and_prefetch(cycle_count measurements[], long long times[]) {
  for(int i{}; i < SAMPLES; i++) {
    println("\nLinear (invd and pf) Allocated");
    std::array<D, size>* basic_array = new std::array<D, size>{};
    MemoryAccessPatterns::pf_invd_linear_access<D, size>(*basic_array, PASSES, &measurements[i*PASSES*SIZE]);
    ExecutionTime::pf_invd_linear_access<D, size>(*basic_array, PASSES, &times[i*PASSES*SIZE]);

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
    MemoryAccessPatterns::padded_linear_access<P, size>(*padded_array, PASSES, &measurements[i*PASSES*SIZE]);
    ExecutionTime::padded_linear_access<P, size>(*padded_array, PASSES, &times[i*PASSES*SIZE]);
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
    MemoryAccessPatterns::basic_random_access<D, size>(*random_array, PASSES, &measurements[i*PASSES*SIZE]);
    ExecutionTime::random_timer<D, size>(*random_array, PASSES, &times[i*PASSES*SIZE]);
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
    MemoryAccessPatterns::padded_random_access<P, size>(*random_array, PASSES, &measurements[i*PASSES*SIZE]);
    ExecutionTime::padded_random_access<P, size>(*random_array, PASSES, &times[i*PASSES*SIZE]);
    delete random_array;
    println("Padded(R) access complete");
  }
  println("Padded(R) sampling complete");
}

//Method for Localized Array
template<typename D, const int size>
void sample_localized(cycle_count measurements[], long long times[]){
  for(int i{}; i < SAMPLES; i++) {
    println("\nLocalized Allocated");
    std::array<D, size>* local_array = new std::array<D, size>{};
    MemoryAccessPatterns::basic_localized_access<D, size>(*local_array, PASSES, &measurements[i*PASSES*SIZE],  8);
    ExecutionTime::basic_localized_access<D, size>(*local_array, PASSES, &times[i*PASSES*SIZE], 8);
    delete local_array;
    println("Localized access complete");
  }
  println("Localized sampling complete");
}