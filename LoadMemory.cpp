#include "LoadMemory.h"
#include "CPU.h"
#include "Memory.h"

LoadMemory::LoadMemory(unsigned short word) : Instruction(word) {}

bool LoadMemory::execute(CPU& cpu, Memory& mem) {
    unsigned char value = mem.read(xy);
    cpu.setReg(r, value);
    return true;
}