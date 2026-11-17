// Exports outputs to .csv file to analyze data in excel

// fstream - include read (ios::in), write (ios::out), append (ios::app)
// ofstream - write only (will overwrite existing file) (ios::out)
// ifstream - read only (ios::in)

#pragma once
#include "CycleCounter.hpp"
#include <fstream>
#include <iostream>
// #include <string>

using namespace std;

class ExportOutput {

public:
  void exportCSV(stats_map *stats, int samples) {
    ofstream myFile("CacheProjectOutput.csv", ios::out);
    if (myFile.is_open()) {

      // coloumn headers
      myFile << "Access Pattern,Sample,Cycles,Average Cycles, Minimum Cycles,Execution Time(ns)\n";

      // pull existing results from stats_map
      myFile << "Summary," << samples << ",," << stats->at("average") << ","
             << stats->at("minimum_cycles") << endl;

      myFile.close();

      cout << "CSV file created successfully" << endl;
    } else {
      cout << "error creating CSV file." << endl;
    }
  }

  // export individual memory access measurements
  void exportMeasurement(string pattern, cycle_count measurements[], long long executionTimes[], int samples) {

    ofstream myFile("CacheProjectOutput.csv",
                    ios::app); // append to initial csv file

    if (myFile.is_open()) {

      for (int i = 0; i < samples; i++){

        myFile << pattern << "," 
          << i+1 << "," 
          << measurements[i] << ",,," 
          <<executionTimes[i]
          << endl;
      }

      myFile.close();

      cout << pattern << "Measurement results exported.";

    } else {
      cout << "Error exporting measurement." << endl;
    }
  }





};