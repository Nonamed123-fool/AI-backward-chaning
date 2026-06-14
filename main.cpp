//
//  main.cpp
//  AI assignment2
//
//  Created by David Sovann on 17/10/2025.
//
//compile: g++ -std=c++11 -Wall -Wextra -O2 -o backward_chaining main.cpp backward_chaining.cpp
//run: ./backward_chaining
#include <iostream>
#include "backward_chaining.h"

int main()
{
    // Run interactive mode
    cout << "\nStarting interactive mode..." << endl;
    BackwardChainingSystem system;
    system.interactiveMode();
    
    return 0;
}
