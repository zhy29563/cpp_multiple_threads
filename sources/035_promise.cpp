/* promise 与 future 配对：
 * get_future() 取得 future，set_value() 设结果，set_exception() 设异常。
 * promise 只能移动；get_future() 只能调一次；恰好设值或设异常一次。
 * 若 promise 析构时未设任何结果，future 会收到 broken_promise 异常。
 */

#include <iostream>
#include <thread>
#include <future>
#include <exception>
#include <stdexcept>
#include <chrono>
#include <cstdlib>

void set_value_task(std::promise<int> prom)
{
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    prom.set_value(100);
}

void set_exception_task(std::promise<int> prom)
{
    prom.set_exception(std::make_exception_ptr(std::runtime_error("promise 异常")));
}

int main()
{
    // 1. 正常设值
    std::promise<int> prom;
    std::future<int> fut = prom.get_future();
    std::thread t(set_value_task, std::move(prom));
    std::cout << "等待 promise 设值..." << std::endl;
    std::cout << "得到结果: " << fut.get() << std::endl;
    t.join();

    // 2. 设异常：与 018 的 async 异常传播呼应
    std::promise<int> prom2;
    std::future<int> fut2 = prom2.get_future();
    std::thread t2(set_exception_task, std::move(prom2));
    try {
        fut2.get();
    } catch (const std::exception& e) {
        std::cout << "捕获异常: " << e.what() << std::endl;
    }
    t2.join();

    // 3. broken_promise：promise 析构时未设值
    std::future<int> fut3;
    {
        std::promise<int> prom3;
        fut3 = prom3.get_future();
    }  // prom3 析构，未 set_value
    try {
        fut3.get();
    } catch (const std::future_error& e) {
        std::cout << "broken_promise: " << e.what() << std::endl;
    }

    return EXIT_SUCCESS;
}
