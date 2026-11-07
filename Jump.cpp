#include "Jump.h"
#include "CPU.h"
#include "Memory.h"

Jump::Jump(unsigned short word) : Instruction(word) {}

bool Jump::execute(CPU& cpu, Memory& mem){
    unsigned char valueR = cpu.getReg(r);
    unsigned char value0 = cpu.getReg(0);
    if (valueR == value0){
        cpu.jump(xy);
    }
    return true;
}