#include "ALU.h"

void ALU::setFlags(unsigned int result) {
    lastResult = static_cast<unsigned char>(result & 0xFF);
    zeroFlag = (lastResult == 0);
    carryFlag = (result > 0xFF);
}

double ALU::decodeFloat(unsigned char b) {
    int sign = (b & 0x80) ? -1 : 1;
    int exponent = (b >> 4) & 0x07;
    int mantissa = b & 0x0F;
    return sign * (static_cast<double>(mantissa) / 16.0) * pow(2, exponent - 4);
}

unsigned char ALU::encodeFloat(double val) {
    if (val == 0.0) return 0;
    int sign = 0;
    if (val < 0) {
        sign = 1;
        val = -val;
    }
    int exp = 0;
    while (val >= 1.0 && exp < 7) {
        val /= 2.0;
        exp++;
    }
    while (val < 0.5 && exp > -4) {
        val *= 2.0;
        exp--;
    }
    int biasedExp = exp + 4;
    if (biasedExp < 0) biasedExp = 0;
    if (biasedExp > 7) biasedExp = 7;
    
    int mantissa = static_cast<int>(val * 16.0 + 0.5);
    if (mantissa > 15) mantissa = 15;

    return static_cast<unsigned char>((sign << 7) | (biasedExp << 4) | mantissa);
}

unsigned char ALU::sub(unsigned char a, unsigned char b) {
    int res = a - b;
    setFlags(res);
    return lastResult;
}

unsigned char ALU::andOp(unsigned char a, unsigned char b) {
    int res = a & b;
    setFlags(res);
    return lastResult;
}

unsigned char ALU::orOp(unsigned char a, unsigned char b) {
    int res = a | b;
    setFlags(res);
    return lastResult;
}

unsigned char ALU::xorOp(unsigned char a, unsigned char b) {
    int res = a ^ b;
    setFlags(res);
    return lastResult;
}

unsigned char ALU::notOp(unsigned char a) {
    int res = ~a;
    setFlags(res);
    return lastResult;
}

ALU::ALU() {
    lastResult = 0;
    zeroFlag = false;
    carryFlag = false;
}

unsigned char ALU::add(unsigned char a, unsigned char b) {
    unsigned int sum = static_cast<unsigned int>(a) + static_cast<unsigned int>(b);
    setFlags(sum);
    return lastResult;
}

unsigned char ALU::addFloatPoint(unsigned char a, unsigned char b) {
    double valA = decodeFloat(a);
    double valB = decodeFloat(b);
    double sum = valA + valB;
    return encodeFloat(sum);
}

bool ALU::getZeroFlag() {
    return zeroFlag;
}

bool ALU::getCarryFlag() {
    return carryFlag;
}

unsigned char ALU::getLastResult() {
    return lastResult;
}