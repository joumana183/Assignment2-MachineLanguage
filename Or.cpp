#include"Or.h"
#include "CPU.h"
#include "Memory.h"
#include "ALU.h"

Or::Or(unsigned short word) : Instruction(word) {}
bool Or::execute(CPU& cpu, Memory& mem){
    unsigned char valueS = cpu.getReg(s);
    unsigned char valueT = cpu.getReg(t);
    ALU& alu = cpu.getALU();
    unsigned char result= alu.orOp(valueS, valueT);
    cpu.setReg(r, result);
    return true;
}