#pragma once
#include <queue>
#include <mutex>
#include <condition_variable>
#include <optional>

template<typename T>
class safe_queue {
private:
   std::queue<T> q;
   mutable std::mutex m;
   std::condition_variable cv;

public:
   safe_queue() = default;
   ~safe_queue() = default;

   void push(T value) {
      {
         std::unique_lock<std::mutex> lock(m);
         q.push(std::move(value));
      }
      cv.notify_one();
   }

   T pop() {
      std::unique_lock<std::mutex> lock(m);
      cv.wait(lock, [this]() { return !q.empty(); });
      T value = std::move(q.front());
      q.pop();
      return value;
   }

   std::optional<T> try_pop() {
      std::unique_lock<std::mutex> lock(m);
      if (q.empty()) return {};
      T value = std::move(q.front());
      q.pop();
      return value;
   }

   bool empty() const {
      std::unique_lock<std::mutex> lock(m);
      return q.empty();
   }
};
