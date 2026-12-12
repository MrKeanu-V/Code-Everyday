/**
 * @file whats_newplace.cpp
 * @brief Demonstrates the use of new and placement new in C++.
 * @build g++ -std=c++20 whats_newplace.cpp -o whats_newplace
 */
#include <cstddef> // std::byte
#include <new>
#include <iostream>
using namespace std;

struct chaff
{
    char dross[20];
    int slag;
    chaff(int s = 0) : slag(s) { cout << "chaff constructed with slag = " << slag << endl; }
};
char buffer1[64];    // chunk of memory large enough to hold a chaff object
char buffer2[512];  // chunk of memory large enough to hold multiple chaff objects
alignas(chaff) std::byte buffer3[sizeof(chaff) * 3];    // chunk of raw memory(std::byte used to represent raw memory) large enough to hold 3 chaff objects, aligned to chaff's alignment


void whats_newplace()
{
    chaff * p1 = new (buffer1) chaff; // placement new: construct a chaff object in buffer1
    chaff * p2 = new (buffer2) chaff[3]; // placement new: construct an array of 3 chaff objects in buffer2
    /**
     * Note:
     * new (buffer) type(args) will call new(sizeof(type), buffer, args) which will construct an object of type `type` in the memory pointed to by `buffer`.
     */

    cout << "Address of buffer1: " << static_cast<void*>(buffer1) << endl;
    cout << "Address of p1: " << static_cast<void*>(p1) << endl;

    cout << "Address of buffer2: " << static_cast<void*>(buffer2) << endl;
    cout << "Address of p2: " << static_cast<void*>(p2) << endl;

    // Clean up: call destructors explicitly since we used placement new
    p1->~chaff();
    for (int i = 0; i < 3; ++i)
    {
        p2[i].~chaff();
    }
}

void best_practice_newplace()
{
    // Best practice: use std::aligned_storage to ensure proper alignment
    using ChaffStorage = std::aligned_storage<sizeof(chaff), alignof(chaff)>::type; // C++23 already has std::aligned_storage deprecated, use std::aligned_alloc instead
    ChaffStorage buffer3[3]; // chunk of memory large enough to hold 3 chaff objects

    chaff * p3 = new (buffer3) chaff[3]; // placement new: construct an array of 3 chaff objects in buffer3

    cout << "Address of buffer3: " << static_cast<void*>(buffer3) << endl;
    cout << "Address of p3: " << static_cast<void*>(p3) << endl;

    // Clean up: call destructors explicitly since we used placement new
    for (int i = 0; i < 3; ++i)
    {
        p3[i].~chaff();
    }

    // Best practice2: use std::unique_ptr with a custom deleter to manage the lifetime of objects created with placement new
    auto deleter = [](chaff* p) {
        for (int i = 0; i < 3; ++i)
        {
            p[i].~chaff();
        }
    };
    std::unique_ptr<chaff[], decltype(deleter)> ptr3(p3, deleter);

    // Best practice3: use std::vector with a custom allocator to manage the lifetime of objects created with placement new
    // This is more complex and requires implementing a custom allocator, which is beyond the scope of this example.
    // For most cases, u can use placement new to place objects in a pre-allocated buffer created by std::vector or std::array, and manage their lifetime manually.
    std::vector<chaff> vec;
    vec.reserve(3); // reserve space for 3 chaff objects
    for (int i = 0; i < 3; ++i)
    {
        new (&vec[i]) chaff(i); // placement new: construct a chaff object in the reserved space
    }
    // show the addresses of the objects in the vector
    for (int i = 0; i < 3; ++i)
    {
        cout << "Address of vec[" << i << "]: " << static_cast<void*>(&vec[i]) << endl;
        cout << "vec[" << i << "].slag = " << vec[i].slag << endl;
    }
}

int main()
{
    whats_newplace();
    best_practice_newplace();

    return 0;
}
