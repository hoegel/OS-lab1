#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <Windows.h>

struct employee {
    int num;
    char name[10];
    double hours;
};

int main(int argc, char* argv[]) {
    if (argc != 4) {
        std::cout << "error: invalid arguments for Reporter.exe! correct: <binary_filename> <report_filename> <pay_per_hour>\n";
        return 1;
    }

    std::string binFileName = argv[1];
    std::string repFileName = argv[2];
    double payPerHour = std::stod(argv[3]);

    std::ifstream binFile(binFileName, std::ios::binary);
    if (!binFile) {
        std::cout << "error: cannot open binary file " << binFileName << '\n';
        return 1;
    }

    std::vector<employee> employees;
    employee emp;

    while (binFile.read(reinterpret_cast<char*>(&emp), sizeof(emp))) {
        employees.push_back(emp);
    }

    if (!binFile.eof()) {
        std::cerr << "error reading binary file\n";
        return 1;
    }
    binFile.close();

    std::sort(employees.begin(), employees.end(),
        [](const employee& a, const employee& b) {
            return a.num < b.num;
        });

    std::ofstream repFile(repFileName);
    if (!repFile) {
        std::cerr << "error: cannot create report file " << repFileName << '\n';
        return 1;
    }

    repFile << "report for \"" << binFileName << "\"\n";
    repFile << "identification number, name, hours, salary\n";

    for (const auto& e : employees) {
        double salary = e.hours * payPerHour;
        repFile << e.num << ", "
            << e.name << ", "
            << std::fixed << std::setprecision(2)
            << e.hours << ", "
            << salary << '\n';
    }

    repFile.close();
    std::cout << "кeport successfully created: " << repFileName << '\n';
    return 0;
}
