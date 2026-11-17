// Measuring time in nanaseconds with std::chrono 

#pragma once
#include <chrono>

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

};