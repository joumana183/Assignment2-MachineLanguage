#ifndef INSTRUCTION_TYPE_H
#define INSTRUCTION_TYPE_H

enum class InstructionType {
    LoadMemory,
    LoadImmediate,
    Store,
    Move,
    AddInteger,
    AddFloatingPoint,
    Or,
    And,
    Xor,
    Rotate,
    Jump,
    Halt,
    Invalid
};

#endif
