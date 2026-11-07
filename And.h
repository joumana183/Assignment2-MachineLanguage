#ifndef AND_H
#define AND_H

#include"Instruction.h"

class And : public Instruction{
    public:
    And(unsigned short word);
    bool execute(CPU& cpu, Memory& mem) override;
};

#endif