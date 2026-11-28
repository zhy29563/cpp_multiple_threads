# 1. 共享状态（shared state）心智模型

`future` 是"结果收据"，真正的结果存放在共享状态中。`async`、`promise`、`packaged_task` 都是共享状态的**生产者**，`future` 是**消费者**。调用 `get()` 会等待状态就绪并取出结果（或重抛异常），且只能取一次。

# 2. 三种生产者对比

| 方式 | 是否自动启动线程 | 结果来源 | 异常去向 |
|------|----------------|----------|----------|
| `std::async` | 是（按启动策略） | 可调用对象返回值 | 存入共享状态，`get()` 重抛（见 018） |
| `std::promise` | 否 | 手动 `set_value()` | `set_exception()` |
| `std::packaged_task` | 否 | 包装的任务 `operator()` 返回值 | 存入共享状态，`get()` 重抛 |

`async` 一步到位；`promise` 适合"结果由别处产生"；`packaged_task` 把任务与 future 绑定，但由你决定何时何地运行（线程、线程池或当前线程）。

# 3. broken_promise

若 `promise` 析构前没调用 `set_value()` 或 `set_exception()`，其 `future` 会得到 `std::future_error`（错误码 `broken_promise`）。`promise` 只能移动，传入线程用 `std::move`。

# 4. shared_future

`future::get()` 一次性且会移动值。调用 `future::share()` 得到 `shared_future`，可拷贝给多个等待者，各自重复 `get()`，结果一致且并发安全（示例 037）。

# 5. 超时等待

- `wait_for(duration)` / `wait_until(time_point)` 返回 `std::future_status::{ready, timeout, deferred}`。
- `deferred` 表示任务尚未启动，不会阻塞；`timeout` 不是错误。
- `wait_until` 用 `steady_clock` 更稳，不受系统校时影响（示例 038）。

# 6. std::ref 传引用

`async`/`thread` 默认把实参 decay-copy 进共享状态，再作为右值传入。按 `const int&` 接收时绑定的是副本（地址不同）；期望 `int&` 的形参直接传会编译失败，必须传 `std::ref(x)` 才能绑定原对象（示例 039，与 026 同源）。

# 7. 示例索引

- 035 `promise`：设值、设异常、broken_promise
- 036 `packaged_task`：包装任务，对比 async
- 037 `shared_future`：多等待者共享结果
- 038 `future_wait`：wait_for / wait_until 轮询
- 039 `std_ref`：拷贝 vs 传引用
