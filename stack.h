#include <iostream>

using namespace std;

class stack_array {
  char* data;
  int top;
  int capacity;

public:
  stack_array(int capacity = 16) : data(new char[capacity]), top(0), capacity(capacity) {}
  ~stack_array() { delete[] data; }

  int push(char c) {
    if (top == capacity) { cout << "overflow: " << c << '\n'; return 0; }
    data[top++] = c;
    return 1;
  }

  char pop() { return data[--top]; }
  char peek() { return data[top - 1]; }

  bool empty() const { return top == 0; }
  int size() const { return top; }
  bool full() const { return top == capacity; }

  void print() const {
    for (int i = top - 1; i >= 0; i--) cout << data[i] << ' ';
    cout << '\n';
  }
};

class stack_link {
  struct Node {
    char val;
    Node* next;
  };

  Node* head;
  int count;

public:
  stack_link() : head(nullptr), count(0) {}

  ~stack_link() {
    while (head) {
      Node* next = head->next;
      delete head;
      head = next;
    }
  }

  void push(char c) {
    head = new Node{c, head};
    count++;
  }

  char pop() {
    char val = head->val;
    Node* old = head;
    head = head->next;
    delete old;
    count--;
    return val;
  }

  char peek() const { return head->val; }

  bool empty() const { return count == 0; }
  int size() const { return count; }

  void print() const {
    for (Node* n = head; n; n = n->next) cout << n->val << ' ';
    cout << '\n';
  }
};
