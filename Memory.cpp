#include "Memory.h"
#include <iostream>

using namespace std;

Memory::Memory() {
    clear();
}

unsigned char Memory::read(int address) {
    if (address < 0 || address >= 256) {
        cerr << "Error: Memory address out of bounds (read): " << address << endl;
        return 0;
    }
    return cells[address];
}

void Memory::write(int address, unsigned char value) {
    if (address < 0 || address >= 256) {
        cerr << "Error: Memory address out of bounds (write): " << address << endl;
        return;
    }
    cells[address] = value;
}

bool Memory::loadBlock(int start, const vector<unsigned char>& bytes) {
    if (start < 0 || start + bytes.size() > 256) {
        cerr << "Error: Load block exceeds memory bounds!" << endl;
        return false;
    }
    for (size_t i = 0; i < bytes.size(); ++i) {
        cells[start + i] = bytes[i];
    }
    return true;
}

vector<unsigned char> Memory::dump(int start, int count) {
    vector<unsigned char> result;
    if (start < 0 || start >= 256 || count <= 0) {
        cerr << "Error: Invalid dump parameters!" << endl;
        return result;
    }
    
    int end = start + count;
    if (end > 256) {
        end = 256;
    }

    for (int i = start; i < end; ++i) {
        result.push_back(cells[i]);
    }
    return result;
}

void Memory::clear() {
    for (int i = 0; i < 256; ++i) {
        cells[i] = 0;
    }
}