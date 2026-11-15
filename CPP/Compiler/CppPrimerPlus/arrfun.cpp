/**
 * functions with array arguments
 */
#include <iostream>
using namespace std;

const int ArSize = 8;
int sum_arr(int arr[], int n);  // prototype, arr[] is equivalent to *arr
int sum_ptr(int *arr, int n);    // prototype, *arr is equivalent to arr[]
int sum_range(int *begin, int *end); // prototype, begin and end are pointers to the first and one-past-the-last elements of the array

int main()
{
    int cookies[ArSize] = {1, 2, 4, 8, 16, 32, 64, 128};

    cout << "cookies address = " << cookies << endl;
    cout << "cookies array = ";
    for (int i = 0; i < ArSize; ++i)
    {
        cout << cookies[i] << " ";
    }
    cout << endl;

    int sum1 = sum_arr(cookies, ArSize);
    cout << "sum_arr(cookies, ArSize) = " << sum1 << endl;

    int sum2 = sum_ptr(cookies, ArSize);
    cout << "sum_ptr(cookies, ArSize) = " << sum2 << endl;

    int sum3 = sum_range(cookies, cookies + ArSize);
    cout << "sum_range(cookies, cookies + ArSize) = " << sum3 << endl;

    // sum the overflow part of the array, which is not correct, but it will still compile and run, but the result is not what we expect
    int sum4 = sum_arr(cookies + 4, ArSize);
    cout << "sum_arr(cookies + 4, ArSize) = " << sum4 << endl;

    return 0;
}

/**
 * summary: use int arr[] or int *arr in function parameters, both are equivalent, 
 * but they are not really an array type, they are just pointers to the first element of the array
 * 
 * so, int arr[] represents the first element of the ARRAY, but use poiner to access it
 * and int *arr represents a pointer to the first element of the ARRAY
 */

int sum_arr(int arr[], int n)
{
    // arr is a pointer, so sizeof(arr) returns the size of the pointer, not the size of the array
    // this means that "type array[]" is equivalent to "type *array" in function parameters, not really an array type
    cout << "sum_arr: sizeof(arr) = " << sizeof(arr) << endl;
    int total = 0;
    for (int i = 0; i < n; ++i)
    {
        total += arr[i];
    }
    return total;
}

int sum_ptr(int *arr, int n)
{
    cout << "sum_ptr: sizeof(arr) = " << sizeof(arr) << endl;
    int total = 0;
    for (int i = 0; i < n; ++i)
    {
        total += arr[i];
    }
    return total;
}

int sum_range(int *begin, int *end)
{
    int total = 0;
    for (int *ptr = begin; ptr != end; ++ptr)
    {
        total += *ptr;
    }
    return total;
}