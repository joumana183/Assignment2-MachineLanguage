#include "CPU.h"
#include <iostream>
using namespace std;

CPU::CPU(Memory& mem) : memory(mem){
    pc = 0;
    ir = 0;
    halted = false;
}

bool CPU::load(Program& p){
    int address = p.getEntry();
    int programSize = p.getCode().size() * 2;

    if (address < 0 || address + programSize > 256)
        return false;

    for (Instruction* inst : p.getCode()){
        if (inst == nullptr)
            return false;
        unsigned short word = inst->getRaw();
        memory.write(address, (word >> 8) & 0xFF);
        memory.write(address + 1, word & 0xFF);
        address += 2;
    }
    pc = p.getEntry();
    halted = false;
    ir = 0;
    return true;
}

bool CPU::step(){
    if (halted)
        return false;

    if (pc < 0 || pc + 1 >= 256){
        cout << "Error: PC is outside memory boundaries!" << endl;
        halted = true;
        return false;
    }

    unsigned char high = memory.read(pc);
    unsigned char low = memory.read(pc + 1);

    ir = (high << 8) | low;
    pc += 2;

    Instruction* inst = Instruction::decode(ir);

    if (inst == nullptr)
    {
        cout << "Invalid instruction!" << endl;
        halted = true;
        return false;
    }

    bool result = inst->execute(*this, memory);

    delete inst;
    if (!result){
        halted = true;
    }

    return result;
}

void CPU::run(){
    while (step()){
    }
    displayScreen();
}

int CPU::getPC()
{
    return pc;
}

unsigned short CPU::getIR(){
    return ir;
}

void CPU::setReg(int i, unsigned char value){
    regs.write(i, value);
}

unsigned char CPU::getReg(int i){
    return regs.read(i);
}

ALU& CPU::getALU(){
    return alu;
}

void CPU::jump(int address){
    if (address >= 0 && address < 256 && address % 2 == 0)
        pc = address;
}

void CPU::reset()
{
    regs.clear();

    pc = 0;
    ir = 0;
    halted = false;

    screen.clear();
}

void CPU::writeScreen(unsigned char value){
    screen.write(value);
}

void CPU::displayScreen(){
    screen.display();
}

void CPU::clearScreen(){
    screen.clear();
}

void CPU::halt(){
    halted = true;
}