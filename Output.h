#ifndef OUTPUT_H
#define OUTPUT_H

#include "Instruction.h"

class Output : public Instruction
{
public:
    Output(unsigned short word);

    bool execute(CPU& cpu, Memory& mem) override;
};

#endif