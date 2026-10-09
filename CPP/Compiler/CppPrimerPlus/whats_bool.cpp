#include <iostream>

void whats_bool()
{
    using namespace std;

    // cout.setf(ios_base::fixed, ios_base::floatfield)
    cout << "sizeof(bool) = " << sizeof(bool) << endl;
    cout << "true = " << true << ", false = " << false << endl;
    cout.setf(ios_base::boolalpha); // enable boolalpha to print bool as true/false
    cout << "boolalpha: " << true << " " << false << endl;
    cout << "100 < 50 ? :" << (100 < 50) << endl; // 100 < 50 ? : false
    int x = -1;
    cout << "x = " << x << ", x > 0 ? :" << (x > 0) << endl; // x > 0 ? : false
    cout << "x = 10 > 0 ? :" << (x = 10 > 0) << endl;   // x = 10 > 0 ? : 1
    cout << "x = (10 > 0) ? :" << (x = (10 > 0)) << endl; // x = (10 > 0) ? : 1, because 10 > 0 is true, which is 1, so x = 1
}

int main()
{
    whats_bool();
    return 0;
}