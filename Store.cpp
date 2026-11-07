#include "Store.h"
#include "CPU.h"
#include "Memory.h"

Store::Store(unsigned short word) : Instruction(word) {}

bool Store::execute(CPU& cpu, Memory& mem) {
    unsigned char value = cpu.getReg(r);
    mem.write(xy, value);
    return true;
}