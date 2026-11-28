/* C++17 atomic<T>::is_always_lock_free：
 * - 编译期常量（C++17）：该类型所有 atomic 实例在此平台是否总是无锁
 * - is_lock_free()（C++11）：运行期、针对具体对象的查询
 * 另外演示 compare_exchange_strong（CAS）与 fetch_add。
 */

#include <iostream>
#include <atomic>
#include <cstdlib>

int main()
{
    std::cout << std::boolalpha;

    // C++17：编译期常量，不依赖具体对象
    std::cout << "atomic<int>::is_always_lock_free = "
              << std::atomic<int>::is_always_lock_free << std::endl;
    std::cout << "atomic<long long>::is_always_lock_free = "
              << std::atomic<long long>::is_always_lock_free << std::endl;
    std::cout << "atomic<int*>::is_always_lock_free = "
              << std::atomic<int*>::is_always_lock_free << std::endl;

    // C++11：运行期查询，针对具体对象
    std::atomic<int> counter(0);
    std::cout << "counter.is_lock_free() = " << counter.is_lock_free() << std::endl;

    // CAS：期望值为 0 时把它改成 42
    int expected = 0;
    bool ok = counter.compare_exchange_strong(expected, 42);
    std::cout << "CAS 成功 = " << ok << ", 当前值 = " << counter.load() << std::endl;

    counter.fetch_add(1);
    std::cout << "fetch_add(1) 后 = " << counter.load() << std::endl;

    return EXIT_SUCCESS;
}
