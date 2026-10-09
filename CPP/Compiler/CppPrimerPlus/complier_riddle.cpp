#include <iostream>
using namespace std;

void sizeof_riddle()
{
    cout << "sizeof return unsigned" << endl;
    cout << "sizeof(int) > -1 " << (sizeof(int) > -1 ? "true" : "false") << endl;
    // Output
    /*
     * sizeof(int) > -1 false
     * sizeof(int) return size_t, which is unsigned int
     * but -1 is signed, when -1 compare with unsigned int, -1 will convert to unsigned int, which is 4294967295, so sizeof(int) > -1 is false
     */
}

int main()
{
    sizeof_riddle();
    return 0;
}