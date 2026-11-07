#ifndef LOAD_VALUE_H
#define LOAD_VALUE_H

#include "Instruction.h"

class LoadValue : public Instruction {
public:
    LoadValue(unsigned short word);
    bool execute(CPU& cpu, Memory& mem) override;
};

#endif