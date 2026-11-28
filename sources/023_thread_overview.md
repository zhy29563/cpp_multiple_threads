# 1. std::thread 与 std::async 的定位差异

`std::async` 是**高级接口**：它返回一个 `future`，你通过 `future` 取得结果、等待任务、传播异常，线程的创建细节由标准库管理。

`std::thread` 是**底层接口**：它直接代表一个线程，你必须自己管理它的生命周期，也没有内建的结果与异常传递机制。

| 特性 | std::async + future | std::thread |
|------|--------------------|-------------|
| 获取返回值 | `future::get()` | 需自己设计共享状态 |
| 异常传播 | 存入共享状态，由 `get()` 重抛 | 未捕获会终止程序 |
| 启动策略 | 可选 async / deferred / 默认 | 总是立即启动新线程 |
| 生命周期 | future 析构可能阻塞等待任务 | 必须显式 `join()` 或 `detach()` |

# 2. join 与 detach

`std::thread` 对象构造后处于 `joinable()` 状态。在它析构前，必须二选一：

- `join()`：阻塞等待线程结束，并回收线程句柄。
- `detach()`：将线程与对象分离，让其独立运行，之后无法再控制它。

如果线程对象析构时仍是 `joinable()`，会调用 `std::terminate()` 终止整个程序。重复 `join()` 会抛出 `std::system_error`，可用 `if (t.joinable())` 守卫。

**注意**
> `detach()` 后必须保证线程不引用已销毁的局部变量、栈对象；主线程也需保活（例如 `sleep_for`），否则进程退出会直接杀死分离线程。示例 025 只演示正确用法，不制造崩溃。

# 3. 参数传递

`std::thread` 会把实参 decay-copy 到线程内部存储，再作为右值传给可调用对象。因此：

- 按值 / `const int&` 接收时，拿到的是内部副本（地址与调用方不同），改动不会回写；
- 形参声明为 `int&` 时，直接传左值会因"右值无法绑定非 const 左值引用"而**编译失败**，必须传 `std::ref(x)` 才能绑定原对象。

要共享对象，请传指针或 `std::ref`（示例 026）。

# 4. this_thread 工具

- `std::this_thread::get_id()`：当前线程 ID
- `std::this_thread::yield()`：让出时间片，仅是**调度提示**，不保证切换，不可用于同步
- `std::this_thread::sleep_for(duration)`：至少睡眠指定时长（实际可能更久）
- `std::this_thread::sleep_until(time_point)`：睡到指定时间点，常用 `steady_clock`

# 5. 示例索引

- 024 `thread_basic_join`：启动与 join
- 025 `thread_join_vs_detach`：join 与 detach 对比
- 026 `thread_pass_parameters`：传参与 `int&` 陷阱
- 027 `thread_this_thread`：`this_thread` 工具
