//main.cpp
#include <print>
#include <unordered_map>

#if __has_builtin(__builtin_readcyclecounter)
#else
# error "__builtin_readcyclecounter not available"
#endif

typedef unsigned long long cycle_count;
typedef std::unordered_map<std::string, cycle_count> stats_map;

template<typename D, const int size>
void cache_linear(const int);
template<typename P, const int size>
void cache_linear_padded(const int);
template<typename D, const int size>
void cache_random(const int);
template<typename P, const int size>
void cache_random_padded(const int);

//data structs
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



//access pattern
template<typename D, const int size> 
void basic_linear_access(std::array<D, size>, const unsigned long);
template<typename P, const int size> 
void padded_linear_access(std::array<P, size>, const unsigned long);
template<typename D, const int size>
void basic_random_access(std::array<D, size>, const unsigned long);
template<typename P, const int size>
void padded_random_access(std::array<P, size>, const unsigned long);

//utility
void calculate_stats(int, stats_map*);
void print_stats(stats_map*);

//helper
cycle_count count_cycles_minimum();
template<typename D, const int size>
cycle_count count_cycles_to_access(std::array<D, size>, int);
template<typename P, const int size>
cycle_count count_cycles_to_access_padded(std::array<P, size>, int);

int main() {
  const int SAMPLES = 1000;
  // An unordered map for storing program statistics.
  //   On the stack for now. Implicitly constructed.
  stats_map *stats = new std::unordered_map<std::string, cycle_count>();
  // current stats are:
  // "minimum_cycles"
  // "average"
  




  // PLACEHOLDER
  // query system info

  std::srand(0);


  calculate_stats(SAMPLES, stats);
  print_stats(stats);

  const int size = 1028;
  cache_linear<uint16_t, size>(1);
  cache_random<uint16_t, size>(1);
  cache_linear_padded<pad_to_fill32<uint16_t>, size>(1);
  cache_linear_padded<byte_padded<uint64_t>, size>(1);
  cache_random_padded<pad_to_fill64<uint16_t>, size>(1);


  // Repeat above for all different variations we can store/access data.
  // Storing: Memory alignment, memory structure.
  // Load/Access: Access patterns, volatile/pointer chasing, cache manipulation (prefetch and invalidate).

  return 0;
}

//creates a temporary array and accesses it a given number of times
template<typename D, const int size>
void cache_linear(const int samples){
  for(int i{}; i < samples; i++) {
    std::array<D, size>* basic_array = new std::array<D, size>{};
    basic_linear_access<D, size>(*basic_array, size);
    delete basic_array;
  }
}

//creates a temporary array of padded data and accesses it
template<typename P, const int size>
void cache_linear_padded(const int samples){
  P temp{};
  std::println(stdout, "{}, {}", sizeof(P), sizeof(temp.padding));
  for(int i{}; i < samples; i++) {
    std::array<P, size>* padded_array = new std::array<P, size>{};
    
    padded_linear_access<P, size>(*padded_array, size);
    delete padded_array;
  }
}

//creates a temporary array and randomly accesses it a number of times
template<typename D, const int size>
void cache_random(const int samples){
  for(int i{}; i < samples; i++) {
    std::array<D, size>* random_array = new std::array<D, size>{};
    basic_random_access<D, size>(*random_array, size);
    delete random_array;
  }
}

//creates a temporary array of padded data and randomly accesses it
template<typename P, const int size>
void cache_random_padded(const int samples){
  P temp{};
  std::println(stdout, "{}, {}", sizeof(P), sizeof(temp.padding));
  for(int i{}; i < samples; i++) {
    std::array<P, size>* random_array = new std::array<P, size>{};
    padded_linear_access<P, size>(*random_array, size);
    delete random_array;
  }
}

template<typename D, const int size>
void basic_linear_access(std::array<D, size> array, const unsigned long samples){
  std::println("Linear access begin");
  cycle_count cycles{0};
  for(unsigned long i{0}; i < samples; i++) {
    cycles = count_cycles_to_access<D, size>(array, {static_cast<int>(i % size)});
    //if(!(i*sizeof(D) % 64)) // approximates set boundary along 64 byte cache line sizes
    //  std::print("LOAD ");  // load on cross
    std::print(stdout, "{}, ", cycles);
  }
  std::println("\nLinear access complete");
}

//expects some data structure/union (i.e. padded data) with a ".data" member
template<typename P, const int size>
void padded_linear_access(std::array<P, size> array, const unsigned long samples){
  std::println("Linear (padded) access begin");
  cycle_count cycles{0};
  //size_t prev = alignof(array);
  for(unsigned long i{0}; i < samples; i++) {
    cycles = count_cycles_to_access_padded<P, size>(array, {static_cast<int>(i % size)});
    // TODO approximate boundary algo
    //if(!(> i*sizeof(P) % 64)) // approximates set boundary along 64 byte cache line sizes
    //prev
    //  std::print("LOAD ");  // load on cross
    std::print(stdout, "{}, ", cycles);
  }
  std::println("\nLinear (padded) access complete");
}

// seed std random before calling this function
template<typename D, const int size>
void basic_random_access(std::array<D, size> array, const unsigned long samples){
  std::println("Random access begin");
  cycle_count cycles{0};
  for(unsigned long i = 0; i < samples; i++){
    cycles = count_cycles_to_access<D, size>(array, {std::rand() % size});
    std::print(stdout, "{}, ", cycles);
  }
  std::println("\nRandom access complete");
}

template<typename P, const int size>
void padded_random_access(std::array<P, size> array, const unsigned long samples){
  std::println("Random (padded) access begin");
  cycle_count cycles{0};
  for(unsigned long i = 0; i < samples; i++){
    cycles = count_cycles_to_access_padded<P, size>(array, {std::rand() % size});
    std::print(stdout, "{}, ", cycles);
  }
  std::println("\nRandom (padded) access complete");
}

// volatile access via pointer chasing. 
//   Read the soohamurai article on how this works
//int volatile_access (volatile  *[] array)
// used to count minimum_cycles (overhead) of counter
cycle_count count_cycles_minimum(){
  
  cycle_count count{};
  cycle_count count2{};

  #ifdef __x86_64   // x86 instruction to avoid reading
    asm("lfence");  //   cycle count too early
  #endif
  count = __builtin_readcyclecounter();
  
  #ifdef __x86_64   // Theoretically gaurantees the function has 
    asm("lfence");  //   fully executed before reading the cycle count.
  #endif            // It has some overhead, but this could be accounted for.
  count2 = __builtin_readcyclecounter();

  return (count2-count);
}

// counts cycles to access array[index]
// currently does not account for overhead
template<typename D, const int size>
cycle_count count_cycles_to_access(std::array<D, size> array, int index){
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
cycle_count count_cycles_to_access_padded(std::array<P, size> array, int index){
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

//calculates average and minimum_cycles
void calculate_stats(int samples, stats_map* stats){
  std::println("Sampling...  Number of samples: {}", samples);
  cycle_count last_count{0};
  cycle_count sum{0};
  stats -> insert_or_assign("minimum_cycles",1000000);

  for(int i = 0; i < samples; i++){
    last_count = count_cycles_minimum();
    sum += last_count;
    if(last_count < (stats -> at("minimum_cycles"))){ 
      stats -> insert_or_assign("minimum_cycles", last_count);
    }
  }
  stats -> insert_or_assign("average", (sum/samples));
}

void print_stats(stats_map* stats){
  for(const auto &stat : *stats)
    std::println(stdout,"{}: {}",stat.first, stat.second);
}
