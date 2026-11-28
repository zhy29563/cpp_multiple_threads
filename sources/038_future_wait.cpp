/* wait_for / wait_until 返回 std::future_status::{ready, timeout, deferred}。
 * timeout 表示尚未就绪（不是错误）；deferred 表示任务尚未启动、不会阻塞。
 * wait_until 用 steady_clock 更稳，不受系统校时影响。
 */

#include <chrono>
#include <cstdlib>
#include <future>
#include <iostream>
#include <thread>

int main() {
  // 1. wait_for 轮询
  std::future<int> fut = std::async([]() {
    std::this_thread::sleep_for(std::chrono::milliseconds(150));
    return 7;
  });

  int polls = 0;
  while (fut.wait_for(std::chrono::milliseconds(50)) ==
         std::future_status::timeout) {
    ++polls;
    std::cout << "第 " << polls << " 次探测: 尚未就绪，继续等待..."
              << std::endl;
  }
  std::cout << "就绪，结果: " << fut.get() << std::endl;

  // 2. wait_until 等待到某个时间点
  std::future<int> fut2 = std::async([]() {
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    return 8;
  });
  std::chrono::steady_clock::time_point deadline =
      std::chrono::steady_clock::now() + std::chrono::milliseconds(200);
  std::cout << "wait_until: "
            << (fut2.wait_until(deadline) == std::future_status::ready
                    ? "ready"
                    : "timeout")
            << std::endl;
  std::cout << "结果: " << fut2.get() << std::endl;

  // 3. deferred 任务：wait_for 立即返回 deferred，不会启动任务；
  // get() 才同步执行
  std::future<int> deferred =
      std::async(std::launch::deferred, []() { return 9; });
  std::cout << "deferred 任务 wait_for 状态: "
            << (deferred.wait_for(std::chrono::milliseconds(0)) ==
                        std::future_status::deferred
                    ? "deferred"
                    : "其他")
            << std::endl;
  std::cout << "deferred 结果: " << deferred.get() << std::endl;

  return EXIT_SUCCESS;
}
