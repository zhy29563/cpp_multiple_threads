/* async/thread 把实参 decay-copy 到共享状态，再作为右值传给可调用对象。
 * - 按 const int& 接收时，绑定到副本，地址与 main 不同
 * - 期望 int& 的形参直接传 x 会编译失败（右值无法绑定非 const 左值引用），
 *   必须用 std::ref(x) 才能绑定原对象（与 026 同源）
 */

#include <iostream>
#include <future>
#include <functional>
#include <cstdlib>

void observe(const int& x)
{
    std::cout << "  observe: &x = " << &x << ", x = " << x << std::endl;
}

void modify(int& x)
{
    std::cout << "  modify: &x = " << &x << ", 修改前 x = " << x << std::endl;
    x = 999;
}

int main()
{
    int x = 100;
    std::cout << "main: &x = " << &x << ", x = " << x << std::endl;

    // 1. 默认：绑定到共享状态中的副本，地址不同
    std::cout << "-- 默认传值（const& 绑定到副本）--" << std::endl;
    std::future<void> f1 = std::async(observe, x);
    f1.get();

    // 2. std::ref：绑定到 main 中的原对象，地址相同
    std::cout << "-- std::ref 传引用 --" << std::endl;
    std::future<void> f2 = std::async(observe, std::ref(x));
    f2.get();

    // 3. int& 形参必须用 std::ref 才能修改原对象
    std::future<void> f3 = std::async(modify, std::ref(x));
    f3.get();
    std::cout << "std::ref 后 main 的 x = " << x << "（已被修改）" << std::endl;

    // 注意：std::async(modify, x) 会编译失败（右值无法绑定 int&）。
    return EXIT_SUCCESS;
}
