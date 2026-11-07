#include "AddFloat.h"
#include "CPU.h"
#include "Memory.h"
#include "ALU.h"

AddFloat::AddFloat(unsigned short word)
    : Instruction(word) {}

bool AddFloat::execute(CPU& cpu, Memory& mem) {
    unsigned char valueS = cpu.getReg(s);
    unsigned char valueT = cpu.getReg(t);
    ALU& alu = cpu.getALU();
    unsigned char result = alu.addFloatingPoint(valueS, valueT);
    cpu.setReg(r, result);
    return true;
}