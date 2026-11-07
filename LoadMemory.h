#ifndef LOAD_MEMORY_H
#define LOAD_MEMORY_H

#include "Instruction.h"

class LoadMemory : public Instruction {
public:
    LoadMemory(unsigned short word);
    bool execute(CPU& cpu, Memory& mem) override;
};

#endif