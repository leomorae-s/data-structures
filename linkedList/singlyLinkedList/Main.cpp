#include <iostream>

template <typename T>

struct Node {

  T data;
  Node *next;
};

template <typename T> class LinkedList {

  Node<T> *head = nullptr;
  Node<T> *tail = nullptr;
  int size = 0;

public:
  void insertFirst(T data) {
    if (tail == nullptr) {
      auto* temp = new Node<T>;
      temp->data = data;
      temp->next = nullptr;
      head = temp;
      tail = head;
      size++;
      return;
    }

    auto* temp = head;
    head = new Node<T>;
    head->data = data;
    head->next = temp;
    size++;
  }

  void iterate() {

    Node<T>* walkNode = head;

    while (walkNode != nullptr) {
      std::cout << walkNode->data << std::endl;

      walkNode = walkNode->next;
    }
  }


  bool equals(const LinkedList<T>& list) {

    if (list.size != size) return false;

    Node<T>* n1 = head;
    Node<T>* n2 = list.head;

    while (n1 != nullptr && n2 != nullptr) {
      if ( n1->data != n2->data ) return false;

      n1 = n1->next;
      n2 = n2->next;
    }
    return true;
  };

  LinkedList<T> clone() {
    LinkedList<T> newList;

    Node<T>* walkNode = head;

    while (walkNode != nullptr) {
      newList.insertLast(walkNode->data);
      walkNode = walkNode->next;
    }

    return newList;

  }

  void deleteFirst() {
    if (head == nullptr) return;
    if (head == tail) {
      delete head;
      head = nullptr;
      tail = nullptr;
      size--;
      return;
    }

    auto* temp = head;
    head = head->next;
    delete temp;
    size--;
  }

  void deleteLast() {
    if (tail == nullptr) return;

    if (head->next == tail) {
      delete tail;
      head->next = nullptr;
      tail = head;
      return;
    }

    Node<T>* walkNode = head;

    while (walkNode->next != tail) {
      walkNode = walkNode->next;
    }
    delete tail;
    walkNode->next = nullptr;
    tail = walkNode;
  }

  void insertLast(T data) {
    if (tail == nullptr) {
      tail = new Node<T>;
      tail->data = data;
      tail->next = nullptr;
      head = tail;
      size++;
      return;
    }

    Node<T>* temp = tail;
    tail = new Node<T>;
    tail->data = data;
    tail->next = nullptr;
    temp->next = tail;
    size++;

  }

  ~LinkedList() {
    while (head != nullptr) {
      auto*  temp = head;
      head = head->next;
      delete temp;
    }
  }
};


int main() {
  LinkedList<int> list;
  list.insertFirst(10);
  list.insertLast(30);
  list.insertLast(50);
  list.deleteLast();

  LinkedList<int> list2 = list.clone();


  //std::cout << list.getFirst() << std::endl;
  //std::cout << list.getSecond() << std::endl;
  list.iterate();

  //std::cout << list.equals(list2) << std::endl;

}
