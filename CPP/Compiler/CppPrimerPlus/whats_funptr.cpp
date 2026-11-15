#include <iostream>
#include <functional>
using namespace std;

void whats_funptr();
void whats_funptr_array();
double add(double a, double b) { return a + b; }
double subtract(double a, double b) { return a - b; }
int add_int(int a, int b) { return a + b; }
int add_di(double a, int b) { return a + b; }

// for function pointer array
const double * func1(const double * arr, int n) { return arr; }
const double * func2(const double arr[], int n) { return arr + 2; }
const double * func3(const double [], int n) { return nullptr; }

// various notations, same signatures
const double * f1(const double ar[], int n);
const double * f2(const double [], int);
const double * f3(const double *, int);

// function pointer array
void arfupt();

int main()
{
    // C-style function pointer is a pointer to a function, which can be used to call the function
    // whats_funptr();
    // whats_funptr_array();
    arfupt();
    return 0;
}

// some rather dull functions
const double * f1(const double * ar, int n)
{
    return ar;
}
const double * f2(const double ar[], int n)
{
    return ar+1;
}
const double * f3(const double ar[], int n)
{
    return ar+2;
}


void arfupt()
{
    using namespace std;
    double av[3] = {1112.3, 1542.6, 2227.9};

    // pointer to a function
    const double *(*p1)(const double *, int) = f1;
    auto p2 = f2;  // C++11 automatic type deduction
    // pre-C++11 can use the following code instead
    // const double *(*p2)(const double *, int) = f2;
    cout << "Using pointers to functions:\n";
    cout << " Address  Value\n";
    cout <<  (*p1)(av,3) << ": " << *(*p1)(av,3) << endl;
    cout << p2(av,3) << ": " << *p2(av,3) << endl;

    // pa an array of pointers
    // auto doesn't work with list initialization
    const double *(*pa[3])(const double *, int) = {f1,f2,f3};
    // but it does work for initializing to a single value
    // pb a pointer to first element of pa
    auto pb = pa;
    // pre-C++11 can use the following code instead
    // const double *(**pb)(const double *, int) = pa;
    cout << "\nUsing an array of pointers to functions:\n";
    cout << " Address  Value\n";
    for (int i = 0; i < 3; i++)
        cout << pa[i](av,3) << ": " << *pa[i](av,3) << endl;
    cout << "\nUsing a pointer to a pointer to a function:\n";
    cout << " Address  Value\n";
    for (int i = 0; i < 3; i++)
        cout << pb[i](av,3) << ": " << *pb[i](av,3) << endl;

    // what about a pointer to an array of function pointers
    cout << "\nUsing pointers to an array of pointers:\n";
    cout << " Address  Value\n";
    // easy way to declare pc
    auto pc = &pa;
    // pre-C++11 can use the following code instead
    // const double *(*(*pc)[3])(const double *, int) = &pa;
    cout << (*pc)[0](av,3) << ": " << *(*pc)[0](av,3) << endl;
    // hard way to declare pd
    const double *(*(*pd)[3])(const double *, int) = &pa;
    // store return value in pdb
    const double * pdb = (*pd)[1](av,3);
    cout << pdb << ": " << *pdb << endl;
    // alternative notation
    cout << (*(*pd)[2])(av,3) << ": " << *(*(*pd)[2])(av,3) << endl;
    // cin.get();
}

void whats_funptr_array()
{
    using namespace std;
    /**
     * summary1: function pointer array is an array of function pointers, which can be used to call the functions
     */
    const double * (*pfArr[3])(const double *, int) = {func1, func2, func3}; // array of function pointers
    double arr[5] = {1.0, 2.0, 3.0, 4.0, 5.0};
    auto pf2 = pfArr;   // automatic type deduction, pf2 is a pointer to the first element of the array of function pointers
    
    cout << "pfArr[0](arr, 5) = " << pfArr[0](arr, 5) << endl;
    cout << "pf2[0](arr, 5) = " << pf2[1](arr, 5) << endl;
    cout << "(*pfArr[0])(arr, 5) = " << (*pfArr[0])(arr, 5) << endl;
}

void whats_funptr()
{
    using namespace std;
    /**
     * summary1:  you can use function pointer by pf(args) or (*pf)(args), both are equivalent
     */
    double (*pf)(double, double) = add; // function pointer to add
    cout << "add(3, 4) = " << pf(3, 4) << endl;
    pf = subtract; // function pointer to subtract
    cout << "subtract(3, 4) = " << (*pf)(3, 4) << endl;
    /**
     * summary2: C-style function pointer is not type-safe, you can assign a function pointer to a function with different signature,
     * but it will cause undefined behavior when calling the function
     */
    pf = (double (*)(double, double))add_int; // function pointer to add(int, int)
    cout << "add_int(3, 4) = " << pf(3.0, 4.0) << endl; // undefined behavior, but it will compile and run, but the result is not what we expect
    pf = (double (*)(double, double))add_di; // function pointer to add(double, int)
    cout << "add_di(double, int)(3.0, 4) = " << pf(3.0, 4) << endl; // undefined behavior, but it will compile and run, but the result is not what we expect
}