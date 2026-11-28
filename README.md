# cpp_multiple_threads

C++ 标准库多线程教学示例集。每个编号文件都是一个独立的可执行程序，配有中文注释，覆盖从 `std::async` 基础到 C++17 并发特性的完整学习路径。

当前使用 **C++17** 标准。

## 内容索引

| 编号 | 主题 | 文件 |
|------|------|------|
| 001–016 | `async` / `future` 入门 | 四种可调用对象（全局函数、成员函数、函数对象、Lambda）× 四种签名（有/无参、有/无返回值） |
| 017–022 | 异常与启动策略 | `017_async_summry.md`、`018_async_exception.cpp`、`019_async_launch.md`、`020`–`022` 三种 `launch` 策略 |
| 023–027 | 裸 `std::thread` | `023_thread_overview.md`；join、detach、传参、`this_thread` |
| 028–033 | 同步原语 | `028_synchronization_overview.md`；数据竞争、mutex/lock_guard、unique_lock、atomic、condition_variable |
| 034–039 | future 进阶 | `034_future_advanced_overview.md`；promise、packaged_task、shared_future、超时等待、`std::ref` |
| 040–044 | C++17 并发 | `040_cpp17_overview.md`；shared_mutex、scoped_lock、`is_always_lock_free`、并行算法 |

共 38 个示例程序、6 篇概述文档。每篇概述文档末尾列有对应的示例索引，建议按编号顺序上机。

## 构建

需要 CMake 3.14+ 和支持 C++17 的编译器。

```bash
cmake -S . -B build
cmake --build build
```

CMake 通过 `find_package(Threads REQUIRED)` 和 `ADD_THREAD_EXAMPLE()` 辅助函数，为每个示例统一链接 `Threads::Threads`，在 Linux/GCC 下会正确传播 `-pthread`。

## 运行

```bash
cd build
./029_data_race.exe          # Windows
# 或 ./029_data_race         # Linux/macOS
```

所有程序独立运行，无需输入；部分示例通过 `sleep_for` 展示并发交错，运行数秒属正常现象。

## 环境注意事项

- **并行算法（044）**：libstdc++ 的 PSTL 默认需要 TBB 才能真并行；未安装 TBB 时退回串行后端，API 与结果不变，只是 `seq`/`par`/`par_unseq` 耗时相同。MSVC 自带并行后端。
- **读写锁（041）**：winpthread 的 `PTHREAD_RWLOCK_INITIALIZER` 采用惰性初始化，多线程首次同时进入可能触发内部断言。示例中由主线程先加锁/解锁一次完成预热；Linux 等平台无需此步。
- **Windows + MSVC**：若 CMake 在编译器 ABI 检测阶段失败，可改用 MinGW-w64 + Ninja，例如：

  ```bash
  cmake -G Ninja -S . -B build -DCMAKE_CXX_COMPILER=<mingw-w64>/bin/g++.exe
  cmake --build build
  ```

## 代码约定

- C++17 标准，禁用 `jthread`（C++20）等更高版本特性
- 一个编号对应一个 target，文件名与 target 名一致
- 概述文档用 `.md`，不注册为构建目标
- 多线程 `std::cout` 的整行输出可能交错，属正常现象，非逻辑错误
