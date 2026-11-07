#ifndef STORE_H
#define STORE_H

#include "Instruction.h"

class Store : public Instruction {
public:
    Store(unsigned short word);
    bool execute(CPU& cpu, Memory& mem) override;
};

#endif