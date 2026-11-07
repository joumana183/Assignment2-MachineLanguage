#ifndef HALT_H
#define HALT_H

#include "Instruction.h"

class Halt : public Instruction {
public:
    Halt(unsigned short word);
    bool execute(CPU& cpu, Memory& mem) override;
};

#endif