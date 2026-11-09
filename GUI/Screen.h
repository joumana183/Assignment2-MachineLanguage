#ifndef SCREEN_H
#define SCREEN_H

#include <vector>

class Screen{
private:
    std::vector<unsigned char> output;

public:
    void write(unsigned char value);
    void display();
    void clear();
    const std::vector<unsigned char>& getOutput() const { return output; }
};

#endif