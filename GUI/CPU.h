#ifndef CPU_H
#define CPU_H
#include "RegisterFile.h"
#include "Memory.h"
#include "ALU.h"
#include "Program.h"
#include "Screen.h"

class CPU{
private:
    RegisterFile regs;
    int pc;
    unsigned short ir;
    bool halted;
    Memory& memory;
    ALU alu;
    Screen screen;

public:
    CPU(Memory& mem);
    bool load(Program& p);
    bool step();
    int getPC();
    void run();
    unsigned short getIR();
    void setReg(int i, unsigned char value);
    unsigned char getReg(int i);
    ALU& getALU();
    void jump(int address);
    void reset();
    void writeScreen(unsigned char value);
    void displayScreen();
    void clearScreen();
    void halt();
    // --- read-only accessors used by the GUI ---
    bool isHalted() const { return halted; }
    const std::vector<unsigned char>& getOutput() const { return screen.getOutput(); }
};
#endif