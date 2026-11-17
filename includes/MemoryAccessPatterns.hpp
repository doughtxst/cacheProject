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
      cycles = CycleCounter::count_cycles_to_access<D, size>(array, {static_cast<int>(i % size)});
      measurements[i] = cycles;    

      //print measurement to csv (REMOVED to prevent performance issues)
          //output.exportMeasurement("Linear", i+1, cycles);

      print(stdout, "{}, ", cycles);
    }
    println("\nLinear access complete");
  }

  //expects some data structure/union (i.e. padded data) with a ".data" member
  template<typename P, const int size>
  static void padded_linear_access(std::array<P, size> array, const unsigned long samples, cycle_count measurements[]){
    std::println("Linear (padded) access begin");
    cycle_count cycles{0};
    //size_t prev = alignof(array);
    for(unsigned long i{0}; i < samples; i++) {
      cycles = CycleCounter::count_cycles_to_access_padded<P, size>(array, {static_cast<int>(i % size)});
       measurements[i] = cycles;    
      // TODO approximate boundary algo
      //if(!(> i*sizeof(P) % 64)) // approximates set boundary along 64 byte cache line sizes
      //prev
      //  std::print("LOAD ");  // load on cross
      std::print(stdout, "{}, ", cycles);
    }
    std::println("\nLinear (padded) access complete");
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


  template<typename P, const int size>
  static void padded_random_access(std::array<P, size> array, const unsigned long samples, cycle_count  measurements[]){
    std::println("Random (padded) access begin");
    cycle_count cycles{0};
    for(unsigned long i = 0; i < samples; i++){
      cycles = CycleCounter::count_cycles_to_access_padded<P, size>(array, {std::rand() % size});
       measurements[i] = cycles;    
      std::print(stdout, "{}, ", cycles);
    }
    std::println("\nRandom (padded) access complete");
  }


};