// C++11 shared_ptr 循环引用 vs weak_ptr 打破循环
#include <iostream>
#include <memory>
#include <string>
#include <utility>

// shared_ptr
/* int used_count = 1*/

// ---------------------------------------------------------------
// 1. 两个对象互相持有 shared_ptr：典型的循环引用
// ---------------------------------------------------------------
struct Person {
    std::string name;
    std::shared_ptr<Person> friend_;   // friend 是关键字，这里加下划线

    explicit Person(std::string n) : name(std::move(n)) {
        std::cout << "  + Person(" << name << ")\n";
    }
    ~Person() {
        std::cout << "  - ~Person(" << name << ")\n";
    }
};

static void demo_shared_ptr_cycle() {
    std::cout << "[1] 两个 shared_ptr 互相引用（循环）\n";
    {
        auto alice = std::make_shared<Person>("Alice");
        auto bob   = std::make_shared<Person>("Bob");

        alice->friend_ = bob;    // Bob 的强引用计数 +1
        bob->friend_   = alice;  // Alice 的强引用计数 +1，形成环

        std::cout << "  Alice.use_count() = " << alice.use_count()
                  << ", Bob.use_count() = " << bob.use_count() << "\n";
    } // 栈上的 alice、bob 销毁，但环上仍各有一个强引用
    std::cout << "  离开作用域：没有析构输出 => 两个 Person 都没被释放（内存泄漏）\n\n";
}

// ---------------------------------------------------------------
// 2. 把其中一条边改成 weak_ptr：不增加强引用计数，环被打断
// ---------------------------------------------------------------
struct Node {
    std::string name;
    std::shared_ptr<Node> next;   // 强引用：拥有后继
    std::weak_ptr<Node>   prev;   // 弱引用：不拥有前驱，只观察

    explicit Node(std::string n) : name(std::move(n)) {
        std::cout << "  + Node(" << name << ")\n";
    }
    ~Node() {
        std::cout << "  - ~Node(" << name << ")\n";
    }
};

static void demo_weak_ptr_breaks_cycle() {
    std::cout << "[2] 用 weak_ptr 打破环\n";
    {
        auto a = std::make_shared<Node>("A");
        auto b = std::make_shared<Node>("B");

        a->next = b;   // A 强引用 B：B 计数 = 2
        b->prev = a;   // B 弱引用 A：A 计数仍然 = 1

        std::cout << "  a.use_count() = " << a.use_count()
                  << "（b->prev 是 weak_ptr，不增加计数）\n";

        // 使用 weak_ptr 前必须 lock() 提升为 shared_ptr：
        // 提升成功说明对象还活着，且在其生命周期内不会被释放。
        if (auto locked = b->prev.lock()) {
            std::cout << "  b->prev.lock() -> " << locked->name
                      << "，此时 A.use_count() = " << locked.use_count() << "\n";
        }

        a.reset();     // 释放最后一个指向 A 的强引用：A 立即析构
        std::cout << "  调用 a.reset() 后，A 已析构；B 仍由局部变量 b 持有\n";

        if (b->prev.expired()) {
            std::cout << "  b->prev.expired() == true，lock() 返回空指针，安全地知道 A 已不在\n";
        }
    }
    std::cout << "  离开作用域：B 正常析构，没有泄漏\n\n";
}

int main() {
    demo_shared_ptr_cycle();
    demo_weak_ptr_breaks_cycle();
    std::cout << "main 结束\n";
    return 0;
}