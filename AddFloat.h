#ifndef ADD_FLOAT_H
#define ADD_FLOAT_H

#include "Instruction.h"

class AddFloat : public Instruction {
public:
    AddFloat(unsigned short word);
    bool execute(CPU& cpu, Memory& mem) override;
};

#endif