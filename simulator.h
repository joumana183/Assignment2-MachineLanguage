#ifndef SIMULATOR_H
#define SIMULATOR_H

#include "Memory.h"
#include "CPU.h"
#include "Program.h"
#include <string>

class Simulator{
private:
    Memory memory;
    CPU cpu;
    Program Current;

public:
    Simulator();
    void reset();
    void runMenu();
    void loadFromFile(std::string path, int start);
    void stepOnce();
    void display();
};

#endif