#include <windows.h>
#include <iostream>
#include <string>
#include <vector>
#include <fstream>

struct employee {
    int num;
    char name[10];
    double hours;
};

void printBinaryFile(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file) {
        std::cout << "error: cannot open binary file\n";
        return;
    }
    employee emp;
    std::cout << "\ncontents of binary file " << filename << ":\n";
    int count = 0;
    while (file.read(reinterpret_cast<char*>(&emp), sizeof(emp))) {
        std::cout << "record " << ++count << ": num = " << emp.num
            << ", name = " << emp.name
            << ", hours = " << emp.hours << '\n';
    }
    file.close();
    std::cout << '\n';
}

void printTextFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file) {
        std::cout << "error: cannot open report file\n";
        return;
    }
    std::cout << "\ncontents of report file " << filename << ":\n";
    std::string line;
    while (std::getline(file, line)) {
        std::cout << line << '\n';
    }
    file.close();
    std::cout << '\n';
}

bool runProcess(const std::string& cmdLine) {
    STARTUPINFOA si;
    ZeroMemory(&si, sizeof(STARTUPINFO));
    si.cb = sizeof(si);
    PROCESS_INFORMATION pi = {};

    std::vector<char> mutableCmd(cmdLine.begin(), cmdLine.end());
    mutableCmd.push_back('\0');

    if (!CreateProcessA(
        nullptr,
        mutableCmd.data(),  
        nullptr,               // атрибуты безопасности процесса
        nullptr,               // атрибуты безопасности потока
        FALSE,                 // дескрипторы не наследуются
        CREATE_NEW_CONSOLE,    // создать новое окно консоли
        nullptr,               // окружение (наследуется)
        nullptr,               // текущий каталог (тот же)
        &si,                   // STARTUPINFO
        &pi))                  // PROCESS_INFORMATION
    {
        std::cerr << "failed to create process\n";
        return false;
    }

    WaitForSingleObject(pi.hProcess, INFINITE);

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);

    return true;
}

int main() {
    std::string binFileName;
    int numRecords;

    std::cout << "enter binary filename: ";
    std::cin >> binFileName;
    std::cout << "enter number of records: ";
    std::cin >> numRecords;

    std::string cmdCreator = "Creator.exe " + binFileName + " " + std::to_string(numRecords);
    if (!runProcess(cmdCreator)) return 1;

    printBinaryFile(binFileName);

    std::string reportFileName;
    double payPerHour;

    std::cout << "enter report filename: ";
    std::cin >> reportFileName;
    std::cout << "enter pay per hour: ";
    std::cin >> payPerHour;

    std::string cmdReporter = "Reporter.exe " + binFileName + " " + reportFileName + " " + std::to_string(payPerHour);
    if (!runProcess(cmdReporter)) {
        return 1;
    }

    printTextFile(reportFileName);

    system("pause");

    return 0;
}
