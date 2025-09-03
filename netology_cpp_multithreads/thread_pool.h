#pragma once
#include "safe_queue.h"
#include <vector>
#include <thread>
#include <future>
#include <functional>
#include <atomic>

class thread_pool {
private:
   safe_queue<std::function<void()>> tasks;
   std::vector<std::thread> workers;
   std::atomic<bool> stop;

public:
   thread_pool(size_t threads = std::thread::hardware_concurrency())
      : stop(false)
   {
      for (size_t i = 0; i < threads; ++i) {
         workers.emplace_back([this]() { this->work(); });
      }
   }

   ~thread_pool() {
      stop.store(true);
      for (size_t i = 0; i < workers.size(); ++i) {
         tasks.push([] {});
      }
      for (auto& t : workers) {
         if (t.joinable()) t.join();
      }
   }

   void work() {
      while (!stop.load()) {
         auto task = tasks.pop();
         task();
      }
   }

   template<typename F, typename... Args>
   auto submit(F&& f, Args&&... args)
      -> std::future<std::invoke_result_t<F, Args...>>
   {
      using return_type = std::invoke_result_t<F, Args...>;

      auto task_ptr = std::make_shared<std::packaged_task<return_type()>>(
         std::bind(std::forward<F>(f), std::forward<Args>(args)...)
      );

      std::future<return_type> res = task_ptr->get_future();

      tasks.push([task_ptr]() { (*task_ptr)(); });

      return res;
   }
};
