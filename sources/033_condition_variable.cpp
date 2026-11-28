/* 生产者-消费者：condition_variable + mutex + unique_lock。
 *
 * 关键：wait 必须传谓词（带条件的重载），它在持锁下反复检查谓词，
 * 被唤醒后重新获锁再返回，天然防止虚假唤醒与丢失通知。
 */

#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <chrono>
#include <cstdlib>

const int kCount = 5;

std::queue<int> g_queue;
std::mutex g_mutex;
std::condition_variable g_cv;

void producer()
{
    for (int i = 1; i <= kCount; ++i) {
        {
            std::lock_guard<std::mutex> lock(g_mutex);
            g_queue.push(i);
            std::cout << "producer: 生产 " << i << std::endl;
        }  // 先释放锁，再通知，避免被唤醒的线程立刻阻塞在锁上
        g_cv.notify_one();
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
}

void consumer()
{
    for (int i = 1; i <= kCount; ++i) {
        int value = 0;
        {
            std::unique_lock<std::mutex> lock(g_mutex);
            // 必须传谓词：防止虚假唤醒
            g_cv.wait(lock, [](){ return !g_queue.empty(); });
            value = g_queue.front();
            g_queue.pop();
        }
        std::cout << "consumer: 消费 " << value << std::endl;
    }
}

int main()
{
    std::thread t_producer(producer);
    std::thread t_consumer(consumer);
    t_producer.join();
    t_consumer.join();

    std::cout << "队列处理完毕，结束" << std::endl;
    return EXIT_SUCCESS;
}
