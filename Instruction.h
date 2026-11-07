#ifndef INSTRUCTION_H
#define INSTRUCTION_H

#include "InstructionType.h"
class CPU;
class Memory;

class Instruction {
    protected:
    unsigned short raw;
    InstructionType type;
    int r;
    int s;
    int t;
    unsigned char xy;
    public:
    Instruction(unsigned short word);
    virtual ~Instruction() {}
    unsigned short getRaw();
    virtual bool execute(CPU& cpu, Memory& mem) = 0;
    static Instruction* decode(unsigned short word);
};

#endif