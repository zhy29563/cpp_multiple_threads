/* 数据竞争（受控教学演示）
 *
 * 四个线程对同一个全局变量做 "读 -> yield -> 写回"，人为放大竞争窗口，
 * 让"丢失更新"稳定可见。这里只做普通整型读写，无越界、无悬空、无双重释放，
 * 因此不会崩溃——只是结果错误。
 *
 * 注意：这本质上仍是数据竞争（标准层面属未定义行为），真实代码严禁如此编写。
 * 正确做法见 030_mutex_lock_guard.cpp 与 032_atomic.cpp。
 */

#include <iostream>
#include <thread>
#include <vector>
#include <cstdlib>

const int kThreads = 4;
const int kLoops = 20000;

int g_counter = 0;

void unsafe_increment()
{
    for (int i = 0; i < kLoops; ++i) {
        int tmp = g_counter;          // 读
        std::this_thread::yield();    // 放大窗口：让出时间片
        g_counter = tmp + 1;          // 写回（旧值 +1，更新被覆盖）
    }
}

int main()
{
    std::cout << "演示数据竞争（受控教学示例，真实代码禁止）" << std::endl;
    std::cout << "期望值: " << kThreads * kLoops << std::endl;

    std::vector<std::thread> threads;
    for (int i = 0; i < kThreads; ++i) {
        threads.push_back(std::thread(unsafe_increment));
    }
    for (size_t j = 0; j < threads.size(); ++j) {
        threads[j].join();
    }

    std::cout << "实际值: " << g_counter << std::endl;
    if (g_counter != kThreads * kLoops) {
        std::cout << "结论: 发生丢失更新" << std::endl;
    } else {
        std::cout << "结论: 本次未观察到丢失更新（竞争结果不确定）" << std::endl;
    }

    return EXIT_SUCCESS;
}
