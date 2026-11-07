#include "Screen.h"
#include <iostream>
#include <iomanip>
#include <cctype>

using namespace std;

void Screen::write(unsigned char value)
{
    output.push_back(value);
}

void Screen::display()
{
    cout << "\n========== SCREEN ==========\n";

    if (output.empty())
    {
        cout << "(Screen is empty)\n";
    }
    else
    {
        for (unsigned char value : output)
        {
            cout << hex << uppercase
                 << setw(2) << setfill('0')
                 << static_cast<int>(value) << " ";

            if (isprint(value))
                cout << "(" << static_cast<char>(value) << ") ";

            cout << endl;
        }
    }

    cout << dec << setfill(' ');
}

void Screen::clear()
{
    output.clear();
}