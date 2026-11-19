//main.cpp

#include <array>
#include <unordered_map>
#include <string>

#include "includes/CycleCounter.hpp"
#include "includes/MemoryAccessPatterns.hpp"
#include "includes/StatsPrinter.hpp"
#include "includes/ExportOutput.hpp"
//#include "includes/ExecutionTime.hpp"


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
void cache_linear_padded(const int, cycle_count []);
template<typename D, const int size>
void cache_random(const int, cycle_count [],long long []);
template<typename P, const int size>
void cache_random_padded(const int, cycle_count []);
template<typename P, const int size>
void cache_localized(const int, cycle_count[], long long[]);

int main() {

  static const int SAMPLES = 1000;
  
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
  cycle_count localResults[SAMPLES] = {};

  const int size = 128;

  cache_linear<uint16_t, size>(1, linearResults, linearTimes);
  cache_random<uint16_t, size>(1, randomResults, linearTimes);
  cache_localized<uint16_t, size>(1, localResults, linearTimes);
  cache_linear_padded<pad_to_fill32<uint16_t>, size>(1, linearResults);
  cache_linear_padded<byte_padded<uint64_t>, size>(1, linearResults);
  cache_random_padded<pad_to_fill64<uint16_t>, size>(1, randomResults);
  

  ExportOutput output;

  output.exportCSV(stats, SAMPLES);
  output.exportMeasurement("Linear", linearResults, linearTimes, SAMPLES);
  output.exportMeasurement("Random", randomResults, linearTimes, SAMPLES);
  output.exportMeasurement("Local", localResults, linearTimes, SAMPLES);
  delete stats; //to prevent memory leak

  return 0;

}

template<typename D, const int size>
void cache_linear(const int samples, cycle_count measurements[], long long times[]){
  //cycle_count measurements[size] = {};
  for(int i{}; i < samples; i++) {
    std::array<D, size>* basic_array = new std::array<D, size>{};
    MemoryAccessPatterns::basic_linear_access<D, size>(*basic_array, size, measurements, times);
    delete basic_array;
  }
  //return *measurements;
}

template<typename P, const int size>
void cache_linear_padded(const int samples, cycle_count measurements[]){
  //cycle_count measurements[size] = new cycle_count[size]{};
  P temp{};
  std::println(stdout, "{}, {}", sizeof(P), sizeof(temp.padding));
  for(int i{}; i < samples; i++) {
    std::array<P, size>* padded_array = new std::array<P, size>{};
    MemoryAccessPatterns::padded_linear_access<P, size>(*padded_array, size, measurements);
    delete padded_array;
  }
 //return measurements;
}
template<typename D, const int size>
void cache_random(const int samples, cycle_count measurements[], long long times[]){
  //cycle_count measurements[size] = {};
  for(int i{}; i < samples; i++) {
    std::array<D, size>* random_array = new std::array<D, size>{};
    MemoryAccessPatterns::basic_random_access<D, size>(*random_array, size, measurements, times);
    delete random_array;
  }
  //return measurements;
}

template<typename P, const int size>
void cache_random_padded(const int samples, cycle_count measurements[]){
  //cycle_count measurements[size] = {};
  P temp{};
  std::println(stdout, "{}, {}", sizeof(P), sizeof(temp.padding));
  for(int i{}; i < samples; i++) {
    std::array<P, size>* random_array = new std::array<P, size>{};
    MemoryAccessPatterns::padded_linear_access<P, size>(*random_array, size, measurements);
    delete random_array;
  }
  //return measurements;
}


template<typename D, const int size>
void cache_localized(const int samples, cycle_count measurements[], long long times[]){
  //cycle_count measurements[size] = {};
  for(int i{}; i < samples; i++) {
    std::array<D, size>* local_array = new std::array<D, size>{};
    MemoryAccessPatterns::basic_localized_access<D, size>(*local_array, size, measurements, times, 8);
    delete local_array;
  }
  //return measurements;
}