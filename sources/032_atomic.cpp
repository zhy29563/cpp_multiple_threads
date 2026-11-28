/* std::atomic 提供无锁原子操作，无锁计数既正确又通常比 mutex 快。
 * fetch_add(1) 原子地加 1；atomic 不可拷贝，用 load() 读取。
 * 默认 seq_cst 内存序最安全，适合入门。
 */

#include <atomic>
#include <cstdlib>
#include <iostream>
#include <thread>
#include <vector>

const int kThreads = 4;
const int kLoops = 20000;

std::atomic<int> g_counter(0);

void increment() {
  for (int i = 0; i < kLoops; ++i) {
    g_counter.fetch_add(1);  // 等价于 ++g_counter，原子操作
  }
}

int main() {
  std::cout << std::boolalpha;
  std::cout << "atomic<int> 是否无锁: " << g_counter.is_lock_free()
            << std::endl;
  std::cout << "期望值: " << kThreads * kLoops << std::endl;

  std::vector<std::thread> threads;
  for (int i = 0; i < kThreads; ++i) {
    threads.push_back(std::thread(increment));
  }
  for (size_t j = 0; j < threads.size(); ++j) {
    threads[j].join();
  }

  int result = g_counter.load();
  std::cout << "实际值: " << result << std::endl;
  std::cout << (result == kThreads * kLoops ? "结论: 结果正确"
                                            : "结论: 结果错误")
            << std::endl;

  return EXIT_SUCCESS;
}
