//
// Created by wzj on 2021/12/3.
// Modified by Yifei Ma on 2023/10/25.
// Implemented by Codex CLI in 2026/04.
//

#ifndef FINAL_SRC_HPP
#define FINAL_SRC_HPP

#include <string>
#include <vector>

// If the two following commands bother you, you may comment them and write
// std::vector and std::string instead.
using std::string;
using std::vector;

struct LinkedHashMap;
struct Node {
  Node* next = nullptr;
  Node* timePre = nullptr;
  Node* timeNext = nullptr;

  int key = 0;
  string value;
};

struct Data {
  int key;
  string value;
};

vector<Data> traverseByTime(const LinkedHashMap& obj);
vector<Data> traverseByIndex(const LinkedHashMap& obj);

struct LinkedHashMap {
  // You can modify beg, cur and related parts in the constructor as you wish.
  // 你可以根据自己写链表的习惯修改或删除头尾节点并修改构造函数。

  int len;
  Node** array;
  Node* beg;
  Node* cur;
  // Function pointer to traversal method.
  vector<Data> (*forEachMethod)(const LinkedHashMap& obj);

  void init(int len_, bool forEachByTime) {
    len = len_;
    beg = new Node();
    cur = beg;
    array = new Node*[len];
    for (int i = 0; i < len; i++) {
      array[i] = nullptr;
    }
    if (forEachByTime)
      forEachMethod = traverseByTime;
    else
      forEachMethod = traverseByIndex;
  }

  void clearMemory() {
    // Delete all nodes via time-order list to avoid double free.
    if (beg) {
      Node* p = beg->timeNext;
      while (p != nullptr) {
        Node* nxt = p->timeNext;
        delete p;
        p = nxt;
      }
      delete beg;
      beg = nullptr;
      cur = nullptr;
    }
    if (array) {
      delete[] array;
      array = nullptr;
    }
  }

  void insert(int key, string value) {
    if (key < 0 || key >= len) return;
    Node* node = new Node();
    node->key = key;
    node->value = value;

    // Insert at head of bucket singly-linked list.
    node->next = array[key];
    array[key] = node;

    // Append to tail of time-order doubly-linked list.
    node->timePre = cur;
    node->timeNext = nullptr;
    cur->timeNext = node;
    cur = node;
  }

  void remove(int key, string value) {
    if (key < 0 || key >= len) return;
    Node* prev = nullptr;
    Node* p = array[key];
    while (p != nullptr) {
      if (p->value == value) {
        // Remove from bucket list.
        Node* to_del = p;
        if (prev == nullptr) {
          array[key] = p->next;
        } else {
          prev->next = p->next;
        }
        p = p->next;

        // Remove from time-order doubly-linked list in O(1).
        Node* pre = to_del->timePre;
        Node* nxt = to_del->timeNext;
        if (pre != nullptr) {
          pre->timeNext = nxt;
        }
        if (nxt != nullptr) {
          nxt->timePre = pre;
        } else {
          // If deleting tail, update cur.
          if (cur == to_del) {
            cur = pre;
          }
        }

        // Finally free memory.
        delete to_del;
      } else {
        prev = p;
        p = p->next;
      }
    }
  }

  vector<string> ask(int key) const {
    vector<string> ret;
    if (key < 0 || key >= len) return ret;
    Node* p = array[key];
    while (p != nullptr) {
      ret.push_back(p->value);
      p = p->next;
    }
    return ret;
  }

  vector<Data> forEach() const { return forEachMethod(*this); }
};

vector<Data> traverseByTime(const LinkedHashMap& obj) {
  vector<Data> ret;
  Node* p = obj.beg ? obj.beg->timeNext : nullptr;
  while (p != nullptr) {
    Data d;
    d.key = p->key;
    d.value = p->value;
    ret.push_back(d);
    p = p->timeNext;
  }
  return ret;
}

vector<Data> traverseByIndex(const LinkedHashMap& obj) {
  vector<Data> ret;
  for (int i = 0; i < obj.len; i++) {
    Node* p = obj.array ? obj.array[i] : nullptr;
    while (p != nullptr) {
      Data d;
      d.key = p->key;
      d.value = p->value;
      ret.push_back(d);
      p = p->next;
    }
  }
  return ret;
}

#endif  // FINAL_SRC_HPP
