#ifndef REGISTERFILE_H
#define REGISTERFILE_H

class RegisterFile{
    
    private:
     unsigned char registers[16];

    public:
     unsigned char read(int i);
     void write(int i , unsigned char value);
     void clear();
     void dump();

};

#endif