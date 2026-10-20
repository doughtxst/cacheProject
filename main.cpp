//main.cpp
#include <print>

#if __has_builtin(__builtin_readcyclecounter)
#else
# error "__builtin_readcyclecounter not available"
#endif

int  test_function();
unsigned long long count_cycles(int (*func)());

int main() {
  int const SAMPLES = 100;
  unsigned long long sample[SAMPLES];
  for(int i = 0; i < SAMPLES; i++){
    sample[i] = count_cycles(&test_function);
  }
  unsigned long long sum = 0;
  unsigned long long minimum_cycles = 10000;
  for (auto i : sample){
    sum = sum+i;
    if(i < minimum_cycles) 
      minimum_cycles = i;
  }
  unsigned long long average = sum/SAMPLES;
  std::println("{}", minimum_cycles);
  std::println("{}", average);
  return 0;
}

int test_function(){
    //std::println("{}", "TEST");
    return 0;
}

unsigned long long count_cycles(int (*func)()){
  //x86 instruction to avoid reading cycle count too early.
  #ifdef __x86_64
    asm("lfence");
  #endif
  unsigned long long count{__builtin_readcyclecounter()};
  func();
  // Theoretically gaurantees the function has 
  // fully executed before reading the cycle count. 
  // It has some overhead, but this could be accounted for.
  //#ifdef __x86_64
  //  asm("lfence");
  //#endif
  unsigned long long count2{__builtin_readcyclecounter()};
  return (count2-count);
}

