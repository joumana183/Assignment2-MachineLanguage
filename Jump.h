#ifndef JUMP_H
#define JUMP_H

#include "Instruction.h"

class Jump : public Instruction {
public:
    Jump(unsigned short word);
    bool execute(CPU& cpu, Memory& mem) override;
};

#endif