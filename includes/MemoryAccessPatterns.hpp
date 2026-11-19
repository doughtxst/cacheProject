//MemoryAccessPatterns.hpp

#pragma once

#include "CycleCounter.hpp"
#include "ExecutionTime.hpp"

#include <cstdlib>
#include <array>
#include <print>
#include <thread>

using namespace std;

class MemoryAccessPatterns {
public:
  //Access an array from start to finish a given number of iterations
  template <typename D, const int size>
  static void basic_linear_access (array<D, size> array, 
                                   const int iterations, 
                                   cycle_count measurements[], 
                                   long long timings[]) {
    cycle_count cycles{};
    long long time1{};
    long long time2{};

    for (int i{0}; i < iterations; i++) {
      println("Linear access: pass {} of {}", i+1, iterations);
      for (int a{}; a < size; a++){
        time1 = read_time();
        cycles = CycleCounter::count_cycles_to_access<D, size>(array,a);
        time2 = read_time();
        
        measurements[i*size+a] = cycles;
        timings[i*size+a] = calculate_time(time1, time2);
        println(stdout, "Linear, {}, {}, {},", (i*size+a), cycles, timings[i*size+a]);
      }
    }
  }

  //expects some data structure/union (intent: padded data) with a ".data" member
  template<typename P, const int size>
  static void padded_linear_access(std::array<P, size> array, 
                                   const int iterations, 
                                   cycle_count measurements[] ) {
    cycle_count cycles{};

    for(int i{0}; i < iterations; i++) {
      println("Padded(L) access: pass {} of {}", i+1, iterations);
      for(int a{}; a < size; a++) { 
        cycles = CycleCounter::count_cycles_to_access_padded<P, size>(array, a);
      
        measurements[i*size+a] = cycles;    
        println(stdout, "Padded(L), {}, {},", i*size+a, cycles);

      }
    }
  }
  
  //"invalidate the cache"
  // simply put, this just wait 'long enough' between 
  // each access to simulate the cache being flushed 
  template <typename D, const int size>
  static void invd_linear_access (array<D, size> array, 
                                   const int iterations, 
                                   cycle_count measurements[], 
                                   long long timings[]) {
    cycle_count cycles{};
    long long time1{};
    long long time2{};

    for (int i{0}; i < iterations; i++) {
      println("Linear access: pass {} of {}", i+1, iterations);
      for (int a{}; a < size; a++){
        std::this_thread::sleep_for(2ms);
        time1 = read_time();
        cycles = CycleCounter::count_cycles_to_access<D, size>(array,a);
        time2 = read_time();

        measurements[i*size+a] = cycles;
        timings[i*size+a] = calculate_time(time1, time2);
        println(stdout, "Linear, {}, {}, {},", (i*size+a), cycles, timings[i*size+a]);
      }
    }
  }

  // Like the previous function, but will prefetch after invalidating
  template <typename D, const int size>
  static void pf_invd_linear_access (array<D, size> array, 
                                   const int iterations, 
                                   cycle_count measurements[], 
                                   long long timings[]) {
    cycle_count cycles{};
    long long time1{};
    long long time2{};

    for (int i{0}; i < iterations; i++) {
      println("Linear access: pass {} of {}", i+1, iterations);
      for (int a{}; a < size; a++){
        std::this_thread::sleep_for(2ms);
        __builtin_prefetch(&array);
        time1 = read_time();
        cycles = CycleCounter::count_cycles_to_access<D, size>(array,a);
        time2 = read_time();
        
        measurements[i*size+a] = cycles;
        timings[i*size+a] = calculate_time(time1, time2);
        println(stdout, "Linear, {}, {}, {},", (i*size+a), cycles, timings[i*size+a]);
      }
    }
  }

  // seed std random before calling this function
  template <typename D, const int size>
  static void basic_random_access(array<D, size> array, 
                                  const int iterations,
                                  cycle_count measurements[], 
                                  long long timings[]) {
    cycle_count cycles{};
    long long time1{};
    long long time2{};
    const int accesses{iterations*size};
    
    for (int i{}; i < accesses; i++) {
      time1 = read_time();
      cycles = CycleCounter::count_cycles_to_access<D, size>(array, {(rand() % size)});
      time2 = read_time();
      
      measurements[i] = cycles;
      timings[i] = calculate_time(time1,time2);  
      println(stdout, "Random, {}, {}, {},", i, cycles, timings[i]);
    }
    
  }

  template<typename P, const int size>
  static void padded_random_access(std::array<P, size> array, 
                                   const int iterations, 
                                   cycle_count  measurements[]) {
    cycle_count cycles{0};
    const int accesses{iterations*size};

    for(int i{}; i < accesses; i++){
      cycles = CycleCounter::count_cycles_to_access_padded<P, size>(array, {std::rand() % size});
      
      measurements[i] = cycles;    
      println(stdout, "Padded(R), {}, {},", i, cycles);
    }
  }


  template <typename D, const int size>
  static void basic_localized_access(array<D, size> array, 
                                     const int iterations,
                                     cycle_count measurements[], 
                                     long long executionTimes[], 
                                     const int chunkSize) {

    println("Localized access begin");
    cycle_count cycles{0};
    const int accesses{iterations*size};

    //for( each chunk)
      //for( each index)
        // access and measure

    for (int i{0}; i < iterations; i++) {
      int index = (i / chunkSize * size / iterations * chunkSize + i % chunkSize) % size;
      cycles = CycleCounter::count_cycles_to_access<D, size>(array, {index});

      long long start = read_time();

      cycles = CycleCounter::count_cycles_to_access<D, size>(
          array, {index});
      
       long long end = read_time(); 

      measurements[i] = cycles;    
      print(stdout, "{}, ", cycles);

      executionTimes[i] = calculate_time(start, end);

    }
    println("\nLocalized access complete");
  }
};
