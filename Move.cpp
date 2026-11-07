#include "Move.h"
#include "CPU.h"
#include "Memory.h"

Move::Move(unsigned short word) : Instruction(word) {}
bool Move::execute(CPU& cpu, Memory& mem) {
    unsigned char valueS = cpu.getReg(s);
    cpu.setReg(t, valueS);
    return true;
}