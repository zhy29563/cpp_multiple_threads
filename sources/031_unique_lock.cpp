/* unique_lock 比 lock_guard 灵活：
 * 可延迟加锁（defer_lock）、尝试加锁（try_lock）、查询状态（owns_lock）、
 * 手动 lock/unlock，且可移动不可拷贝。它也是 condition_variable::wait 的入参。
 */

#include <iostream>
#include <thread>
#include <mutex>
#include <cstdlib>

std::mutex g_mutex;

void using_unique_lock()
{
    // defer_lock: 构造时不加锁
    std::unique_lock<std::mutex> lock(g_mutex, std::defer_lock);
    std::cout << "构造后 owns_lock = " << lock.owns_lock() << std::endl;

    // try_lock: 尝试加锁，失败不阻塞
    if (lock.try_lock()) {
        std::cout << "try_lock 成功, owns_lock = " << lock.owns_lock() << std::endl;

        // 手动解锁后再加锁；重复 lock/unlock 会抛 system_error
        lock.unlock();
        std::cout << "unlock 后 owns_lock = " << lock.owns_lock() << std::endl;

        lock.lock();
        std::cout << "lock 后 owns_lock = " << lock.owns_lock() << std::endl;
        // 析构时若仍持有锁，会自动解锁
    } else {
        std::cout << "try_lock 失败（锁被其他线程持有）" << std::endl;
    }
}

int main()
{
    std::thread t(using_unique_lock);
    t.join();

    std::cout << "main: end" << std::endl;
    return EXIT_SUCCESS;
}
