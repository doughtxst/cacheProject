// Measuring cycle counts with __builtin_readcyclecounter()

#pragma once
#include <array>
#include <unordered_map>
#include <string>
#include <print>



using cycle_count = unsigned long long;
typedef std::unordered_map<std::string, cycle_count> stats_map;


// template for accessing an element in an array
//  D = data type, size = number of elements
template <typename D, const int size>
inline D access(const std::array<D, size> &array, int index) {
  return array[index];
}

class CycleCounter {
private:
  static int empty_function() {
    // std::println("{}", "TEST");
    return 0;
  }

public:
  // separate function signature for specifically counting an access
  // a more elegant solution would be to cast as std::function (with its args)
  template <typename D, const int size>
  static cycle_count count_cycles_to_access(std::array<D, size> array, int index) {
    // x86 instruction to avoid reading cycle count too early.
    cycle_count count{};
    cycle_count count2{};
#ifdef __x86_64
    asm("lfence");
#endif
    count = __builtin_readcyclecounter();
    access<D, size>(array, index);

    // #ifdef __x86_64   // Theoretically gaurantees the function has
    //   asm("lfence");  // fully executed before reading the cycle count.
    // #endif            // It has some overhead, but this could be accounted
    // for

    count2 = __builtin_readcyclecounter();

    return (count2 - count);
  }

  // calculates average and minimum_cycles (using an empty function)
  static void calculate_stats(int samples, stats_map *stats) {
    std::println("Sampling...  Number of samples: {}", samples);
    cycle_count last_count{0};
    cycle_count sum{0};
    stats->insert_or_assign("minimum_cycles", 1000000);

    for (int i = 0; i < samples; i++) {
      do {
        last_count = count_cycles(&empty_function);
      } while (last_count == 0); // mac arch workaround
      // std::print("{}, ", last_count);
      sum += last_count;
      if (last_count < (stats->at("minimum_cycles"))) {
        stats->insert_or_assign("minimum_cycles", last_count);
      }
    }
    // std::println(stdout, "total: {}, {}",sum,samples);
    stats->insert_or_assign("average", (sum / samples));
  }

  // currently has a bug where the ARM-based mac will report 0.
  //   unavoidable with this method.
  //   should use the performance counters instead.
  // if this is changed, then count_cycles_to_access should reflect that
  static cycle_count count_cycles(int (*func)()) {
    // x86 instruction to avoid reading cycle count too early.
    cycle_count count{};
    cycle_count count2{};
#ifdef __x86_64
    asm("lfence");
#endif
    count = __builtin_readcyclecounter();
    func();

    // #ifdef __x86_64   // Theoretically gaurantees the function has
    //   asm("lfence");  // fully executed before reading the cycle count.
    // #endif            // It has some overhead, but this could be accounted
    // for

    count2 = __builtin_readcyclecounter();

    return (count2 - count);
  }
};
