#include <iostream>
#include "doublyLinkedList.h"
using namespace std;

doublyLinkedList::doublyLinkedList() : head(nullptr) {}
doublyLinkedList::~doublyLinkedList() {
    Node* current = head;
    while (current) {
        Node* temp = current;
        current = current->next;
        delete temp;
    }
}

int doublyLinkedList::addWebSite(std::string url, std::string title, int count) {
    Node* temp = new Node;
    temp->url = url;
    temp->title = title;
    temp->time = count;
    if (!head) {
        temp->previous = temp->next = nullptr;
        head = temp;
        return 1;
    }
    Node* current = head;
    while (current->next) current = current->next;
    temp->previous = current;
    current->next = temp;
    temp->next = nullptr;
    return 1;
}

void doublyLinkedList::displayHistoryPassive() {
    Node* current = head;
    int count = 1;
    while (current) {
        cout << count << ".\tURL: " << current->url << "\tTitle: " << current->title << "\tTime: 00:" << current->time << endl;
        current = current->next;
        count++;
    }
}