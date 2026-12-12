/**
 * @file whats_extern_support.cpp
 * @brief Demonstrates the use of extern in C++.
 * @note see whats_extern.cpp for the main function that uses this file.
 */

 #include <iostream>
 using namespace std;

 extern double warming; // use extern to declare a global variable defined in another file
 static int ex_param = 100; // static variable, only visible in this file

 // function prototype
void update(double dt);
void local();
void test();

void update(double dt)  // modifies global variable warming
{
    extern double warming; // optional redeclaration of warming
    warming += dt;  // use global variable warming
    cout << "Updating global warming to " << warming << " degrees." << endl;
}

void local()  // uses local variable warming
{
    double warming = 0.8; // local variable with the same name as global variable
    cout << "Local warming is " << warming << " degrees." << endl;
    // Access global variable with the scope resolution operator
    cout << "But global warming is " << ::warming << " degrees." << endl;
}

void test()
{
    // use local static variable
    cout << "ex_param = " << ex_param << endl;
    ex_param++;
    cout << "ex_param after increment = " << ex_param << endl;
    // use extern variable ex_param, which is defined in ohter file
    // // can not access extern variable ex_param, because it is currently hidden by the static variable ex_param in this file
    cout << "extern ex_param = " << ::ex_param << endl;
    cout << "!Can not access extern variable ex_param, because it is currently hidden by the static variable ex_param in this file!" << endl;
}