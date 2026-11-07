#ifndef ALU_H
#define ALU_H

#include <iostream>
#include <cmath>

using namespace std;

class ALU {
private:
    unsigned char lastResult;
    bool zeroFlag;
    bool carryFlag;

    void setFlags(unsigned int result);
    double decodeFloat(unsigned char b);
    unsigned char encodeFloat(double val);

    unsigned char sub(unsigned char a, unsigned char b);
    unsigned char andOp(unsigned char a, unsigned char b);
    unsigned char orOp(unsigned char a, unsigned char b);
    unsigned char xorOp(unsigned char a, unsigned char b);
    unsigned char notOp(unsigned char a);

public:
    ALU();
    unsigned char add(unsigned char a, unsigned char b);
    unsigned char addFloatPoint(unsigned char a, unsigned char b);
    bool getZeroFlag();
    bool getCarryFlag();
    unsigned char getLastResult();
};

#endif