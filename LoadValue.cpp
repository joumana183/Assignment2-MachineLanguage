#include "LoadValue.h"
#include "CPU.h"
#include "Memory.h"

LoadValue::LoadValue(unsigned short word) : Instruction(word) {}

bool LoadValue::execute(CPU& cpu, Memory& mem) {
    unsigned char value = xy;
    cpu.setReg(r, value);
    return true;
}