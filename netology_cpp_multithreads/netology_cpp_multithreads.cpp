#include <iostream>
#include <thread>
#include <atomic>
#include <chrono>
#include <locale>

using namespace std;

atomic<int> clients{ 0 };
int max_clients = 10;
atomic<bool> all_clients_added{ false };

void client_thread(memory_order order) {
   for (int i = 0; i < max_clients; i++) {
      clients.fetch_add(1, order);
      cout << "[Клиент] Пришёл клиент. В очереди: "
         << clients.load(order) << endl;
      this_thread::sleep_for(chrono::seconds(1));
   }
   all_clients_added.store(true, order);
}

void operator_thread(memory_order order) {
   while (true) {
      if (clients.load(order) > 0) {
         clients.fetch_sub(1, order);
         cout << "   [Операционист] Обслужен клиент. Осталось: "
            << clients.load(order) << endl;
         this_thread::sleep_for(chrono::seconds(2));
      }
      else if (all_clients_added.load(order) && clients.load(order) == 0) {
         cout << "=== Все клиенты обслужены. Окно закрыто. ===" << endl;
         break;
      }
      else {
         this_thread::sleep_for(chrono::milliseconds(100));
      }
   }
}

int main() {
   setlocale(LC_ALL, "Russian");

   cout << "Введите максимальное количество клиентов: ";
   cin >> max_clients;

   cout << "\nВыберите режим упорядочивания памяти:" << endl;
   cout << "1 - relaxed\n2 - acquire/release\n3 - seq_cst" << endl;
   int mode;
   cin >> mode;

   memory_order order = memory_order_seq_cst;

   if (mode == 1) {
      order = memory_order_relaxed;
      cout << "\n=== Режим: memory_order_relaxed ===\n" << endl;
   }
   else if (mode == 2) {
      order = memory_order_acq_rel;
      cout << "\n=== Режим: memory_order_acquire/release ===\n" << endl;
   }
   else {
      order = memory_order_seq_cst;
      cout << "\n=== Режим: memory_order_seq_cst (по умолчанию) ===\n" << endl;
   }

   thread t1(client_thread, order);
   thread t2(operator_thread, order);

   t1.join();
   t2.join();

   return 0;
}
