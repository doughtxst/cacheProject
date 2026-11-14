//main.cpp
#include <print>
#include <unordered_map>

#if __has_builtin(__builtin_readcyclecounter)
#else
# error "__builtin_readcyclecounter not available"
#endif

typedef unsigned long long cycle_count;
typedef std::unordered_map<std::string, cycle_count> stats_map;

//access type
template<typename D, const int size> 
int access(std::array<D, size>, int);
//int volatile_access();

//access pattern
template<typename D, const int size> 
void basic_linear_access(std::array<D, size>, const long unsigned);
template<typename D, const int size>
void basic_random_access(std::array<D, size>, const unsigned long);
 
//utility
int empty_function();
void calculate_stats(int, stats_map*);
void print_stats(stats_map*);
cycle_count count_cycles(int (*)());

template<typename D, const int size>
cycle_count count_cycles_to_access(std::array<D, size>, int);
//structs
//struct basic_data_struct { 
//  uint16_t d{};
//};


int main() {
  static const int SAMPLES = 1000;
  // An unordered map for storing program statistics.
  //   On the stack for now. Implicitly constructed.
  stats_map *stats = new std::unordered_map<std::string, cycle_count>();
  // current stats are:
  // "minimum_cycles"
  // "average"

  // PLACEHOLDER
  // query system info (is it possible to do this at compile time?)
  // create structs (consteval the data size)
  // *should* have assert tests with 'sizeof(struct)' to confirm

  calculate_stats(SAMPLES, stats);
  print_stats(stats);

  //basic_data_struct basic_array[32] = new basic_data_struct[32]{};
  const int size = 128;
  std::array<uint16_t, size>* basic_array = new std::array<uint16_t, size>{};
  basic_linear_access<uint16_t, size>(*basic_array, size/*128*/);
  delete basic_array;

  std::array<uint16_t, size>* random_array = new std::array<uint16_t, size>{};
  basic_random_access<uint16_t, size>(*random_array, size/*128*/);
  delete random_array;

  // PLACEHOLDER
  //  create array (ON THE HEAP) with a number of elements. 
  //    Access elements of the array in a patterned loop. 
  //    Record results.
  //  delete array.
  // Repeat above for all different variations we can store/access data.
  // Storing: Memory alignment, memory structure.
  // Load/Access: Access patterns, volatile/pointer chasing, cache manipulation (prefetch and invalidate).

  return 0;
}

inline int empty_function(){
    //std::println("{}", "TEST");
    return 0;
}

//inputs should be number of access, struct to allocate, and the size of the array
template<typename D, const int size>
void basic_linear_access(std::array<D, size> array, const unsigned long samples){
  std::println("Linear access begin");
  cycle_count cycles{0};
  for(unsigned long i{0}; i < samples; i++) {
    //std::print("{}, ", index % size);
    //do {
      cycles = count_cycles_to_access<D, size>(array, {static_cast<int>(i % size)});
    //} while (cycles == 0); //mac arch work around, many samples are skipped.
    // Mac results should be completely ignored.
    // The mac architecture reports numbers, but they are not to be trusted.

    std::print(stdout, "{}, ", cycles);
  }
  std::println("\nLinear access complete");
}

// seed std random before calling this function
template<typename D, const int size>
void basic_random_access(std::array<D, size> array, const unsigned long samples){
  std::println("Random access begin");
  cycle_count cycles{0};
  for(unsigned long i = 0; i < samples; i++){
    //do {
    cycles = count_cycles_to_access<D, size>(array, {(std::rand() % size)});
    //} while (cycles == 0);

    std::print(stdout, "{}, ", cycles);
  }
  std::println("\nRandom access complete");
}


// volatile access via pointer chasing. 
//   Read the soohamurai article on how this works
//int volatile_access (volatile  *[] array)

// currently has a bug where the ARM-based mac will report 0.
//   unavoidable with this method. 
//   should use the performance counters instead.
// if this is changed, then count_cycles_to_access should reflect that
cycle_count count_cycles(int (*func)()){
  //x86 instruction to avoid reading cycle count too early.
  cycle_count count{};
  cycle_count count2{};
  #ifdef __x86_64
    asm("lfence");
  #endif
  count = __builtin_readcyclecounter();
  func();
  
  //#ifdef __x86_64   // Theoretically gaurantees the function has 
  //  asm("lfence");  // fully executed before reading the cycle count.
  //#endif            // It has some overhead, but this could be accounted for

  count2 = __builtin_readcyclecounter();

  return (count2-count);
}

// typed array access.
template<typename D, const int size>
inline int access(std::array<D, size> array, int index){
  return array[index];
}

// separate function signature for specifically counting an access
// a more elegant solution would be to cast as std::function (with its args)
template<typename D, const int size>
cycle_count count_cycles_to_access(std::array<D, size> array, int index){
  //x86 instruction to avoid reading cycle count too early.
  cycle_count count{};
  cycle_count count2{};
  #ifdef __x86_64
    asm("lfence");
  #endif
  count = __builtin_readcyclecounter();
  access<D, size>(array, index);
  
  //#ifdef __x86_64   // Theoretically gaurantees the function has 
  //  asm("lfence");  // fully executed before reading the cycle count.
  //#endif            // It has some overhead, but this could be accounted for

  count2 = __builtin_readcyclecounter();

  return (count2-count);
}

//calculates average and minimum_cycles (using an empty function)
void calculate_stats(int samples, stats_map* stats){
  std::println("Sampling...  Number of samples: {}", samples);
  cycle_count last_count{0};
  cycle_count sum{0};
  stats -> insert_or_assign("minimum_cycles",1000000);

  for(int i = 0; i < samples; i++){
    do { 
      last_count = count_cycles(&empty_function);
    } while (last_count == 0); //mac arch workaround
    //std::print("{}, ", last_count);
    sum += last_count;
    if(last_count < (stats -> at("minimum_cycles"))){ 
      stats -> insert_or_assign("minimum_cycles", last_count);
    }
  }
  //std::println(stdout, "total: {}, {}",sum,samples);
  stats -> insert_or_assign("average", (sum/samples));
}

void print_stats(stats_map* stats){
  for(const auto &stat : *stats)
    std::println(stdout,"{}: {}",stat.first, stat.second);
}
