#ifndef ADD_INTEGER_H
#define ADD_INTEGER_H

#include "Instruction.h"

class AddInteger : public Instruction{
    public:
    AddInteger(unsigned short word);
    bool execute(CPU& cpu, Memory& mem) override;
};

#endif