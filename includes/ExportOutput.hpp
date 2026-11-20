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
  void exportCSV() {
    ofstream myFile("CacheProjectOutput.csv", ios::out);
    if (myFile.is_open()) {

      // coloumn headers
      myFile << "Access Pattern,Data Type,Sample,Pass, Access Number,Index,Cycles,Execution Time(ns)\n";

      myFile.close();

      cout << "CSV file created successfully" << endl;
    } else {
      cout << "error creating CSV file." << endl;
    }
  }

  // export individual memory access measurements
  void exportMeasurement(string pattern,
                       string dataType,
                       cycle_count measurements[],
                       long long executionTimes[],
                       int samples,
                       int passes,
                       int size) {

    ofstream myFile("CacheProjectOutput.csv",
                    ios::app); // append to initial csv file

    if (myFile.is_open()) {

      for (int i = 0; i < samples * passes * size; i++){

        int sampleNumber = i / (passes * size) + 1;
        int passNumber = (i / size) % passes + 1;
        int accessNumber = i % size + 1;

        myFile << pattern << ","
              << dataType << ","
              << sampleNumber << ","
              << passNumber << ","
              << accessNumber << ","
              << ","  // Index (not recorded yet)
              << measurements[i] << ","
              << executionTimes[i]
              << endl;
      }

      myFile.close();

      cout << pattern << "Measurement results exported.";

    } else {
      cout << "Error exporting measurement." << endl;
    }
  }





};