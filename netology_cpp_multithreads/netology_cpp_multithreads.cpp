#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <chrono>

using namespace std;

mutex mtx;
condition_variable cv;

int clients = 0;
int max_clients = 10;
bool all_clients_added = false;

void client_thread() {
   for (int i = 0; i < max_clients; i++) {
      {
         lock_guard<mutex> lock(mtx);
         clients++;
         cout << "[Клиент] Пришёл клиент. В очереди: " << clients << endl;
      }
      cv.notify_one();
      this_thread::sleep_for(chrono::seconds(1));
   }
   {
      lock_guard<mutex> lock(mtx);
      all_clients_added = true;
   }
   cv.notify_one();
}

void operator_thread() {
   while (true) {
      unique_lock<mutex> lock(mtx);
      cv.wait(lock, [] { return clients > 0 || all_clients_added; });

      if (clients > 0) {
         clients--;
         cout << "   [Операционист] Обслужен клиент. Осталось: " << clients << endl;
         lock.unlock();
         this_thread::sleep_for(chrono::seconds(2));
      }
      else if (all_clients_added && clients == 0) {
         cout << "=== Все клиенты обслужены. Окно закрыто. ===" << endl;
         break;
      }
   }
}

int main() {
   setlocale(LC_ALL, "Russian");

   cout << "Введите максимальное количество клиентов: ";
   cin >> max_clients;

   thread t1(client_thread);
   thread t2(operator_thread);

   t1.join();
   t2.join();

   return 0;
}
