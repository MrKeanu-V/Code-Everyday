/**
 * @file whats_template_resolution.cpp
 * @brief Demonstrates template resolution in C++.
 */
#include <iostream>
#include <string>
using namespace std;

struct Job {
    char name[40];
    double salary;
    // operator overload for output
    friend ostream& operator<<(ostream& os, const Job& job) {
        os << "Job{name: " << job.name << ", salary: " << job.salary << "}";
        return os;
    }
};

// 1. 非模板函数
void show(Job j) {
    cout << "非模板: " << j.name << endl;
}

// 2. 通用模板
template <typename T>
void show(T t) {
    cout << "通用模板: "<< t << "; T = " << typeid(T).name() << endl;
}

// 3. 模板重载（指针版本）
template <typename T>
void show(T* t) {
    decltype(*t) value = *t; // dereference pointer to get the value
    cout << "指针模板: " << value << "; T = " << typeid(T).name() << endl;
}

// 4. 全特化
template <>
void show<Job>(Job j) {
    cout << "全特化: " << j.name << endl;
}

void what_template_resolution()
{
    Job j{"Alice", 5000};
    Job* pj = &j;
    int a = 42;
    int* pa = &a;

    show(j);     // → "非模板: Alice"
                 // 候选：非模板 show(Job)、模板实例化 show<Job>
                 // 两者都是精确匹配，非模板优先

    show(a);     // → "通用模板: 42"
                 // 候选：非模板 show(Job)（需要 Job←int 转换，不可行）
                 //       模板 show<int>（精确匹配）
                 //       模板 show<int*>（不可行）
                 // 选中 show<int>

    show(pa);    // → "指针模板: 42"
                 // 候选：模板 show<int*>（精确匹配）
                 //       模板 show<int**>（需要 int*→int** 转换，不可行）
                 // 选中 show<int*>，因为 T* 比 T 更特化

    show(pj);    // → "指针模板: ..."
                 // 候选：非模板 show(Job)（需要 Job*→Job 转换，不可行）
                 //       模板 show<Job*>（精确匹配）
                 // 选中 show<Job*>

    std::string str = "创建候选函数列表->创建可行函数列表->匹配最佳可行函数";
    cout << str << endl;
}

/**
 * choice of function overloads
 */
template<class T>
T lesser(T a, T b)  // #1
{
    cout << "template<class T> T lesser(T a, T b) called." << "type T = " << typeid(T).name() << endl;
    return (a < b) ? a : b;
}

int lesser(int a, int b)    // #2
{
    cout << "int lesser(int a, int b) called." << endl;
    return (a < b) ? a : b;
}

void choice_function_overloads()
{
    int x = 10, y = 20;
    double m = 3.14, n = 2.71;

    cout << "int x = " << x << ", y = " << y << endl;
    cout << "double m = " << m << ", n = " << n << endl;
    
    cout << "lesser(x, y): " << endl << lesser(x, y) << endl; // calls #2
    cout << "lesser(m, n): " << endl << lesser(m, n) << endl; // calls #1
    cout << "lesser<int>(x, y): " << endl << lesser<int>(x, y) << endl; // calls #1 explicitly
    cout << "lesser<>(m, n):  " << endl << lesser<>(m, n) << endl; // calls #1 explicitly
    cout << "lesser<int>(m, n): " << endl << lesser<int>(m, n) << endl; // calls #1 with T=int, implicit conversion from double to int
}

int main() {
    what_template_resolution();
    // choice_function_overloads();
    return 0;
}