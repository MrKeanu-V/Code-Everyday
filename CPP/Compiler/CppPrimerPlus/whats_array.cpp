#include <iostream>
#include <vector>   // STL C++98
#include <array>    // C++11

void std_array()
{
    using namespace std;
    cout << "please input lenght of array" << endl;
    int len = 0;
    cin >> len;
    // array<int, len> ar {0};
    // std::array can only initialize the length by const value
    cout << "std::array can only initialize the length by const value" << endl;
    vector<int> vec(len);
    cout << "std::vector can initialize the length by const value and dynamic value" << endl;
}

void whats_array()
{
    using namespace std;

    // C, original C++
    double a1[4] = {1.2, 2.4, 3.6, 4.8};

    // C++98 STL
    vector<double> a2(4);    // create vector with 4 elements
    // no simple way to initialize in C98
    a2[0] = 1.0 / 3.0;
    a2[1] = 1.0 / 5.0;
    a2[2] = 1.0 / 7.0;
    a2[3] = 1.0 / 9.0;

    // C++11 -- create and initialize array object
    array<double, 4> a3 = {3.14, 2.72, 1.62, 1.41};
    array<double, 4> a4;
    a4 = a3;    // valid for array objects of same size

    // use array notation
    cout << "a1[2]: " << a1[2] << " at " << &a1[2] << endl;
    cout << "a2[2]: " << a2[2] << " at " << &a2[2] << endl;
    cout << "a3[2]: " << a3[2] << " at " << &a3[2] << endl;
    cout << "a4[2]: " << a4[2] << " at " << &a4[2] << endl;

    // misdeed (越界/危险访问)
    // a1[-2] = 20.2;
    // cout << "a1[-2]: " << a1[-2] << " at " << &a1[-2] << endl;
    // a2[-2] = 20.2;
    // cout << "a2[-2]: " << a2[-2] << " at " << &a2[-2] << endl;
    // a3[-2] = 20.2;    // std::array does not prevent out-of-bounds access, but it is safer than raw arrays because it is an object and its address calculations are controlled
    // cout << "a3[-2]: " << a3[-2] << " at " << &a3[-2] << endl;
    // a4[-2] = 20.2;    // std::array does not prevent out-of-bounds access, but it is safer than raw arrays because it is an object and its address calculations are controlled
    // cout << "a4[-2]: " << a4[-2] << " at " << &a4[-2] << endl;
    
    // 验证 std::array 的安全性：它不会阻止越界，但作为对象，地址计算是受控的
    cout << "a3[2]: " << a3[2] << " at " << &a3[2] << endl;
    cout << "a4[2]: " << a4[2] << " at " << &a4[2] << endl;
}

int main()
{
    whats_array();
    return 0;
}