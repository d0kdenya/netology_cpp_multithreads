#include <iostream>
#include <vector>
#include <future>
#include <thread>
#include <algorithm>

using namespace std;

void find_min_async(vector<int>& arr, int start, promise<int> prom) {
   int min_index = start;
   for (int j = start + 1; j < (int)arr.size(); j++) {
      if (arr[j] < arr[min_index]) {
         min_index = j;
      }
   }
   prom.set_value(min_index);
}

void selection_sort(vector<int>& arr) {
   int n = arr.size();

   for (int i = 0; i < n - 1; i++) {
      promise<int> prom;
      future<int> fut = prom.get_future();

      thread t(find_min_async, ref(arr), i, move(prom));
      t.detach();

      int min_index = fut.get();

      if (min_index != i) {
         swap(arr[i], arr[min_index]);
      }
   }
}

int main() {
   setlocale(LC_ALL, "Russian");

   vector<int> arr = { 29, 10, 14, 37, 13 };

   cout << "Исходный массив: ";
   for (int x : arr) cout << x << " ";
   cout << endl;

   selection_sort(arr);

   cout << "Отсортированный массив: ";
   for (int x : arr) cout << x << " ";
   cout << endl;

   return 0;
}