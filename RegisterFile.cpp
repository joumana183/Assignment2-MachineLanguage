#include "RegisterFile.h"
#include <iostream>

using namespace std;

void RegisterFile::clear(){
    for(int i = 0; i < 16; i++){
        registers[i] = 0;
    }
}

unsigned char RegisterFile::read(int i){
    if(i < 0 || i >= 16){
        cout << "Invalid Register index" << endl;
        return 0;
    }
    return registers[i];
}

void RegisterFile::write(int i , unsigned char value){
    if(i < 0 || i >= 16){
        cout << "Invalid Register index" << endl;
        return;
    }
    registers[i] = value;
}


void RegisterFile::dump(){
    for(int i = 0; i < 16; i++){
        cout << "R[" << i << "] = " << (int)registers[i] << endl; 
    }
}