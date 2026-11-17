// Stores arrays for memory Access Patterns

// C++ class formation
#pragma once

#include "CycleCounter.hpp"
#include "ExecutionTime.hpp"
//#include "ExportOutput.hpp"

#include <array>
#include <cstdlib>
#include <print>

using namespace std;

class MemoryAccessPatterns {

public:
  template <typename D, const int size>
  static void basic_linear_access(array<D, size> array, const unsigned long samples,
                                    cycle_count measurements[], long long executionTimes[]) {

    println("Linear access begin");
    cycle_count cycles{0};


    for (unsigned long i{0}; i < samples; i++) {
     
      //start execution timer
      long long start = read_time();

      // measure cpu cycles
      cycles = CycleCounter::count_cycles_to_access<D, size>(
          array, {static_cast<int>(i % size)});
      
      //end execution timer  
       long long end = read_time(); 

      // store cycle measurement in array
      measurements[i] = cycles;    
      print(stdout, "{}, ", cycles);

      //store execution time in an array
      executionTimes[i] = calculate_time(start, end);


    }
    println("\nLinear access complete");
  }

  // seed std random before calling this function
  template <typename D, const int size>
  static void basic_random_access(array<D, size> array, const unsigned long samples,
                                    cycle_count measurements[], long long executionTimes[]) {
    
    println("Random access begin");
    cycle_count cycles{0};

    for (unsigned long i = 0; i < samples; i++) {
    
      //start execution timer
      long long start = read_time();

      cycles = CycleCounter::count_cycles_to_access<D, size>(
          array, {(rand() % size)});
     
      // store measurement in array
      measurements[i] = cycles;    
      print(stdout, "{}, ", cycles);

      //end execution timer  
       long long end = read_time(); 

     // store execution time in an array
      executionTimes[i] = calculate_time(start, end);  
    }

    println("\nRandom access complete");
  }
};