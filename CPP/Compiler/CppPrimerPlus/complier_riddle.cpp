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

void sequence_point_riddle()
{
    cout << "sequence point" << endl;
    int i = 0;
    i = i++ + ++i; // will cause warning: multiple unsequenced modifications to 'i' [-Wunsequenced]
    cout << "i = " << i << endl;
    // Output
    /**
     * sequence point
     * i = 2
     */

    cout << "i = i++ + ++i; is undefined behavior, because i is modified twice without a sequence point" << endl;

    int x = 0;
    int y = (4 + ++x) + (6 + x++);
    cout << "x = 0, y = (4 + ++x) + (6 + x++)" << endl;
    cout << "y = " << y << endl;
    // Output
    /**
     * x = 0, y = (4 + ++x) + (6 + x++)
     * y = 12
     */
    cout << "because x is modified twice without a sequence point, so the result of x is undefined" << endl;
    cout << "but, most C++ compilers will evaluate the expression from left to right, so x will plus 1 after ++x at once, so y = (4 + 1) + (6 + 1) = 12" << endl;
    cout << "but, this is undefined behavior, so different compilers may give different results" << endl;
    cout << "moreover, if y = (4 + x++) + (6 + ++x) or y = (4 + ++x) + (6 + ++x), the result will be different" << endl;
    cout << "   y = (4 + x++) + (6 + ++x) the anwser is 12" << endl;
    cout << "   y = (4 + x++) + (6 + x++) the anwser is 11" << endl;
    cout << "so, the lesson is: don't modify a variable more than once between sequence points!" << endl;
}

void comma_block_riddle()
{
    cout << "comma operator" << endl;
    int a = 1, b = 2;
    cout << "a = 1, b = 2" << endl;
    int c = (a = 3, b = 4, a + b); // comma operator, a will be 3, b will be 4, c will be a + b = 3 + 4 = 7
    cout << "c = (a = 3, b = 4, a + b) = " << c << endl;
    cout << "a = " << a << ", b = " << b << endl;
    // Output
    /**
     * comma operator and block
     * c = (a = 3, b = 4, a + b) = 7
     * a = 3, b = 4
     */

    int x = 0;
    // x = 17, 20; // will cause error: unqualified-id, and error: expected ';' end of declaration
    // cout << "x = 17, 20" << endl;
    // cout << "x = " << x << endl;
    cout << "x = 17, 20 is invalide, because comma operator only works with expressions, so this is invalid declaration" << endl;
    x = (17, 20); // comma operator, x will be 20
    cout << "x = (17, 20)" << endl;
    cout << "x = " << x << endl;

    {
        cout << "block" << endl;
        int a = 5, b = 6;
        cout << "int a = 5, b = 6" << endl;
        cout << "a = " << a << ", b = " << b << endl;
        // Output
        /**
         * block
         * int a = 5, b = 6
         * a = 5, b = 6
         */
    }
}

int main()
{
    // sizeof_riddle();
    // sequence_point_riddle();
    comma_block_riddle();
    return 0;
}