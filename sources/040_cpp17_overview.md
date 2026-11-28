# 1. C++17 新增的并发设施

本仓库已升级到 C++17（`CMakeLists.txt:12`）。C++11 奠定了线程、互斥、原子与 future 的基础；C++17 在此基础上新增了四项与多线程直接相关的能力。

| 特性 | 头文件 | 说明 |
|------|--------|------|
| `std::shared_mutex` | `<shared_mutex>` | 读写锁：多个读者可并发，写者独占 |
| `std::scoped_lock` | `<mutex>` | 变参 RAII 锁，一次锁住多把 mutex 并自动防死锁 |
| `atomic<T>::is_always_lock_free` | `<atomic>` | 编译期判定某类型的原子操作是否总是无锁 |
| 执行策略 + 并行算法 | `<execution>` | `seq` / `par` / `par_unseq` 传入标准算法，实现并行化 |

# 2. shared_mutex 与 shared_lock

`std::shared_mutex` 是 C++17 新增的读写锁。读者用 `std::shared_lock<std::shared_mutex>` 获取共享锁（可并发），写者用 `std::unique_lock<std::shared_mutex>` 获取独占锁。配套方法包括 `lock_shared()` / `try_lock_shared()` / `unlock_shared()`。

**注意**
> `std::shared_lock` 本身是 C++14 引入的，C++17 才补齐 `shared_mutex`，二者常配合使用。读多写少的场景（配置缓存、只读数据表）适合用读写锁替代普通互斥量。

# 3. scoped_lock

C++17 的 `std::scoped_lock` 支持变参模板，一行锁住任意多把 mutex：

```cpp
std::scoped_lock lock(m1, m2, m3);  // C++17 类模板参数推导
```

内部等价于 `std::lock(m1, m2, ...)` 的死锁避免算法，构造加锁、析构一次性解锁，比手写 `lock_guard + adopt_lock` 更安全简洁（示例 042）。

# 4. is_always_lock_free

C++11 的 `atomic<T>::is_lock_free()` 是**运行期**、针对具体对象的查询；C++17 新增的 `atomic<T>::is_always_lock_free` 是**编译期常量**，表示在该平台上此类型的所有 atomic 实例是否总是无锁（示例 043）。

# 5. 并行算法与执行策略

`<execution>` 提供三种策略，作为算法第一个参数传入：

- `std::execution::seq`：顺序执行，不并行
- `std::execution::par`：可并行执行
- `std::execution::par_unseq`：可并行 + 向量化（要求 lambda 无数据依赖、无副作用冲突）

`for_each`、`sort`、`transform`、`reduce` 等大量算法都有带执行策略的重载（示例 044）。

**注意**
> libstdc++ 的并行 STL（PSTL）默认需要 TBB 才能真并行；未安装 TBB 时会退回串行后端，API 与结果不变，但观察不到加速。MSVC 的实现则自带并行后端。

# 6. 示例索引

- 041 `shared_mutex`：读写锁并发读、独占写
- 042 `scoped_lock`：多把锁的 RAII 与防死锁
- 043 `atomic_is_always_lock_free`：编译期 vs 运行期无锁判定
- 044 `parallel_algorithms`：执行策略与并行算法
