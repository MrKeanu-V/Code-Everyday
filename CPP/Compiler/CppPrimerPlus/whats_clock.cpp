#include <iostream>
#include <ctime>

/**
 * C++ clock() function
 * The clock() function returns the number of clock ticks elapsed since the program was launched.
 * The number of clock ticks per second is given by the constant CLOCKS_PER_SEC.
 * To convert clock ticks to seconds, divide the number of clock ticks by CLOCKS_PER_SEC.
 */

void whats_clock()
{
    using namespace std;
    int sec = 0;
    cout << "Enter the number of seconds to wait: ";
    cin >> sec;
    clock_t delay = sec * CLOCKS_PER_SEC; // convert seconds to clock ticks
    clock_t start = clock();
    while (clock() < start + delay) ; // wait until the specified time has passed
    cout << "Waited for " << sec << " seconds." << endl;
}

int main()
{
    whats_clock();
    return 0;
}