/* packaged_task 把可调用对象与 future 绑定，但它不启动线程。
 * 由你决定何时何地执行 task（放进线程、线程池，或当前线程同步调用），
 * 这是它与 async 的核心区别：async 既建任务又按策略立即启动。
 */

#include <iostream>
#include <thread>
#include <future>
#include <cstdlib>

int add(int a, int b)
{
    return a + b;
}

int main()
{
    // 1. 放进线程异步执行
    std::packaged_task<int(int, int)> task(add);
    std::future<int> fut = task.get_future();
    std::thread t(std::move(task), 10, 20);  // task 只能 move，不能 copy
    std::cout << "异步结果: " << fut.get() << std::endl;
    t.join();

    // 2. 也可以在当前线程同步执行
    std::packaged_task<int(int, int)> task2(add);
    std::future<int> fut2 = task2.get_future();
    task2(1, 2);
    std::cout << "同步结果: " << fut2.get() << std::endl;

    return EXIT_SUCCESS;
}
