// Measuring cycle counts with __builtin_readcyclecounter()

#pragma once
#include <array>
#include <unordered_map>
#include <string>
#include <print>

using namespace std;

using cycle_count = unsigned long long;
typedef unordered_map<string, cycle_count> stats_map;


cycle_count count_cycles_minimum();
template<typename D, const int size>
cycle_count count_cycles_to_access(std::array<D, size>, int);
template<typename P, const int size>
cycle_count count_cycles_to_access_padded(std::array<P, size>, int);

void calculate_stats(int, stats_map*);
void print_stats(stats_map*);

// template for accessing an element in an array
//  D = data type, size = number of elements
template <typename D, const int size>
inline D access(const array<D, size> &array, int index) {
  return array[index];
}

class CycleCounter {
private:


public:

  // calculates average and minimum_cycles (using an empty function)
  static void calculate_stats(int samples, stats_map *stats) {
    println("Sampling...  Number of samples: {}", samples);
    cycle_count last_count{0};
    cycle_count sum{0};
    stats->insert_or_assign("minimum_cycles", 1000000);

    for (int i = 0; i < samples; i++) {
      do {
        last_count = count_cycles_minimum();
      } while (last_count == 0); 
      sum += last_count;
      if (last_count < (stats->at("minimum_cycles"))) {
        stats->insert_or_assign("minimum_cycles", last_count);
      }
    }
   
    stats->insert_or_assign("average", (sum / samples));
  }


  static cycle_count count_cycles_minimum(){
    // x86 instruction to avoid reading cycle count too early.
    cycle_count count{};
    cycle_count count2{};
    
    #ifdef __x86_64
      asm("lfence");
    #endif
    count = __builtin_readcyclecounter();
    
    #ifdef __x86_64
      asm("lfence");
    #endif
    count2 = __builtin_readcyclecounter();
    
    return (count2 - count);
  }
  // counts cycles to access array[index]
  // currently does not account for overhead
  template<typename D, const int size>
  static cycle_count count_cycles_to_access(std::array<D, size> array, int index){
    /* Using -fno-inline-functions, the compiler won't inline this function.
       It must account for any array to passed into the function. Otherwise, 
         it would know that the array is zeroed out, and that the value (0) 
         does not need to be read.
       To allow inline optimization in other parts of the code (i.e. header files), 
         use -finline-hint-functions.
     */

    cycle_count count{};
    cycle_count count2{};

    #ifdef __x86_64
      asm("lfence");
    #endif
    count = __builtin_readcyclecounter();
    
    D num{array[index]};
  
    #ifdef __x86_64
      asm("lfence");
    #endif
    count2 = __builtin_readcyclecounter();
    
    return (count2-count+num);
    }
  
  //expects some data structure/union (i.e. padded data) with a ".data" member
  template<typename P, const int size>
  static cycle_count count_cycles_to_access_padded(std::array<P, size> array, int index){
    /* Using -fno-inline-functions, the compiler won't inline this function.
       It must account for any array to passed into the function. Otherwise, 
         it would know that the array is zeroed out, and that the value (0) 
         does not need to be read.
       To allow inline optimization in other parts of the code (i.e. header files), 
         use -finline-hint-functions.
     */
  
    cycle_count count{};
    cycle_count count2{};
  
    #ifdef __x86_64
      asm("lfence");
    #endif
    count = __builtin_readcyclecounter();
    
    auto num{array[index].data};
  
    #ifdef __x86_64
      asm("lfence");
    #endif
    count2 = __builtin_readcyclecounter();
    
    return (count2-count+num);
  }

};
