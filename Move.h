#ifndef MOVE_H
#define MOVE_H

#include "Instruction.h"

class Move : public Instruction {
public:
    Move(unsigned short word);
    bool execute(CPU& cpu, Memory& mem) override;
};

#endif