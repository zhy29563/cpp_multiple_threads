#include <iostream>
#include <thread>
#include <chrono>
#include <cstdlib>

void function()
{
    std::cout << "child thread: start" << std::endl;
    std::cout << "child thread: id is " << std::this_thread::get_id() << std::endl;
    std::this_thread::sleep_for(std::chrono::seconds(2));

    std::cout << "child thread: end" << std::endl;
}

int main()
{
    std::cout << "parent thread: start" << std::endl;
    std::cout << "parent thread: id is " << std::this_thread::get_id() << std::endl;

    // 构造即启动；线程对象 id 与线程内部 get_id() 一致
    std::thread t(function);
    std::cout << "parent thread: thread object id is " << t.get_id() << std::endl;

    // 主线程可执行其他任务
    std::this_thread::sleep_for(std::chrono::seconds(1));
    std::cout << "parent thread: run other task" << std::endl;

    // join() 阻塞等待子线程结束并回收句柄。
    // 若不 join/detach 就销毁线程对象，会触发 std::terminate()
    if (t.joinable()) {
        t.join();
    }

    std::cout << "parent thread: end" << std::endl;
    return EXIT_SUCCESS;
}
