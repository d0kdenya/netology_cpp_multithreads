#include <iostream>
#include <thread>
#include <vector>
#include <mutex>
#include <chrono>
#include <random>
#include <iomanip>

using namespace std;

mutex print_mutex;

int num_threads = 4;
int bar_length = 30;

const string RESET = "\033[0m";
const string GREEN = "\033[32m";
const string RED = "\033[31m";

void worker(int thread_num) {
   auto start_time = chrono::high_resolution_clock::now();
   random_device rd;
   mt19937 gen(rd());
   uniform_int_distribution<> dist(0, 9);

   string progress(bar_length, ' ');

   for (int i = 0; i < bar_length; i++) {
      this_thread::sleep_for(chrono::milliseconds(150 + dist(gen) * 20));

      bool error = (dist(gen) == 0);
      if (error)
         progress[i] = 'E';
      else
         progress[i] = '#';

      {
         lock_guard<mutex> lock(print_mutex);
         cout << "\033[" << (thread_num + 1) << ";0H";
         cout << "Поток " << setw(2) << thread_num + 1
            << " | id: " << this_thread::get_id()
            << " | [";
         for (int j = 0; j <= i; j++) {
            if (progress[j] == 'E')
               cout << RED << 'X' << RESET;
            else
               cout << GREEN << '#' << RESET;
         }
         for (int j = i + 1; j < bar_length; j++) cout << ' ';
         cout << "]";
         cout.flush();
      }
   }

   auto end_time = chrono::high_resolution_clock::now();
   chrono::duration<double> elapsed = end_time - start_time;

   {
      lock_guard<mutex> lock(print_mutex);
      cout << "\033[" << (thread_num + 1) << ";0H";
      cout << "Поток " << setw(2) << thread_num + 1
         << " | id: " << this_thread::get_id()
         << " | [";
      for (int j = 0; j < bar_length; j++) {
         if (progress[j] == 'E')
            cout << RED << 'X' << RESET;
         else
            cout << GREEN << '#' << RESET;
      }
      cout << "] Время: " << fixed << setprecision(3) << elapsed.count() << "s   ";
   }
}

int main() {
   setlocale(LC_ALL, "Russian");

   cout << "Введите количество потоков: ";
   cin >> num_threads;
   cout << "Введите длину прогресс-бара: ";
   cin >> bar_length;

   cout << "\033[2J\033[H";

   vector<thread> threads;
   for (int i = 0; i < num_threads; i++) {
      threads.emplace_back(worker, i);
   }

   for (auto& t : threads) t.join();

   cout << "\n=== Все потоки завершили работу ===\n";
   return 0;
}