// Stores arrays for memory Access Patterns

// C++ class formation
#pragma once

#include "CycleCounter.hpp"
#include <array>
#include <cstdlib>
#include <print>

class MemoryAccessPatterns {

public:
  static constexpr int size = 128;

  // Sequential Array
  std::array<int, 128> sequentialArray{};

  // Random Array
  std::array<int, 128> randomArray{};

  // Localized Array
  std::array<int, 128> localizedArray{};

  // Constructor
  MemoryAccessPatterns() {

    // Sequential Array
    for (int i = 0; i < size; ++i) {
      sequentialArray[i] = i; // 0, 1, 2, ..., 127
    }

    // Random Array
    for (int i = 0; i < size; ++i) {
      randomArray[i] = std::rand() % size; // Random values between 0 and 127
    }
    // template<typename D, const int size>
    // void basic_random_access(std::array<D, size>, const unsigned long)

    // Localized Array
    for (int i = 0; i < size; ++i) {
      localizedArray[i] = i; // spatial locality executed in main.cpp
    }
  }

  template <typename D, const int size>
  static void basic_linear_access(std::array<D, size> array,
                                  const unsigned long samples) {
    std::println("Linear access begin");
    cycle_count cycles{0};
    for (unsigned long i{0}; i < samples; i++) {
      // std::print("{}, ", index % size);
      // do {
      cycles = CycleCounter::count_cycles_to_access<D, size>(
          array, {static_cast<int>(i % size)});
      //} while (cycles == 0); //mac arch work around, many samples are skipped.
      // Mac results should be completely ignored.
      // The mac architecture reports numbers, but they are not to be trusted.

      std::print(stdout, "{}, ", cycles);
    }
    std::println("\nLinear access complete");
  }

  // seed std random before calling this function
  template <typename D, const int size>
  static void basic_random_access(std::array<D, size> array,
                           const unsigned long samples) {
    std::println("Random access begin");
    cycle_count cycles{0};
    for (unsigned long i = 0; i < samples; i++) {
      // do {
      cycles = CycleCounter::count_cycles_to_access<D, size>(array, {(std::rand() % size)});
      //} while (cycles == 0);

      std::print(stdout, "{}, ", cycles);
    }
    std::println("\nRandom access complete");
  }
};