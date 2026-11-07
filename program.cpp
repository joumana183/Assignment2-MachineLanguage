#include "Program.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <cctype>

using namespace std;

void Program::addInstruction(Instruction* inst){
    if (inst != nullptr){
        code.push_back(inst);
    }
}
void Program::clear()
{
    for (Instruction* inst : code)
    {
        delete inst;
    }

    code.clear();
    entry = 0;
}

vector<Instruction*> Program::getCode(){
    return code;
}

int Program::getEntry(){
    return entry;
}

void Program::setEntry(int address){
    entry = address;
}

Program Program::parseFile(string path){
    Program p;
    p.entry = 0;

    ifstream file(path);

    if (!file.is_open()){
        cerr << "Error: Cannot open file!" << endl;
        return p;
    }

    string line;

    while (getline(file, line)){
        stringstream ss(line);
        string instruction;

        ss >> instruction;

        if (instruction.empty())
            continue;

        if (instruction[0] == ';')
            continue;

        if (instruction.length() < 4)
        {
            cerr << "Error: Invalid instruction format!" << endl;
            continue;
        }

        instruction = instruction.substr(0, 4);

        bool valid = true;

        for (char c : instruction){
            if (!isxdigit(static_cast<unsigned char>(c))){
                valid = false;
                break;
            }
        }

        if (!valid){
            cerr << "Error: Invalid hexadecimal instruction!" << endl;
            continue;
        }

        unsigned short word =
            static_cast<unsigned short>(stoul(instruction, nullptr, 16));

        Instruction* inst = Instruction::decode(word);

        if (inst == nullptr)
        {
            cerr << "Error: Unknown instruction!" << endl;
            continue;
        }

        p.addInstruction(inst);
    }

    file.close();

    return p;
}