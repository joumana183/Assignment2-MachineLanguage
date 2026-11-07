#include "Halt.h"
#include "CPU.h"
#include "Memory.h"

Halt::Halt(unsigned short word) : Instruction(word) {}

bool Halt::execute(CPU& cpu, Memory& mem){
    cpu.halt();
    return false;
}