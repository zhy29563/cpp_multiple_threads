/* future::get() 只能调用一次且会移动值。
 * future::share() 消费原 future，返回 shared_future；
 * 它可拷贝给多个等待者，各自重复 get()，结果一致。
 */

#include <iostream>
#include <thread>
#include <future>
#include <vector>
#include <cstdlib>

int main()
{
    std::future<int> fut = std::async([](){ return 42; });

    // share() 只能调一次，会"消费"原 future
    std::shared_future<int> sf = fut.share();

    // 按值捕获 shared_future 副本，每个线程各自 get()
    std::vector<std::thread> threads;
    for (int i = 0; i < 3; ++i) {
        threads.push_back(std::thread([sf](){
            std::cout << "线程读到: " << sf.get() << std::endl;
        }));
    }
    for (size_t j = 0; j < threads.size(); ++j) {
        threads[j].join();
    }

    // 主线程也能重复 get()
    std::cout << "主线程读到: " << sf.get() << std::endl;

    return EXIT_SUCCESS;
}
