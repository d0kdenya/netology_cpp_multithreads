#include <iostream>
#include <vector>
#include <thread>
#include <chrono>
#include <iomanip>
#include <mutex>

using namespace std;

mutex print_mutex;

void sum_part(const vector<int>& a, const vector<int>& b, vector<int>& c, size_t start, size_t end) {
   for (size_t i = start; i < end; i++) {
      c[i] = a[i] + b[i];
   }
}

double parallel_sum(size_t n, int num_threads) {
   vector<int> a(n, 1), b(n, 2), c(n, 0);

   auto start_time = chrono::high_resolution_clock::now();

   vector<thread> threads;
   size_t block = n / num_threads;

   for (int t = 0; t < num_threads; t++) {
      size_t start = t * block;
      size_t end = (t == num_threads - 1) ? n : start + block;
      threads.emplace_back(sum_part, cref(a), cref(b), ref(c), start, end);
   }

   for (auto& th : threads) {
      th.join();
   }

   auto end_time = chrono::high_resolution_clock::now();
   chrono::duration<double> diff = end_time - start_time;
   return diff.count();
}

int main() {
   setlocale(LC_ALL, "Russian");

   vector<size_t> sizes = { 1000, 10000, 100000, 1000000 };
   vector<int> threads = { 1, 2, 4, 8, 16 };

   cout << "Количество аппаратных ядер - " << thread::hardware_concurrency() << "\n\n";

   cout << setw(10) << " ";
   for (auto n : sizes) cout << setw(12) << n;
   cout << "\n";

   for (int t : threads) {
      cout << setw(2) << t << " потоков";
      for (auto n : sizes) {
         double time = parallel_sum(n, t);
         cout << setw(12) << fixed << setprecision(6) << time << "s";
      }
      cout << "\n";
   }

   return 0;
}
