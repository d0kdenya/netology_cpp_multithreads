#include "thread_pool.h"
#include <iostream>
#include <chrono>
#include <thread>

void task1() {
   std::cout << "Выполняется task1 в потоке " << std::this_thread::get_id() << "\n";
}

void task2() {
   std::cout << "Выполняется task2 в потоке " << std::this_thread::get_id() << "\n";
}

int main() {
   setlocale(LC_ALL, "Russian");

   thread_pool pool;

   for (int i = 0; i < 5; i++) {
      std::this_thread::sleep_for(std::chrono::seconds(1));

      auto f1 = pool.submit(task1);
      auto f2 = pool.submit(task2);

      f1.get();
      f2.get();
   }

   std::cout << "Все задачи завершены.\n";
   return 0;
}