/**
 * @file whats_template.cpp
 * @brief Demonstrates the use of templates in C++.
 * @build g++ -std=c++17 whats_template.cpp -o whats_template
 * @note becuse of Apple clang++ compiler default use C++14, so we need to specify -std=c++17 to use C++17 features.
 */
// whats_template.cpp -- using templates
#include <iostream>
#include <type_traits>
using namespace std;

// function template prototype
template <typename T>
void Swap(T &a, T &b);

template <class T>
T Minus(T a, T b);

// function template overloads
template <typename T>
T Minus(T a, T b, int bias);

// specialization of function template
template <>
double Minus<double>(double a, double b) { cout << "Specialized version for double called." << endl; return a - b + 0.5; } // special case for double

// simplier version of specialization for int type
template <>
int Minus(int a, int b, int bias) { cout << "Specialized version for int called." << endl; return a - b + bias + 1; } // special case for int

void whats_template()
{
    int i = 10, j = 20;
    cout << "i, j = " << i << ", " << j << ".\nUsing compiler-generated int swapper:\n";
    Swap(i, j); // matches template
    cout << "Now i, j = " << i << ", " << j << ".\n";
    cout << "Minus(i, j) = " << Minus(i, j) << endl;
    cout << "Minus(i, j, 5) = " << Minus(i, j, 5) << endl;

    double x = 24.5, y = 81.7;
    cout << "x, y = " << x << ", " << y << ".\nUsing compiler-generated double swapper:\n";
    Swap(x, y); // matches template
    cout << "Now x, y = " << x << ", " << y << ".\n";
    cout << "Minus(x, y) = " << Minus(x, y) << endl;

    cout << "call overloaded Minus() with bias:\n";
    cout << "Minus(x, y, 10) = " << Minus(x, y, 10) << endl;
}

// full and partial specializations
// general template: handles all types not handled by specializations
template <typename T>
struct TypeName {
    static const char* get()
    {
        if constexpr (std::is_same_v<T, int>) {
            return "int";
        } else if constexpr (std::is_same_v<T, double>) {
            return "double";
        } else if constexpr (std::is_same_v<T, const char*>) {
            return "const char*";
        } else {
            return "未知类型";
        }
    }
};

// 偏特化 1：所有指针类型（T* 这一"类"）
template <typename T>
struct TypeName<T*> {
    static const char* get() { return "指针类型"; }
};

// 偏特化 2：所有数组类型（T[N] 这一"类"）
template <typename T, int N>
struct TypeName<T[N]> {
    static const char* get() { return "数组类型"; }
};

// 偏特化 3：所有双参数模板的特例（如 pair）
template <typename A, typename B>
struct TypeName<std::pair<A, B>> {
    static const char* get() { return "pair 类型"; }
};

// 全特化：int 这一个具体类型
template <>
struct TypeName<int> {
    static const char* get() { return "int"; }
};

/**
 * class template partial specialization example
 * 1. Primary template
 * 2. Partial specialization for pointer types
 * 3. Partial specialization for array types
 * 4. Partial specialization for const types
 */
// 类型萃取（type traits）完全依赖偏特化
// template <typename T>
// struct is_pointer {
//     static constexpr bool value = false;
// };

// template <typename T>
// struct is_pointer<T*> {          // ← 偏特化：所有指针类型
//     static constexpr bool value = true;
// };

// template <typename T>
// struct remove_const {
//     using type = T;
// };

// template <typename T>
// struct remove_const<const T> {   // ← 偏特化：去掉 const
//     using type = T;
// };

// template for returning the type of an expression
template <typename T1, typename T2>
auto add(T1 a, T2 b) -> decltype(a + b) 
{
    return a + b;
}

void whats_decltype()
{
    int a = 10;
    double b = 3.14;
    const char* c = "Hello";

    decltype(add(a, b)) result = add(a, b);
    cout << "Result of add(a, b): " << result << endl;
    cout << "Type of result: " << TypeName<decltype(result)>::get() << endl;

    decltype(a) x; // x is of type int
    decltype(b) y; // y is of type double
    decltype(c) z; // z is of type const char*

    cout << "Type of x: " << TypeName<decltype(x)>::get() << endl;
    cout << "Type of y: " << TypeName<decltype(y)>::get() << endl;
    cout << "Type of z: " << TypeName<decltype(z)>::get() << endl;

    cout << "Is x a pointer? " << (is_pointer<decltype(x)>::value ? "Yes" : "No") << endl;
    cout << "Is z a pointer? " << (is_pointer<decltype(z)>::value ? "Yes" : "No") << endl;

    using NonConstCharPtr = remove_const<const char*>::type;
    cout << "Type after removing const from const char*: " << TypeName<NonConstCharPtr>::get() << endl;
}

int main()
{
    // whats_template();
    whats_decltype();
    return 0;
}

// function template definition
template <typename T>
void Swap(T &a, T &b)
{
    T temp;
    temp = a;
    a = b;
    b = temp;
}

template <class T>
T Minus(T a, T b)
{
    return a - b;
}

template <typename T>
T Minus(T a, T b, int bias)
{
    return a - b + bias;
}