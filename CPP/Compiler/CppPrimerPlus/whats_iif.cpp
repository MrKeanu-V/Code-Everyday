// iif = inline if, which means conditional operator
#include <iostream>
#include <vector>
using namespace std;

void whats_iif()
{
    const char x[2][20] = {"Jason", "at your service\n"};
    const char * y = "Quillstone";

    for (int i = 0; i < 3; ++i)
    {
        cout << (i < 2 ? x[i] : y) << endl;
    }
}

int main()
{
    whats_iif();
    return 0;
}