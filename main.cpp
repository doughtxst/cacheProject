//main.cpp
#include <print>
#include <unordered_map>
#include <array>
#include <string>

#if __has_builtin(__builtin_readcyclecounter)
#else
# error "__builtin_readcyclecounter not available"
#endif

typedef unsigned long long cycle_count;
typedef std::unordered_map<std::string, cycle_count> stats_map;

//access type
template<typename data_structure, int size> 
int access(std::array<data_structure, size>*, int);
//int volatile_access();

//utility
int empty_function();
void calculate_stats(int, stats_map*);
void print_stats(stats_map*);
cycle_count count_cycles(int (*)());

// Kiana - Sequential Memory Access Pattern
int sequential_access(int* sequentialArray,int size);


// Random Memory Access Pattern (Luke)
int random_access(int* randomArray,int size);

int main() {
  static int const SAMPLES = 1000;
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

  // PLACEHOLDER
  //  create array (ON THE HEAP) with a number of elements. 
  //    Access elements of the array in a patterned loop. 
  //    Record results.
  //  delete array.
  // Repeat above for all different variations we can store/access data.
  // Storing: Memory alignment, memory structure.
  // Load/Access: Access patterns, volatile/pointer chasing, cache manipulation (prefetch and invalidate).

  //--------------------------------------------------
  //Kiana's Sequential Memory Access Pattern

  //set the size of the sequential array
  int sequentialArraySize = 10000;

  //create the sequential array on the heap
  int* sequentialArray = new int[sequentialArraySize];

  //fill array
  for(int i = 0; i < sequentialArraySize; i++){
    sequentialArray[i] = i;
  }

  //access the array sequentially
  int sequentialResult = 
          sequential_access(sequentialArray, sequentialArraySize);

  std::println("Sequential access result: {}", sequentialResult);

  // delete the allocated memory 
  delete[] sequentialArray;


 // end of Kiana's Sequential Memory Access Pattern
  // -------------------------------------------------------

  
  //Random Memory Access Pattern (Luke)

  //set the size of the array
  int randomArraySize = 10000;

  //create the array on the heap
  int* randomArray = new int[randomArraySize];

  //fill array
  for(int i = 0; i < randomArraySize; i++){
    randomArray[i] = i;
  }

  //access the array randomly
  int randomResult = 
          random_access(randomArray, randomArraySize);

  std::println("Random access result: {}", randomResult);

  delete[] randomArray;

  return 0;
}

int empty_function(){
    //std::println("{}", "TEST");
    return 0;
}

// Standard array access.
template<typename data_structure, int size>
int access(std::array<data_structure, size>* array, int index){
  return array[index];
}

// volatile access via pointer chasing. 
//   Read the soohamurai article on how this works
//int volatile_access (volatile  *[] array)

//calculates average and minimum_cycles (using an empty function)
void calculate_stats(int samples, stats_map* stats){
  std::println("Sampling...  Number of samples: {}", samples);
  cycle_count last_count{std::numeric_limits<cycle_count>::max()}; //really high number
  cycle_count sum{0};
  stats -> insert_or_assign("minimum_cycles",std::numeric_limits<cycle_count>::max());

  for(int i = 0; i < samples; i++){
    last_count = count_cycles(&empty_function);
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

// currently has a bug where the ARM-based mac will report 0.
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

//Kiana's Sequential Memory Access Pattern Implementation
int sequential_access(int* sequentialArray,int size){
  int sum = 0;
  for(int i = 0; i < size; i++){
    sum += sequentialArray[i];
  }
  return sum;
}

//Random Access Pattern (Luke)
int random_access(int* randomArray,int size){
  int sum = 0;
  for(int i = 0; i < size; i++){
    int index = std::rand() % size;
    sum += randomArray[index];
  }
  return sum;
}