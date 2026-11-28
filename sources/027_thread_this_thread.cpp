#include <iostream>
#include <thread>
#include <chrono>
#include <cstdlib>

void worker(int id)
{
    std::cout << "worker " << id << ": id = " << std::this_thread::get_id() << std::endl;

    // yield(): 让出时间片给其他就绪线程，仅是"提示"，不保证切换，
    // 输出交错属正常，不可用于同步
    for (int i = 0; i < 3; ++i) {
        std::this_thread::yield();
        std::cout << "worker " << id << ": yield " << i << std::endl;
    }

    // sleep_for(): 至少睡眠指定时长（实际可能更久）
    std::this_thread::sleep_for(std::chrono::milliseconds(50));

    // sleep_until(): 睡到某个时间点，steady_clock 不受系统校时影响
    std::chrono::steady_clock::time_point deadline =
        std::chrono::steady_clock::now() + std::chrono::milliseconds(50);
    std::this_thread::sleep_until(deadline);

    std::cout << "worker " << id << ": end" << std::endl;
}

int main()
{
    std::cout << "main thread id = " << std::this_thread::get_id() << std::endl;

    std::thread t1(worker, 1);
    std::thread t2(worker, 2);
    t1.join();
    t2.join();

    std::cout << "main: end" << std::endl;
    return EXIT_SUCCESS;
}
