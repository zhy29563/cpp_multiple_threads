/* 参数传递要点：
 * std::thread 把实参 decay-copy 到线程内部存储，再作为右值传给可调用对象。
 * 因此：
 *   - 按值 / const int&：拿到的是内部副本（地址与 main 不同），改动不回写
 *   - 期望 int& 的形参：直接传 x 会编译失败（右值无法绑定非 const 左值引用），
 *     必须传 std::ref(x) 才能绑定到 main 中的原对象
 */

#include <iostream>
#include <thread>
#include <functional>
#include <cstdlib>

// const int& 会绑定到内部副本：地址不同，内容不可改
void observe_by_const_ref(const int& x)
{
    std::cout << "  [const&] &x = " << &x << ", x = " << x << std::endl;
}

// 按指针传递才能共享 main 中的对象
void modify_by_pointer(int* px)
{
    std::cout << "  [by ptr] px = " << px << std::endl;
    *px = 888;
}

// 期望 int& 的形参：只有 std::ref(x) 能让它绑定原对象
void modify_by_ref(int& x)
{
    std::cout << "  [by ref] &x = " << &x << std::endl;
    x = 999;
}

class A
{
public:
    void function(int i)
    {
        std::cout << "  [member] A::function(" << i << ") on thread "
                  << std::this_thread::get_id() << std::endl;
    }
};

int main()
{
    int x = 100;
    std::cout << "main: x = " << x << ", &x = " << &x << std::endl;

    // 1. 按值/const&：地址不同，是内部副本
    std::thread t1(observe_by_const_ref, x);
    t1.join();
    std::cout << "after const&: x = " << x << "（未被修改）" << std::endl;

    // 2. 按指针：真正修改 main 中的 x
    std::thread t2(modify_by_pointer, &x);
    t2.join();
    std::cout << "after by-pointer: x = " << x << std::endl;

    // 3. int& 形参 + std::ref：绑定到原对象
    std::thread t3(modify_by_ref, std::ref(x));
    t3.join();
    std::cout << "after std::ref: x = " << x << std::endl;

    // 4. 成员函数：&A::function 加对象地址
    A a;
    std::thread t4(&A::function, &a, 200);
    t4.join();

    // 注意：若写成 std::thread(modify_by_ref, x) 会编译失败，
    // 因为 decay-copy 出的右值无法绑定 int&。
    return EXIT_SUCCESS;
}
