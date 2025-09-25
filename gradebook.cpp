#include "pch.h"
#include "gradebook.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <string>

using std::cout;
using std::cerr;
using std::endl;
using std::string;


int readData(std::istream& fin, std::string names[], double scores[][NUM_TESTS]) {
    int count = 0;
    string line;

    while (std::getline(fin, line) && count < MAX_STUDENTS) {
        if (line.empty()) continue;
        std::istringstream iss(line);

        string name;
        if (!(iss >> name)) continue;
        names[count] = name;

        for (int j = 0; j < NUM_TESTS; ++j) {
            if (!(iss >> scores[count][j])) {
                scores[count][j] = 0.0; // missing score -> 0
            }
        }
        ++count;
    }
    return count;
}

void computeAverages(const double scores[][NUM_TESTS], double averages[], int count) {
    for (int i = 0; i < count; ++i) {
        double sum = 0.0;
        for (int j = 0; j < NUM_TESTS; ++j) {
            sum += scores[i][j];
        }
        averages[i] = sum / NUM_TESTS;
    }
}

char letterFromAverage(double avg) {
    if (avg >= 90.0) return 'A';
    if (avg >= 80.0) return 'B';
    if (avg >= 70.0) return 'C';
    if (avg >= 60.0) return 'D';
    return 'F';
}

void printReport(const std::string names[],
    const double scores[][NUM_TESTS],
    const double averages[], int count) {

    const int nameW = 18;
    const int testW = 8;
    const int avgW = 10;
    const int gradeW = 8;

    cout << "\n================ Grade Book Report ================\n";
    cout << std::left << std::setw(nameW) << "Name";
    for (int j = 0; j < NUM_TESTS; ++j) {
        cout << std::right << std::setw(testW) << ("T" + std::to_string(j + 1));
    }
    cout << std::right << std::setw(avgW) << "Average"
        << std::setw(gradeW) << "Grade" << "\n";

    cout << std::setfill('-')
        << std::setw(nameW + NUM_TESTS * testW + avgW + gradeW) << "-"
        << "\n";
    cout << std::setfill(' ');

    cout << std::fixed << std::setprecision(2);
    for (int i = 0; i < count; ++i) {
        cout << std::left << std::setw(nameW) << names[i];
        for (int j = 0; j < NUM_TESTS; ++j) {
            cout << std::right << std::setw(testW) << scores[i][j];
        }
        cout << std::right << std::setw(avgW) << averages[i]
            << std::setw(gradeW) << letterFromAverage(averages[i]) << "\n";
    }
    cout << "===================================================\n";
}

void runGradeBook() {
    std::string names[MAX_STUDENTS];
    double scores[MAX_STUDENTS][NUM_TESTS];
    double averages[MAX_STUDENTS];

    const char* fname = "StudentGrades.txt";
    const char* candidates[] = {
        "StudentGrades.txt",
        ".\\StudentGrades.txt",
        "..\\StudentGrades.txt",
        "..\\..\\StudentGrades.txt",
        "../StudentGrades.txt",
        "../../StudentGrades.txt"
    };

    std::ifstream fin;
    int opened_index = -1;
    for (int i = 0; i < (int)(sizeof(candidates) / sizeof(candidates[0])); ++i) {
        fin.clear();
        fin.open(candidates[i]);
        if (fin) { opened_index = i; break; }
    }

    if (opened_index == -1) {
        cerr << "Error: Could not open '" << fname << "'.\n"
            << "Tried relative paths:\n";
        for (int i = 0; i < (int)(sizeof(candidates) / sizeof(candidates[0])); ++i) {
            cerr << "  " << candidates[i] << "\n";
        }
        cerr << "\nFix one of these:\n"
            << " - Put StudentGrades.txt next to the .exe (Debug/ or x64/Debug/), or\n"
            << " - Set Project Properties -> Debugging -> Working Directory to $(ProjectDir), or\n"
            << " - Copy StudentGrades.txt to that working directory.\n";
        return;
    }
    else {
        cout << "Opened: " << candidates[opened_index] << "\n";
    }

    int count = readData(fin, names, scores);
    computeAverages(scores, averages, count);
    printReport(names, scores, averages, count);
}
