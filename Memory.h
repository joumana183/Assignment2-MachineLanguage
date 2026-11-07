#ifndef MEMORY_H
#define MEMORY_H

#include <vector>

class Memory {
private:
    unsigned char cells[256];

public:
    Memory();

    unsigned char read(int address);

    void write(int address, unsigned char value);

    bool loadBlock(int start, const std::vector<unsigned char>& bytes);

    std::vector<unsigned char> dump(int start, int count);

    void clear();
};

#endif