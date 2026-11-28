/* C++17 并行算法与执行策略（<execution>）：
 * std::execution::seq       顺序执行
 * std::execution::par       可并行执行
 * std::execution::par_unseq 可并行 + 向量化（要求 lambda 无副作用冲突）
 * 作为第一个参数传入 for_each / sort / reduce 等算法的重载。
 *
 * 注意：libstdc++ 的 PSTL 默认需要 TBB 才能真并行；未安装 TBB 时退回
 * 串行后端，API 与结果一致，但观察不到加速。MSVC 自带并行后端。
 */

#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <execution>
#include <functional>
#include <iostream>
#include <numeric>
#include <vector>

int main() {
  const size_t n = 1000000;
  std::vector<int> v(n);
  std::iota(v.begin(), v.end(), 0);

  auto measure = [&](const char* label,
                     std::execution::sequenced_policy policy) {
    auto start = std::chrono::steady_clock::now();
    std::for_each(policy, v.begin(), v.end(), [](int& x) { x += 1; });
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
                  std::chrono::steady_clock::now() - start)
                  .count();
    std::cout << label << ": " << ms << " ms" << std::endl;
  };

  // 三种执行策略运行同一任务
  measure("seq       ", std::execution::seq);
  // par / par_unseq 不是 sequenced_policy，单独计时
  {
    auto start = std::chrono::steady_clock::now();
    std::for_each(std::execution::par, v.begin(), v.end(),
                  [](int& x) { x += 1; });
    std::cout << "par       : "
              << std::chrono::duration_cast<std::chrono::milliseconds>(
                     std::chrono::steady_clock::now() - start)
                     .count()
              << " ms" << std::endl;
  }
  {
    auto start = std::chrono::steady_clock::now();
    std::for_each(std::execution::par_unseq, v.begin(), v.end(),
                  [](int& x) { x += 1; });
    std::cout << "par_unseq : "
              << std::chrono::duration_cast<std::chrono::milliseconds>(
                     std::chrono::steady_clock::now() - start)
                     .count()
              << " ms" << std::endl;
  }

  // 并行排序与并行归约
  std::sort(std::execution::par, v.begin(), v.end(), std::greater<int>());
  long long sum = std::reduce(std::execution::par, v.begin(), v.end(), 0LL);

  std::cout << "排序后首元素 = " << v.front() << ", 末元素 = " << v.back()
            << std::endl;
  std::cout << "并行 reduce 求和 = " << sum << std::endl;
  // 初始为 0..n-1，三次 for_each 各 +1，故每元素为 3..n+2
  std::cout << "期望求和 = " << n * (n + 5LL) / 2 << std::endl;

  return EXIT_SUCCESS;
}
