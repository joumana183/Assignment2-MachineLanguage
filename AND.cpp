#include "And.h"
#include "CPU.h"
#include "Memory.h"
#include "ALU.h"

And::And(unsigned short word) : Instruction(word) {}

bool And::execute(CPU& cpu, Memory& mem) {
    unsigned char valueS = cpu.getReg(s);
    unsigned char valueT = cpu.getReg(t);
    ALU& alu = cpu.getALU();
    unsigned char result = alu.andOp(valueS, valueT);
    cpu.setReg(r, result);
    return true;
}