#ifndef ROTATE_H
#define ROTATE_H

#include "Instruction.h"

class Rotate : public Instruction {
public:
    Rotate(unsigned short word);
    bool execute(CPU& cpu, Memory& mem) override;
};

#endif