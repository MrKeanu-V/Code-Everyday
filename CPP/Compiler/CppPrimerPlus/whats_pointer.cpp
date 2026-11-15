#include <iostream>

void hello_malloc()
{
    using namespace std;
    // C use malloc, free

    // C++ use new, delete
    int *ptr = new int;
    cout << "pointer value: " << ptr << endl;
    cout << "pointer dereference: " << *ptr << endl;    // 0
    delete ptr;
    ptr = nullptr;

    /* new array */
    int len = 0;
    cout << "Pls input length of arry: " << endl;
    cin >> len;
    int *pArr = new int [len];
    cout << "size of array pointer: " << sizeof(*pArr) << endl;  // 退化为指针后，无法再得到数组真实长度

    *pArr = {0};
    cout << "pArr[0]: " << pArr[0] << endl;
    pArr[0] = 1;
    pArr[2] = 3;
    pArr[1] = 2;
    pArr[10] = 10;  // over flow, but compiler will not check it, so be careful
    cout << "pArr[0]: " << pArr[0] << endl;
    cout << "pArr + 1: " << pArr + 1 << endl;
    pArr = pArr + 1; // pointer arithmetic, move to next element
    cout << "after 'pArr = pArr + 1' pArr[0]: " << pArr[0] << endl;

    // delete pArr;    // Undefined Behavior
    delete [] pArr; // must use delete []
    pArr = nullptr;
    delete ptr;    // delete nullptr is fine, won`t casue error
}

void pointer_dec()
{
    using namespace std;
    int *p1;    // C style
    int* p2;    // C++ style
    int*p3;     // nevermind space
    int *p4, p5;

    cout << "int* p4, p5;" << endl;
    cout << "sizeof p4: " << sizeof(p4) << "; sizeof p5: " << sizeof(p5) << endl;

    // Output
    /*
     * sizeof p4: 8; sizeof p5: 4
     */
    cout << "means p4 is a pointer, but p5 is a int" << endl;

    cout << "int*p3" << endl;
    cout << "pointer p3 value: " << p3 << endl;
    cout << "this means uninitialize pointer is random" << endl;
    *p3 = 1024;
    cout << "*p3 = 1024" << endl;
    cout << "*p3 = " << *p3 << endl;
    // Output
    /*
    * *p3 = 1024
    * *p3 = 1024
    */
    cout << "eventhough maybe *p3 will set successfully, but use uninitialize pointer will cause UB" << endl;
}

void pointer_math()
{
    using namespace std;

    cout << "pointer math" << endl;
    int arr[5] = {1, 2, 3, 4, 5};
    int *pArr = arr;
    cout << "arr: " << arr << endl;
    cout << "pArr: " << pArr << endl;
    cout << "pArr + 1: " << pArr + 1 << endl;
    cout << "arr + 1: " << arr + 1 << endl;
    cout << "&arr[1]: " << &arr[1] << endl;
    cout << "arr[1]: " << arr[1] << endl;
    cout << "*(pArr + 1): " << *(pArr + 1) << endl;

    cout << "arr[4] = " << arr[4] << endl;
    cout << "4[arr] = " << 4[arr] << endl;
    cout << "Note: E1[E2] is equivalent to *(E1 + E2), so 4[arr] is equivalent to *(4 + arr) which is arr[4]" << endl;

    cout << "But pointer not equal to array" << endl;
    cout << "sizeof arr: " << sizeof(arr) << endl;
    cout << "sizeof pArr: " << sizeof(pArr) << endl;
    
    cout << "&arr: " << &arr << endl;
    cout << "&arr[0]: " << &arr[0] << endl;

    void *pVoid = nullptr;
    // cout << "void *pointer + 1: " << pVoid + 1 << endl; // error: arithmetic on a pointer to void
    cout << "void *pointer + 1: " << "error: arithmetic on a pointer to void" << endl; // error: arithmetic on a pointer to void

    // cout << "sizeof void: " << sizeof(void) << endl; // error: invalid application of 'sizeof' to an incomplete type 'void'
    cout << "sizeof void: " << "error: invalid application of 'sizeof' to an incomplete type 'void'" << endl;
    cout << "sizeof void*: " << sizeof(void*) << endl;
}

void whats_pointer()
{
    using namespace std;
    double dbNum = 512.0;
    double *pDb = &dbNum; // C style pointer declare
    cout << "double size: " << sizeof(dbNum) << "Bytes" << endl;
    cout << "address size: " << sizeof(&dbNum) << "Bytes" << endl;
    cout << "pointer size: " << sizeof(pDb) << "Bytes" << endl;
    cout << "double value: " << dbNum << endl;
    cout << "address value: " << &dbNum << endl;
    cout << "pointer value: " << pDb << endl;
    cout << "pointer reference value: " << *pDb << endl;

    float flNum = 512.0;
    float* pFl = &flNum; // C++ style pointer declare
    float*ptr = &flNum; // compiler never mind space beside with pointer*
    cout << "float size: " << sizeof(flNum) << endl;
    cout << "address size: " << sizeof(&flNum) << endl;
    cout << "float value: " << flNum << endl;
    cout << "address value: " << &flNum << endl;
    cout << "pointer value: " << pFl << endl
         << "another pointer value: " << ptr << endl;
}

void pointer_array()
{
    using namespace std;
    double wages[3] = {10000.0, 20000.0, 30000.0};
    short stacks[3] = {3, 2, 1};

    // Here are two ways to get the address of an array
    double * pw = wages;     // name of an array = address
    short * ps = &stacks[0]; // or use address operator

    // with array element
    cout << "pw = " << pw << ", *pw = " << *pw << endl;
    pw = pw + 1;
    cout << "add 1 to the pw pointer:\n";
    cout << "pw = " << pw << ", *pw = " << *pw << "\n\n";
    cout << "ps = " << ps << ", *ps = " << *ps << endl;
    ps = ps + 1;
    cout << "add 1 to the ps pointer:\n";
    cout << "ps = " << ps << ", *ps = " << *ps << "\n\n";

    cout << "access two elements with array notation\n";
    cout << "stacks[0] = " << stacks[0]
         << ", stacks[1] = " << stacks[1] << endl;
    cout << "access two elements with pointer notation\n";
    cout << "*stacks = " << *stacks
         << ", *(stacks + 1) = " << *(stacks + 1) << endl;

    cout << sizeof(wages) << " = size of wages array\n";
    
    // 注意：pw 是指针，所以 sizeof(pw) 返回的是指针的大小
    // 在 32 位系统下通常是 4 字节，在 64 位系统下通常是 8 字节。
    cout << sizeof(pw) << " = size of pw pointer\n";
}

void pointer_difference_array()
{
    using namespace std;
    int arr[5] = {1, 2, 3, 4, 5};
    int *pArr = arr;
    cout << "arr: " << arr << endl;
    cout << "pArr: " << pArr << endl;
    cout << "*arr: " << *arr << endl;
    cout << "*pArr: " << *pArr << endl;
    cout << "&arr: " << &arr << endl;   // &arr is the address of the entire array, which is the same as arr, but its type is int (*)[5]
    cout << "&pArr: " << &pArr << endl;
    cout << "&arr is the address of the entire array, which is the same as arr, but its type is int (*)[5]" << endl;
    int (*pArr2)[5] = &arr + 1;
    cout << "&(arr + 1): " << pArr + 1 << endl; // 
    cout << "&(&arr + 1): " << pArr2 << endl; // pArr2 = &arr + 1, which is the address of the next array of 5 integers, means &arr plus 5 * sizeof(int)
    cout << "sizeof arr: " << sizeof(arr) << endl;
    cout << "sizeof pArr: " << sizeof(pArr) << endl;
}

void const_pointer_clarify()
{
    using namespace std;
    int num = 10;
    const int *p1 = &num; // pointer to const int, the value pointed by p1 cannot be changed through p1
    int *const p2 = &num; // const pointer to int, the pointer p2 cannot point to another address, but the value pointed by p2 can be changed
    const int *const p3 = &num; // const pointer to const int, the pointer p3 cannot point to another address, and the value pointed by p3 cannot be changed

    cout << "num: " << num << endl;
    cout << "*p1: " << *p1 << endl;
    cout << "*p2: " << *p2 << endl;
    cout << "*p3: " << *p3 << endl;

    // *p1 = 20; // error: assignment of read-only location '* p1'
    *p2 = 20; // ok
    // *p3 = 30; // error: assignment of read-only location '* p3'

    cout << "after changing values:" << endl;
    cout << "num: " << num << endl;
    cout << "*p1: " << *p1 << endl;
    cout << "*p2: " << *p2 << endl;
    cout << "*p3: " << *p3 << endl;
}

int main()
{
    // whats_pointer();
    // pointer_dec();
    // hello_malloc();
    // pointer_math();
    // pointer_array();
    // pointer_difference_array();
    const_pointer_clarify();
    return 0;
}