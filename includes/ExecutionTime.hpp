// Measuring time in nanaseconds with std::chrono 

#pragma once
//#include "CycleCounter.hpp"
#include <chrono>

using namespace std;

// Reading time in nanoseconds
inline long long read_time() {

    std::chrono::steady_clock::time_point now =     //creates variable named "now" to store the current time
        std::chrono::steady_clock::now();           //time_point is the data type used to represent a point in time

    //converts time to nanaoseconds
    //duration_cast converts the elapsed time to nanoseconds
    return std::chrono::duration_cast<std::chrono::nanoseconds>(            //time_since_epoch() returns the elapsed time since the clock's reference point (turns clock reading into a number that can be subtracted)
        now.time_since_epoch()).count();                             //count() returns the result as number 
};

//calculates elapsed execution time in nanoseconds
inline long long calculate_time(long long start, long long end) {
    return end - start;
}

//calculates average execution time in nanoseconds
inline long long calculate_average_time(long long total, int samples) {
    return total / samples;
}   

class ExecutionTime {
public:

  //method for accessing each index memory location in the array
  template<typename D, const int size>
  static void access(const array<D, size>& array, int index){
   
    #ifdef __x86_64
      asm volatile("lfence" ::: "memory");
    #endif
    
   volatile D num{array[index]};
   (void)num;       //prevents compiler from eliminating the read
  
    #ifdef __x86_64
      asm volatile("lfence" ::: "memory");
    #endif
    
    return;
  }

//Linear/Sequential Execution Timer
template <typename D, const int size>
  static void linear_timer(array<D, size>& array, const unsigned long samples, long long executionTimes[]) {

    for (unsigned long i{0}; i < samples; i++) {  
        
        int index = static_cast<int>(i % size);

        //start execution timer
        long long start = read_time();

        access<D, size>(array, index);
           
        //end execution timer  
        long long end = read_time(); 

      //store execution time in an array
      executionTimes[i] = calculate_time(start, end);

    }
    println("\nLinear access timer completed.");
  }



    // Padded Linear/Sequential Execution Timer
  template<typename P, const int size>
  static void padded_linear_access(std::array<P, size>& array, const unsigned long samples, long long executionTimes[]){
    std::println("Linear (padded) access begin");

    for(unsigned long i{0}; i < samples; i++) {

        int index = static_cast<int>(i % size);
      
  //start execution timer
        long long start = read_time();

        access<P, size>(array, index);
           
      
      //end execution timer  
        long long end = read_time(); 

      //store execution time in an array
      executionTimes[i] = calculate_time(start, end);
    }
    std::println("\nPadded Linear execution access complete");
  }

  // Random Execution Timer
  template <typename D, const int size>
  static void random_timer(array<D, size>& array, const unsigned long samples,
                                    long long executionTimes[]) {
    
    for (unsigned long i = 0; i < samples; i++) {
    
int index = rand() % size;

        //start execution timer
        long long start = read_time();

      access<D, size>(array, index);
     
      //end execution timer  
        long long end = read_time(); 

      //store execution time in an array
      executionTimes[i] = calculate_time(start, end);
    }

    println("\nRandom access execution timer completed.");
  }

 // Padded Random Execution Timer

template<typename P, const int size>
  static void padded_random_access(array<P, size>& array, const unsigned long samples, long long executionTimes[]){
   
    

    for(unsigned long i = 0; i < samples; i++){

int index = rand() % size;

        //start execution timer
        long long start = read_time();

      access<P, size>(array, index);

    //end execution timer  
        long long end = read_time(); 

    //store execution time in an array
      executionTimes[i] = calculate_time(start, end); 

      
    }
    std::println("\nPadded Random access execution timer completed.");
  }



  //Localized Execution Timer

};