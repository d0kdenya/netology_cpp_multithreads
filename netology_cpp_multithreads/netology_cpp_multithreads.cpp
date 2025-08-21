#include <iostream>
#include <mutex>
#include <thread>
#include <vector>

using namespace std;

class Data {
public:
   int value;
   mutable mutex mtx;

   Data(int v = 0) : value(v) {}
};

void swap_lock(Data& d1, Data& d2) {
   if (&d1 == &d2) return;

   lock(d1.mtx, d2.mtx);
   lock_guard<mutex> lg1(d1.mtx, adopt_lock);
   lock_guard<mutex> lg2(d2.mtx, adopt_lock);

   std::swap(d1.value, d2.value);
}

void swap_scoped_lock(Data& d1, Data& d2) {
   if (&d1 == &d2) return;

   std::scoped_lock lock(d1.mtx, d2.mtx);
   std::swap(d1.value, d2.value);
}

void swap_unique_lock(Data& d1, Data& d2) {
   if (&d1 == &d2) return;

   unique_lock<mutex> ul1(d1.mtx, defer_lock);
   unique_lock<mutex> ul2(d2.mtx, defer_lock);

   lock(ul1, ul2);
   std::swap(d1.value, d2.value);
}

int main() {
   setlocale(LC_ALL, "Russian");

   Data a(10), b(20);

   cout << "Исходные значения: a=" << a.value << " b=" << b.value << endl;

   swap_lock(a, b);
   cout << "[lock]        a=" << a.value << " b=" << b.value << endl;

   swap_scoped_lock(a, b);
   cout << "[scoped_lock] a=" << a.value << " b=" << b.value << endl;

   swap_unique_lock(a, b);
   cout << "[unique_lock] a=" << a.value << " b=" << b.value << endl;

   return 0;
}
