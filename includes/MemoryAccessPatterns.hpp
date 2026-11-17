// Stores arrays for memory Access Patterns

// C++ class formation
#pragma once

#include "CycleCounter.hpp"
//#include "ExportOutput.hpp"

#include <array>
#include <cstdlib>
#include <print>

using namespace std;

class MemoryAccessPatterns {

public:
  template <typename D, const int size>
  static void basic_linear_access(array<D, size> array, const unsigned long samples,
                                    cycle_count measurements[]) {

    println("Linear access begin");
    cycle_count cycles{0};


    for (unsigned long i{0}; i < samples; i++) {
     
      // measure cpu cycles
      cycles = CycleCounter::count_cycles_to_access<D, size>(
          array, {static_cast<int>(i % size)});
      
      // store measurement in array
      measurements[i] = cycles;    

      //print measurement to csv (REMOVED to prevent performance issues)
          //output.exportMeasurement("Linear", i+1, cycles);

      print(stdout, "{}, ", cycles);
    }
    println("\nLinear access complete");
  }

  // seed std random before calling this function
  template <typename D, const int size>
  static void basic_random_access(array<D, size> array, const unsigned long samples,
                                    cycle_count measurements[]) {
    
    println("Random access begin");
    cycle_count cycles{0};

    for (unsigned long i = 0; i < samples; i++) {
    
      cycles = CycleCounter::count_cycles_to_access<D, size>(
          array, {(rand() % size)});
     
      // store measurement in array
      measurements[i] = cycles;    

    //print measurement to csv (REMOVED to prevent performance issues)
    //output.exportMeasurement("Linear", i+1, cycles);


      print(stdout, "{}, ", cycles);
    }
    println("\nRandom access complete");
  }
};