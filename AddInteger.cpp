#include "AddInteger.h"
#include "CPU.h"
#include "Memory.h"
AddInteger::AddInteger(unsigned short word): Instruction(word){}
bool AddInteger::execute(CPU& cpu, Memory& mem) {
    unsigned char valueS = cpu.getReg(s);
    unsigned char valueT = cpu.getReg(t);
    ALU& alu = cpu.getALU();
    unsigned char result = alu.add(valueS, valueT);
    cpu.setReg(r, result);
    return true;
}
