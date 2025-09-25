#ifndef GRADEBOOK_H
#define GRADEBOOK_H

#include <string>
#include <iosfwd>


const int MAX_STUDENTS = 200;
const int NUM_TESTS = 5;


int  readData(std::istream& fin, std::string names[], double scores[][NUM_TESTS]);
void computeAverages(const double scores[][NUM_TESTS], double averages[], int count);


void printReport(const std::string names[],
    const double scores[][NUM_TESTS],
    const double averages[], int count);

void runGradeBook();

#endif
