#ifndef XOR_H
#define XOR_H

#include "Instruction.h"

class Xor : public Instruction {
public:
    Xor(unsigned short word);
    bool execute(CPU& cpu, Memory& mem) override;
};

#endif