#ifndef OR_H
#define OR_H

#include "Instruction.h"

class Or : public Instruction {
public:
    Or(unsigned short word);
    bool execute(CPU& cpu, Memory& mem) override;
};

#endif