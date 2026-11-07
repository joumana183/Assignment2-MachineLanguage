#include "Output.h"
#include "CPU.h"
#include "Memory.h"

Output::Output(unsigned short word)
    : Instruction(word)
{
}

bool Output::execute(CPU& cpu, Memory& mem)
{
    unsigned char value = cpu.getReg(r);

    cpu.writeScreen(value);

    return true;
}