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

void doublyLinkedList::displayHistoryActive() {
    int choice = 0, count = 0;
    Node* current = head;
    while (choice != 4) {
        cout << "\n1. Add Web Site\n2. Move Forward\n3. Move Backward\n4. Exit\nChoice: ";
        cin >> choice;
        if (choice == 1) {
            string url, title;
            cout << "Enter URL: "; cin >> url;
            cout << "Enter Title: "; cin >> title;
            addWebSite(url, title, ++count);
            if (!current) current = head;
            Node* temp = head;
            while (temp->next) temp = temp->next;
            current = temp;
            cout << "Current Page: " << current->title << " (" << current->url << ")\n";
        }
        else if (choice == 2) {
            if (current && current->next) {
                current = current->next;
                cout << "Current Page: " << current->title << " (" << current->url << ")\n";
            }
            else cout << "No page ahead.\n";
        }
        else if (choice == 3) {
            if (current && current->previous) {
                current = current->previous;
                cout << "Current Page: " << current->title << " (" << current->url << ")\n";
            }
            else cout << "No page behind.\n";
        }
    }
}