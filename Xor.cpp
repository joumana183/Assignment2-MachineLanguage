#include "Xor.h"
#include "CPU.h"
#include "Memory.h"
#include "ALU.h"

Xor::Xor(unsigned short word) : Instruction(word) {}

bool Xor::execute(CPU& cpu, Memory& mem) {
    unsigned char valueS = cpu.getReg(s);
    unsigned char valueT = cpu.getReg(t);
    ALU& alu = cpu.getALU();
    unsigned char result = alu.xorOp(valueS, valueT);
    cpu.setReg(r, result);
    return true;
}