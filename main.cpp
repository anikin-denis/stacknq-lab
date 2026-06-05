#include <iostream>
#include <chrono>
#include <cstdlib>
#include <ctime>
#include <string>
#include "stack.h"
#include "queue.h"

using namespace std;

int main() {
  srand(static_cast<unsigned>(time(nullptr)));

  stack_array sa(100000);
  auto t0 = chrono::high_resolution_clock::now();
  for (int i = 0; i < 100000; i++) sa.push(static_cast<char>(33 + rand() % 94));
  double ms_array = chrono::duration<double, milli>(chrono::high_resolution_clock::now() - t0).count();

  stack_link sl;
  t0 = chrono::high_resolution_clock::now();
  for (int i = 0; i < 100000; i++) sl.push(static_cast<char>(33 + rand() % 94));
  double ms_link = chrono::duration<double, milli>(chrono::high_resolution_clock::now() - t0).count();

  cout << "stack_array 100k: " << ms_array << " ms\n";
  cout << "stack_link 100k: " << ms_link << " ms\n\n";

  string s1 = "a1b2c3!4@5";
  cout << "input: " << s1 << '\n';
  stack_array digits(s1.size()), others(s1.size());
  for (char c : s1) {
    if (c >= '0' && c <= '9') digits.push(c);
    else others.push(c);
  }
  cout << "digits: "; digits.print();
  cout << "others: "; others.print();
  cout << '\n';

  string s2 = "a1b2c3!4@5";
  cout << "input: " << s2 << '\n';
  stack_array vowels(s2.size()), consonants(s2.size()), nonletters(s2.size());
  for (char c : s2) {
    char l = tolower(c);
    bool is_vowel = l=='a' || l=='e' || l=='i' || l=='o' || l=='u';
    if (!isalpha(c)) nonletters.push(c);
    else if (is_vowel) vowels.push(c);
    else consonants.push(c);
  }
  cout << "vowels: "; vowels.print();
  cout << "consonants: "; consonants.print();
  cout << "nonletters: "; nonletters.print();
  cout << '\n';

  int arr[] = {5, 3, 8, 1, 9, 2, 7, 4, 6};
  int n = sizeof(arr) / sizeof(arr[0]);
  cout << "before: ";
  for (int i = 0; i < n; i++) cout << arr[i] << ' ';
  cout << '\n';
  stack_array src(n), sorted(n);
  for (int i = 0; i < n; i++) src.push('0' + arr[i]);
  while (!src.empty()) {
    char c = src.pop();
    while (!sorted.empty() && sorted.peek() > c)
      src.push(sorted.pop());
    sorted.push(c);
  }
  stack_array result(n);
  while (!sorted.empty()) result.push(sorted.pop());
  cout << "sorted: "; result.print();
  cout << '\n';

  queue_circular q(6);
  for (char c : {'A','B','C','D'}) q.push(c);
  q.print();
  cout << "dequeued: " << q.pop() << '\n';
  cout << "dequeued: " << q.pop() << '\n';
  q.print();
  for (char c : {'E','F','G','H','I','J'}) q.push(c);
  q.print();
  for (int i = 0; i < 5; i++) cout << "dequeued: " << q.pop() << '\n';
  q.print();
  for (int i = 0; i < 3; i++) q.pop();
  q.print();
  cout << '\n';

  queue_circular q2(8);
  q2.push('X'); q2.push('Y'); q2.push('Z');
  q2.print();
  q2.clear();
  q2.print();
  cout << '\n';

  queue_priority pq;
  struct Entry { char c; int priority; };
  Entry entries[] = {{'D',1},{'B',3},{'F',2},{'A',5},{'C',4},{'E',2}};
  for (auto& e : entries) pq.push(e.c, e.priority);
  cout << "enqueued: "; pq.print();
  cout << "dequeued: ";
  while (!pq.empty()) {
    int priority = pq.front_priority();
    cout << pq.pop() << '(' << priority << ')' << (pq.empty() ? "\n" : " ");
  }
}
