
#include <iostream>
#include <ostream>

template<typename T>
struct Node {
    T data;
    Node* next;
    Node* prev;
};


template<typename T>
class DoubleLinkedList {
    Node<T> * head = nullptr;
    Node<T>* tail = nullptr;
    int size = 0;


public:
    void insertFirst(T data) {

        if (head == nullptr) {
            auto* node = new Node<T>;
            node->data = data;
            node->next = nullptr;
            node->prev = nullptr;
            head = node;
            tail = head;
            size++;
            return;
        }


        auto* temp = head;
        head = new Node<T>;
        head->data = data;
        head->next = temp;
        temp->prev = head;
        head->prev = nullptr;
        size++;
    }

    void deleteFirst() {
        if (head == nullptr) return;

        auto* temp = head;

        head = temp->next;
        delete temp;
        if (head == nullptr) tail = nullptr;
        size--;
    }

    Node<T>* getFirst() {
        return head;
    }
    Node<T>* getLast() {
        return tail;
    }

    void insertLast(T data) {

        if (tail == nullptr) {insertFirst(data); return;}


        auto* temp = tail;
        tail = new Node<T>;
        tail->data = data;
        tail->prev = temp;
        tail->next = nullptr;
        temp->next = tail;
        size++;

    }

    DoubleLinkedList<T>* reverse() {

        auto* walkNode = tail;
        auto* newList = new DoubleLinkedList<T>;

        while (walkNode != nullptr) {
            newList->insertLast(walkNode->data);
            walkNode = walkNode->prev;
        }

        return newList;


    }

    void toString() {

        Node<T>* walkNode = head;

        while (walkNode != nullptr) {
            std::cout << walkNode->data << std::endl;
            walkNode = walkNode->next;
        }
    }

    ~DoubleLinkedList() {
        while (head != nullptr) {
            Node<T>* temp = head;
            head = head->next;
            delete temp;
        }
        tail = nullptr;
        size = 0;
    }

};


int main () {

    DoubleLinkedList<int> list;

    list.insertLast(6);
    list.insertFirst(5);
    list.insertFirst(4);
    list.insertFirst(3);
    list.insertFirst(2);
    list.insertFirst(1);

    DoubleLinkedList<int> *list2 = list.reverse();


    list2->toString();

    delete list2;

}