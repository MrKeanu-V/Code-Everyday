/**
 * @file whats_extern.cpp
 * @brief Demonstrates the use of extern in C++.
 * @note must compile with whats_extern_support.cpp to link the global variable `warming`.
 * 
 * @build g++ -std=c++20 whats_extern.cpp whats_extern_support.cpp -o whats_extern
 * @run ./whats_extern
 */
#include <iostream>
using namespace std;

// external variable
double warming = 0.3; // global variable defined in this file
int ex_param = 42; // global variable defined in this file

// function prototype
void update(double dt);
void local();
void test();

int main()  // use global and local variables
{
    cout << "Global warming is " << warming << " degrees." << endl;
    update(0.1); // call function to change global variable
    cout << "Global warming is " << warming << " degrees." << endl;
    local(); // call function that has a local variable with the same name
    cout << "Global warming is " << warming << " degrees." << endl;

    cout << "Global ex_param is " << ex_param << endl;
    test(); // call function that uses local static variable and extern variable
    return 0;
}