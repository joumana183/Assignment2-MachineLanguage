#include "Simulator.h"
#include <iostream>
#include <iomanip>
#include <string>
#include <limits>

using namespace std;

Simulator::Simulator() : cpu(memory){
}

void Simulator::loadFromFile(string path, int start)
{
    // Check starting address
    if (start < 0 || start >= 0xFF || start % 2 != 0){
        cout << "Invalid starting address!" << endl;
        cout << "Address must be even and less than FF." << endl;
        return;
    }

    Program p = Program::parseFile(path);

    if (p.getCode().empty()){
        cout << "Error: No instructions loaded!" << endl;
        return;
    }

    // Calculate program size (2 bytes per instruction)
    int programSize = static_cast<int>(p.getCode().size()) * 2;

    // Check memory boundaries
    if (start + programSize > 256)
    {
        cout << "Error: Program exceeds memory size!" << endl;
        return;
    }

    p.setEntry(start);
    reset();
    memory.clear();
    if (!cpu.load(p)){
        cout << "Error: Failed to load program!" << endl;
        return;
    }

    Current = p;

    cout << "\nProgram loaded successfully!" << endl;

    cout << "Starting address: "
         << hex << uppercase << start << dec << endl;

    cout << "Number of instructions: "
         << p.getCode().size() << endl;
}


// Execute one instruction
void Simulator::stepOnce(){
    if (Current.getCode().empty()){
        cout << "Please load a program first!" << endl;
        return;
    }
    bool result = cpu.step();

    if (!result){
        cout << "CPU stopped." << endl;
    }
    display();
}

void Simulator::display(){
    cout << "\n========== CPU STATUS ==========" << endl;

    cout << "PC: "
         << hex << uppercase
         << setw(2) << setfill('0')
         << cpu.getPC() << endl;

    cout << "IR: "
         << setw(4) << cpu.getIR() << endl;

    cout << "\n========== REGISTERS ==========" << endl;

    for (int i = 0; i < 16; i++){
        cout << "R" << hex << uppercase << i << ": "
             << setw(2)
             << static_cast<int>(cpu.getReg(i))
             << "    ";

        if (i % 4 == 3){
            cout << endl;
        }
    }

    cout << "\n========== MEMORY ==========" << endl;

    for (int i = 0; i < 256; i++){
        if (i % 16 == 0){
            cout << "\n"
                 << setw(2) << i << ": ";
        }

        cout << setw(2)
             << static_cast<int>(memory.read(i))
             << " ";
    }

    cout << dec << setfill(' ') << endl;
    cout << endl;
    cpu.displayScreen();
}
void Simulator::reset()
{
    cpu.reset();
    memory.clear();
    Current.clear();

    cout << "Simulator reset successfully!" << endl;
}


// Main menu
void Simulator::runMenu()
{
    int choice = 0;

    do
    {
       cout << "1. Load program from file" << endl;
    cout << "2. Execute in Step-by-Step Mode" << endl;
    cout << "3. Execute in Run-All Mode" << endl;
    cout << "4. Display CPU and Memory" << endl;
    cout << "5. Edit a Register" << endl;
    cout << "6. Edit a Memory Cell" << endl;
    cout << "7. Exit" << endl;
        cout << "\nEnter your choice: ";

        if (!(cin >> choice)){
            cout << "Invalid input!" << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice){
            case 1:
            {
                string path;
                string addressText;
                int start;

                cout << "Enter file path: ";
                cin >> path;

                cout << "Enter starting address in hexadecimal: ";
                cin >> addressText;

                try
                {
                    size_t pos;

                    unsigned long address =
                        stoul(addressText, &pos, 16);

                    if (pos != addressText.length() || address > 255){
                        cout << "Invalid address!" << endl;
                        break;
                    }

                    start = static_cast<int>(address);

                    loadFromFile(path, start);
                }
                catch (...)
                {
                    cout << "Invalid hexadecimal address!" << endl;
                }

                break;
            }

            case 2:
{
    if (Current.getCode().empty()) {
        cout << "Please load a program first!" << endl;
        break;
    }

    cout << "\nStarting Step-by-Step Mode..." << endl;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

while (true) {
    cout << "\nPress Enter to execute the next instruction...";
    cin.get();

    bool result = cpu.step();

    display();

    if (!result) {
        cout << "\nProgram execution finished!" << endl;
        break;
    }
}

    break;
}

            case 3:
            {
                if (Current.getCode().empty()){
                    cout << "Please load a program first!" << endl;
                }
                else{
                    cpu.run();

                    cout << "\nProgram execution finished." << endl;

                    display();
                }

                break;
            }

            case 4:
            {
                display();
                break;
            }

           case 5:
{
    int reg;
    string valueText;

    cout << "Enter register number (0-15): ";
    cin >> reg;

    if (reg < 0 || reg > 15) {
        cout << "Invalid register number!" << endl;
        break;
    }

    cout << "Enter new value in hexadecimal: ";
    cin >> valueText;

    try {
        size_t pos;
        unsigned long value = stoul(valueText, &pos, 16);

        if (pos != valueText.length() || value > 255) {
            cout << "Invalid value!" << endl;
            break;
        }

        cpu.setReg(reg, static_cast<unsigned char>(value));

        cout << "Register updated successfully!" << endl;
    }
    catch (...) {
        cout << "Invalid hexadecimal value!" << endl;
    }

    break;
}
             case 6:
{
    string addressText, valueText;

    cout << "Enter memory address in hexadecimal: ";
    cin >> addressText;

    cout << "Enter new value in hexadecimal: ";
    cin >> valueText;

    try {
        size_t pos1, pos2;

        unsigned long address = stoul(addressText, &pos1, 16);
        unsigned long value = stoul(valueText, &pos2, 16);

        if (pos1 != addressText.length() ||
            pos2 != valueText.length() ||
            address > 255 || value > 255) {

            cout << "Invalid address or value!" << endl;
            break;
        }

        memory.write(
            static_cast<int>(address),
            static_cast<unsigned char>(value)
        );

        cout << "Memory cell updated successfully!" << endl;
    }
    catch (...) {
        cout << "Invalid hexadecimal input!" << endl;
    }
    case 7:
            {
                cout << "Exiting simulator..." << endl;
                break;
            }

            default:
            {
                cout << "Invalid choice! Please try again." << endl;
            }
        }
           

    
    } while (choice != 7);
}
