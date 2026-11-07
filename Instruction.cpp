#include "Instruction.h"
#include "AddInteger.h"
#include "AddFloat.h"
#include "LoadMemory.h"
#include "LoadValue.h"
#include "Store.h"
#include "Move.h"
#include "Or.h"
#include "And.h"
#include "Xor.h"
#include "Rotate.h"
#include "Jump.h"
#include "Output.h"
#include "Halt.h"

Instruction::Instruction(unsigned short word){
    raw=word;
    r= (word>>8) & 0xF;
    s= (word>>4) & 0xF;
    t= word & 0xF;
    xy = word & 0xFF;
}

unsigned short Instruction::getRaw(){
    return raw;
}

Instruction* Instruction::decode(unsigned short word){
    unsigned char opcode = (word >> 12) & 0xF;
    // decode() is static, so it cannot directly access protected members. Extract r,s here.
    unsigned char r = (word >> 8) & 0xF;
    unsigned char s = (word >> 4) & 0xF;
    unsigned char xy = word & 0xFF;
    switch (opcode) {
    case 0x1:
        return new LoadMemory(word);

    case 0x2:
        return new LoadValue(word);

    case 0x3:
        if (xy == 0xFF) {
            return new Output(word);
        }
        return new Store(word);

    case 0x4:
         if (r == 0) {
            return new Move(word);
        }
        return nullptr;

    case 0x5:
        return new AddInteger(word);

    case 0x6:
        return new AddFloat(word);

    case 0x7:
        return new Or(word);

    case 0x8:
        return new And(word);

    case 0x9:
        return new Xor(word);

    case 0xA:
        if (s == 0) {
            return new Rotate(word);
        }
        return nullptr;

    case 0xB:
        return new Jump(word);

    case 0xC:
        if (word == 0xC000) {
            return new Halt(word);
        }
        return nullptr;

    default:
        return nullptr;
}

}