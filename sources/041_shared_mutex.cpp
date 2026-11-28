/* C++17 std::shared_mutex（读写锁）：
 * - 读者：std::shared_lock 获取共享锁，多个读者可同时进入
 * - 写者：std::unique_lock 获取独占锁，与所有读者、写者互斥
 * 适合读多写少的场景。
 *
 * std::shared_lock 是 C++14 引入的，shared_mutex 是 C++17 新增。
 */

#include <iostream>
#include <thread>
#include <vector>
#include <shared_mutex>
#include <mutex>
#include <chrono>
#include <cstdlib>

std::shared_mutex g_rw_mutex;
int g_data = 0;

void reader(int id)
{
    for (int i = 0; i < 2; ++i) {
        std::shared_lock<std::shared_mutex> lock(g_rw_mutex);  // 共享锁：读者可并发
        std::cout << "reader " << id << " 读到 " << g_data << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
}

void writer(int id)
{
    for (int i = 0; i < 2; ++i) {
        std::unique_lock<std::shared_mutex> lock(g_rw_mutex);  // 独占锁：写者互斥
        ++g_data;
        std::cout << "writer " << id << " 写入 " << g_data << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
}

int main()
{
    // winpthread 对 PTHREAD_RWLOCK_INITIALIZER 采用惰性初始化（哨兵值 -1），
    // 多个新线程首次同时进入会竞态触发内部断言。主线程先加锁/解锁一次完成初始化。
    // Linux 等平台使用真正的静态初始化，无需此步。
    g_rw_mutex.lock();
    g_rw_mutex.unlock();

    std::vector<std::thread> threads;
    for (int i = 0; i < 3; ++i) {
        threads.push_back(std::thread(reader, i));
    }
    for (int i = 0; i < 2; ++i) {
        threads.push_back(std::thread(writer, i));
    }
    for (size_t j = 0; j < threads.size(); ++j) {
        threads[j].join();
    }

    std::cout << "最终值: " << g_data << "（应为 4）" << std::endl;
    return EXIT_SUCCESS;
}
