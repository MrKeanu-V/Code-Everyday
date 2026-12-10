#include <iostream>
using namespace std;

// prototype
void dribble(char * bits);  // overload
void dribble(const char * bits);    // overload
void dabble(char * bits);  //not overload
void drivel(const char * bits);    // not overload

/**
 * Stroustrup prefers to use const in the following ways:
 * 1. Use const for function parameters that are pointers or references to objects that should not be modified by the function. 
 *    This helps to prevent accidental modification of the object and makes the function's intent clearer.
 * 2. Use const for member functions that do not modify the state of the object. 
 *    This allows the function to be called on const instances of the class and helps to enforce const-correctness.
 * 3. Use const for variables that should not be modified after initialization.
 * 4. Use const for return types of functions that return pointers or references to objects that should not be modified by the caller.
 * 5. Use const for template parameters that should not be modified by the function or class template.
 * 6. Use const for iterators that should not modify the underlying container.
 * 7. Use const for function parameters that are passed by value, to indicate that the function does not modify the parameter.
 * 8. Use const for function parameters that are passed by reference, to indicate that the function does not modify the parameter.
 */
void const_combination()
{
    // use East const style for pointer and reference declarations
    char charr[] = "Sample string";
    const char * cstr = "Sample string";
    char const * const * pcstr = &cstr; // pointer to const pointer to const char
    char const * const concstr = "Const string"; // const pointer to const char

    cout << " const char * const * pcstr: " << pcstr << endl;
    cout << "const char * const concstr: " << concstr << endl;
    pcstr = &concstr; // valid, pcstr can point to another const pointer
    pcstr = &cstr; // valid, pcstr can point to another const pointer
    // *pcstr = "New string"; // invalid, cannot change the value of the const pointer pointed to by pcstr
    cout << "*pcstr = 'New string'; // invalid, cannot change the value of the const pointer pointed to by pcstr" << *pcstr << endl;
    // **pcstr = 'N'; // invalid, cannot change the value of the const char pointed to by the const pointer
    cout << "**pcstr = 'N'; // invalid, cannot change the value of the const char pointed to by the const pointer" << *pcstr << endl;
}

void const_cast_example()
{
    const char * cstr = "Sample string";
    char * modifiable_str = const_cast<char *>(cstr); // remove constness

    cout << "Original string: " << cstr << endl;
    cout << "Modifiable string: " << modifiable_str << endl;

    // Modifying the string (undefined behavior if the original string is a string literal)
    modifiable_str[0] = 's'; // This is undefined behavior if cstr points to a string literal
    cout << "Modified string: " << modifiable_str << endl;
}

void whats_const()
{
    char charr[] = "Sample string";
    const char * cstr = "Sample string";

    cout << "dribble(charr): ";
    dribble(charr);
    cout << endl;

    cout << "dribble(cstr): ";
    dribble(cstr);
    cout << endl;

    cout << "dabble(charr): ";
    dabble(charr);
    cout << endl;

    cout << "dabble(cstr): "; // error: invalid conversion from 'const char*' to 'char*'
    // dabble(cstr); // error: invalid conversion from 'const char*' to 'char*'

    cout << "drivel(cstr): ";
    drivel(cstr);
    cout << endl;

    cout << "drivel(charr): "; // there is no error, because charr is a char array, which can be converted to const char* implicitly
    drivel(charr);
}

int main()
{
    // whats_const();
    const_combination();
    return 0;
}

void dribble(char * bits)
{
    cout << "dribble(char * bits): ";
    while (*bits)
    {
        cout << *bits;
        bits++;
    }
}

void dribble(const char * bits)
{
    cout << "dribble(const char * bits): ";
    while (*bits)
    {
        cout << *bits;
        bits++;
    }
}

void dabble(char * bits)
{
    cout << "dabble(char * bits): ";
    while (*bits)
    {
        cout << *bits;
        bits++;
    }
}

void drivel(const char * bits)
{
    cout << "drivel(const char * bits): ";
    while (*bits)
    {
        cout << *bits;
        bits++;
    }
}