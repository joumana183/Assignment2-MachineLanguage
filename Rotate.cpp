#include "Rotate.h"
#include "CPU.h"
#include "Memory.h"

Rotate::Rotate(unsigned short word) : Instruction(word) {}

bool Rotate::execute(CPU& cpu, Memory& mem){
    unsigned char value = cpu.getReg(r);
    for (int i = 0; i < t; i++){
        unsigned char lastBit = value & 1;
        value = (value >> 1) | (lastBit << 7);
    }
    cpu.setReg(r, value);
    return true;
}