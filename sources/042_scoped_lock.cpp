/* C++17 std::scoped_lock：变参 RAII 锁。
 * 一行锁住任意多把 mutex，内部用死锁避免算法（等价 std::lock），
 * 构造加锁、析构一次性解锁。此处还演示了 C++17 类模板参数推导（CTAD）。
 */

#include <iostream>
#include <thread>
#include <mutex>
#include <cstdlib>

std::mutex g_m1;
std::mutex g_m2;
int g_a = 0;
int g_b = 0;

void task()
{
    for (int i = 0; i < 10000; ++i) {
        // C++17：一行锁住两把，自动防死锁（不会因加锁顺序不同而死锁）
        std::scoped_lock lock(g_m1, g_m2);
        ++g_a;
        ++g_b;
    }
}

int main()
{
    // 对比：C++11 需写 std::lock(m1, m2) + lock_guard(adopt_lock)
    std::thread t1(task);
    std::thread t2(task);
    t1.join();
    t2.join();

    std::cout << "g_a = " << g_a << ", g_b = " << g_b << std::endl;
    std::cout << (g_a == 20000 && g_b == 20000 ? "结果正确" : "结果错误") << std::endl;
    return EXIT_SUCCESS;
}
