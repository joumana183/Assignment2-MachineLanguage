#ifndef PROGRAM_H
#define PROGRAM_H

#include <vector>
#include <string>
#include "Instruction.h"

class Program{
    
private:
    std::vector<Instruction*> code;
    int entry;

public:
    void clear();
    void addInstruction(Instruction* inst);
    std::vector<Instruction*> getCode();
    int getEntry();
    void setEntry(int address);
    static Program parseFile(std::string path);
};

#endif