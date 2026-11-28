# 1. 数据竞争与未定义行为

多个线程同时访问同一共享数据，且至少一个在写、又没有同步措施时，就发生**数据竞争**，结果是未定义行为（UB）。典型表现是"丢失更新"：两个线程都读到旧值再加 1，写回后只算一次。

示例 029 用 `读 → yield → 写回` 人为放大竞争窗口，让错误结果稳定可见。它只做普通整型读写，不会越界、不会悬空、不会崩溃——这是**受控教学演示**，真实代码严禁依赖 UB。

# 2. mutex 与 lock_guard

`std::mutex` 提供互斥，`std::lock_guard<std::mutex>` 用 RAII 在构造时加锁、析构时解锁，异常安全且不可拷贝，是最简单的加锁方式（示例 030）。需要两把锁时用 `std::lock(m1, m2)` 配合 `std::adopt_lock` 避免死锁。

# 3. unique_lock

`std::unique_lock` 比 `lock_guard` 灵活：可 `defer_lock` 延迟加锁、`try_lock` 尝试加锁、`owns_lock` 查询状态、手动 `lock()/unlock()`、可移动。它是 `condition_variable::wait` 的强制入参（示例 031、033）。

# 4. atomic

`std::atomic<int>` 提供无锁原子操作，`fetch_add(1)` 原子地加 1，结果正确且通常比 mutex 快（示例 032）。用 `load()` 读取，不可拷贝。默认 `seq_cst` 最安全；`memory_order_relaxed` 只适合纯计数。

**注意**
> 多个 atomic 的连续操作不能整体原子化；涉及不变量仍需 mutex。`volatile` 不是同步原语，不能用来修复数据竞争。

# 5. condition_variable

条件变量用于"等待某个条件成立"，配合 mutex 与 `unique_lock`。必须传**谓词**给 `wait`：

```cpp
cv.wait(lock, [](){ return !queue.empty(); });
```

`wait` 内部在持锁下反复检查谓词，被唤醒后重新获锁再返回，天然防止虚假唤醒与丢失通知（示例 033）。

# 6. 选型表

| 场景 | 推荐工具 |
|------|----------|
| 简单的互斥保护 | `mutex` + `lock_guard` |
| 需要延迟/尝试加锁、配合 cv | `unique_lock` |
| 单一共享计数、标志 | `atomic` |
| 等待条件成立 | `condition_variable` + `unique_lock` + 谓词 |

# 7. 示例索引

- 029 `data_race`：数据竞争与丢失更新
- 030 `mutex_lock_guard`：用 mutex 修复竞争
- 031 `unique_lock`：灵活加锁
- 032 `atomic`：无锁计数
- 033 `condition_variable`：生产者-消费者
