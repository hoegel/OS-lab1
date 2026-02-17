#include <windows.h>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <fstream>
#include <string>

struct employee {
    int num;
    char name[10];
    double hours;
};

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cout << "Usage: Creator <filename> <num_records>\n";
        return 1;
    }

    std::string filename = argv[1];
    int count = std::stoi(argv[2]);

    if (count <= 0) {
        printf("Invalid number of records.\n");
        return 1;
    }

    std::ofstream out(filename, std::ios::binary);
    if (!out)
    {
        std::cout << "\ncannot create binfile\n";
        return 1;
    }

    employee emp;

    for (int i = 0; i < count; ++i) {
        std::cout << "Enter employee #" << i + 1 << " (num name hours): ";
        std::cin >> emp.num;
        std::cin >> emp.name;
        std::cin >> emp.hours;

        out.write(reinterpret_cast<const char*>(&emp), sizeof(emp));
        if (!out) {
            std::cerr << "Error writing to file\n";
            return 1;
        }
    }
    out.close();
    std::cout << "creator success";

    return 0;
}
