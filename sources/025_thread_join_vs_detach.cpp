#include <chrono>
#include <cstdlib>
#include <iostream>
#include <thread>

void task(const char* name, int seconds) {
  std::cout << name << ": start, id is " << std::this_thread::get_id()
            << std::endl;
  std::this_thread::sleep_for(std::chrono::seconds(seconds));
  std::cout << name << ": end" << std::endl;
}

int main() {
  std::cout << "parent thread: start" << std::endl;

  // joinable 线程：join() 阻塞直到它结束，之后线程对象不再可 join
  std::thread t_join(task, "join thread", 1);
  t_join.join();
  std::cout << "parent thread: join done, joinable = " << t_join.joinable()
            << std::endl;

  // detach 线程：与句柄分离，独立运行，无法再 join
  std::thread t_detach(task, "detach thread", 2);
  t_detach.detach();
  std::cout << "parent thread: detach done, joinable = " << t_detach.joinable()
            << std::endl;

  // 分离线程仍在运行，主线程必须保活；否则进程退出会直接杀死它
  std::this_thread::sleep_for(std::chrono::seconds(3));

  std::cout << "parent thread: end" << std::endl;
  return EXIT_SUCCESS;
}
