/* 用 mutex + lock_guard 修复 029_data_race.cpp 的计数竞争。
 *
 * lock_guard 在构造时加锁、析构时解锁（RAII），异常安全。
 * 它保证同一时刻只有一个线程进入临界区，因此结果正确。
 */

#include <cstdlib>
#include <iostream>
#include <mutex>
#include <thread>
#include <vector>

const int kThreads = 4;
const int kLoops = 20000;

int g_counter = 0;
std::mutex g_mutex;

void safe_increment() {
  for (int i = 0; i < kLoops; ++i) {
    std::lock_guard<std::mutex> lock(g_mutex);  // 构造加锁
    g_counter = g_counter + 1;
    // 离开作用域自动解锁（即使中途抛异常也会解锁）
  }
}

int main() {
  std::cout << "用 mutex 保护共享计数" << std::endl;
  std::cout << "期望值: " << kThreads * kLoops << std::endl;

  std::vector<std::thread> threads;
  for (int i = 0; i < kThreads; ++i) {
    threads.push_back(std::thread(safe_increment));
  }
  for (size_t j = 0; j < threads.size(); ++j) {
    threads[j].join();
  }

  std::cout << "实际值: " << g_counter << std::endl;
  std::cout << (g_counter == kThreads * kLoops ? "结论: 结果正确"
                                               : "结论: 结果错误")
            << std::endl;

  return EXIT_SUCCESS;
}
