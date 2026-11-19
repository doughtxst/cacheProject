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
  char8_t padding[sizeof(D) + 8 - sizeof(D) % 8]{};
};

template<typename D, const int size>
void cache_linear(const int, cycle_count [], long long[]);
template<typename P, const int size>
void cache_linear_padded(const int, cycle_count [], long long []);
template<typename D, const int size>
void cache_random(const int, cycle_count [],long long []);
template<typename P, const int size>
void cache_random_padded(const int, cycle_count [], long long[]);

int main() {

  static const int SAMPLES = 128;
  
  stats_map *stats = new unordered_map<string, cycle_count>();
  // current stats are:
  // "minimum_cycles"
  // "average"

  // PLACEHOLDER
  // query system info (is it possible to do this at compile time?)

  CycleCounter::calculate_stats(SAMPLES, stats);
  StatsPrinter::print_stats(stats);




  // create arrays to store cycle measurements
  cycle_count linearResults[SAMPLES] = {};
  long long linearTimes[SAMPLES] = {};
  cycle_count randomResults[SAMPLES] = {};
  long long randomTimes[SAMPLES] = {};

  // Padded Linear
cycle_count paddedLinearResults[SAMPLES] = {};
long long paddedLinearTimes[SAMPLES] = {};

// Padded Random
cycle_count paddedRandomResults[SAMPLES] = {};
long long paddedRandomTimes[SAMPLES] = {};

  const int size = 128;

  cache_linear<uint16_t, size>(1,linearResults, linearTimes);
  cache_random<uint16_t, size>(1, randomResults, randomTimes);
  cache_linear_padded<pad_to_fill32<uint16_t>, size>(1, paddedLinearResults, paddedLinearTimes);
  //cache_linear_padded<byte_padded<uint64_t>, size>(1, paddedLinearResults, paddedLinearTimes);
  cache_random_padded<pad_to_fill64<uint16_t>, size>(1, paddedRandomResults,paddedRandomTimes);
  

  ExportOutput output;

  output.exportCSV();
  
  //exports to csv
  output.exportMeasurement("Linear", linearResults, linearTimes, SAMPLES);
  output.exportMeasurement("Random", randomResults, randomTimes, SAMPLES);
  output.exportMeasurement("Padded Linear", paddedLinearResults,paddedLinearTimes,SAMPLES);
  output.exportMeasurement("Padded Random", paddedRandomResults,paddedRandomTimes,SAMPLES);

  delete stats; //to prevent memory leak

  return 0;

}


//Method for Linear/Sequential Array
template<typename D, const int size>
void cache_linear(const int samples, cycle_count measurements[], long long times[]){
  //cycle_count measurements[size] = {};
  for(int i{}; i < samples; i++) {
    std::array<D, size>* basic_array = new std::array<D, size>{};
    
    //Cycle Counter
    MemoryAccessPatterns::basic_linear_access<D, size>(*basic_array, size, measurements);
    
    //Execution Timer
    ExecutionTime::linear_timer<D, size>(*basic_array, size, times);
    
    delete basic_array;
  }
  //return *measurements;
}

//Method for Padded Linear/Sequential Array
template<typename P, const int size>
void cache_linear_padded(const int samples, cycle_count measurements[], long long times[]){
  //cycle_count measurements[size] = new cycle_count[size]{};
  P temp{};
  std::println(stdout, "{}, {}", sizeof(P), sizeof(temp.padding));
  for(int i{}; i < samples; i++) {
    std::array<P, size>* padded_array = new std::array<P, size>{};
   //Cycle Counter
  MemoryAccessPatterns::padded_linear_access<P, size>(*padded_array, size, measurements);
    
  //Execution Timer
  ExecutionTime::padded_linear_access<P, size>(*padded_array, size, times);
    
    delete padded_array;
  }
 //return measurements;
}

//Method for Random Array
template<typename D, const int size>
void cache_random(const int samples, cycle_count measurements[], long long times[]){
  //cycle_count measurements[size] = {};
  for(int i{}; i < samples; i++) {
    std::array<D, size>* random_array = new std::array<D, size>{};
    
    //Cycle Counter
    MemoryAccessPatterns::basic_random_access<D, size>(*random_array, size, measurements);
    
    //Execution Timer
    ExecutionTime::random_timer<D, size>(*random_array, size, times);

    delete random_array;
  }
  //return measurements;
}

//Method for Padded Random Array
template<typename P, const int size>
void cache_random_padded(const int samples, cycle_count measurements[], long long times[]){
  //cycle_count measurements[size] = {};
  P temp{};
  std::println(stdout, "{}, {}", sizeof(P), sizeof(temp.padding));
  for(int i{}; i < samples; i++) {
    std::array<P, size>* random_array = new std::array<P, size>{};
    
    //Cycle Counter
    MemoryAccessPatterns::padded_random_access<P, size>(*random_array, size, measurements);
    
    //Execution Timer
ExecutionTime::padded_random_access<P, size>(*random_array, size, times);

    delete random_array;
  }
 

}