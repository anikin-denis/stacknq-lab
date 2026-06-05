#include <iostream>

using namespace std;

class queue_circular {
  char* data;
  int head;
  int tail;
  int count;
  int capacity;

public:
  queue_circular(int capacity) : data(new char[capacity]), head(0), tail(0), count(0), capacity(capacity) {}
  ~queue_circular() { delete[] data; }

  bool full() const { return count == capacity; }
  bool empty() const { return count == 0; }
  int size() const { return count; }

  int push(char c) {
    if (full()) { cout << "overflow: " << c << '\n'; return 0; }
    data[tail] = c;
    tail = (tail + 1) % capacity;
    count++;
    return 1;
  }

  char pop() {
    if (empty()) { cout << "underflow\n"; return 0; }
    char val = data[head];
    head = (head + 1) % capacity;
    count--;
    return val;
  }

  char front() const { return data[head]; }
  char at(int i) const { return data[(head + i) % capacity]; }

  void clear() { head = tail = count = 0; }

  void print() const {
    if (empty()) { cout << "(empty)\n"; return; }
    for (int i = 0; i < count; i++) cout << at(i) << ' ';
    cout << '\n';
  }
};

class queue_priority {
  struct Node {
    char c;
    int priority;
    Node* next;
  };

  Node* head;
  int count;

public:
  queue_priority() : head(nullptr), count(0) {}

  ~queue_priority() {
    while (head) {
      Node* next = head->next;
      delete head;
      head = next;
    }
  }

  bool empty() const { return count == 0; }
  int size() const { return count; }

  void push(char c, int priority) {
    Node* node = new Node{c, priority, nullptr};
    if (!head || priority < head->priority) {
      node->next = head;
      head = node;
    } else {
      Node* cur = head;
      while (cur->next && cur->next->priority <= priority)
	cur = cur->next;
      node->next = cur->next;
      cur->next = node;
    }
    count++;
  }

  char pop() {
    if (empty()) { cout << "underflow\n"; return 0; }
    char val = head->c;
    Node* old = head;
    head = head->next;
    delete old;
    count--;
    return val;
  }

  char front_char() const { return head->c; }
  int front_priority() const { return head->priority; }

  void clear() {
    while (head) {
      Node* next = head->next;
      delete head;
      head = next;
    }
    count = 0;
  }

  void print() const {
    for (Node* n = head; n; n = n->next)
      cout << n->c << '(' << n->priority << ')' << (n->next ? ' ' : '\n');
    if (empty()) cout << "(empty)\n";
  }
};
