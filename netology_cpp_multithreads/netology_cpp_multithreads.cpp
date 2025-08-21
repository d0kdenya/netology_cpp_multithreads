#include <iostream>
#include <vector>
#include <algorithm>
#include <future>
#include <thread>
#include <iterator>
#include <numeric>

using namespace std;

template <typename Iterator, typename Func>
void parallel_for_each(Iterator first, Iterator last, Func f) {
   auto length = distance(first, last);
   if (length == 0) return;

   if (length < 1000) {
      for_each(first, last, f);
   }
   else {
      Iterator mid = first;
      advance(mid, length / 2);

      auto handle = async(launch::async, parallel_for_each<Iterator, Func>, first, mid, f);

      parallel_for_each(mid, last, f);

      handle.get();
   }
}

int main() {
   setlocale(LC_ALL, "Russian");

   vector<int> data(10000);
   iota(data.begin(), data.end(), 0);

   auto func = [](int& x) { x *= 2; };

   parallel_for_each(data.begin(), data.end(), func);

   cout << "Пример результата: ";
   for (int i = 0; i < 10; i++) cout << data[i] << " ";
   cout << "..." << endl;

   return 0;
}
