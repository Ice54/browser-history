#ifndef DOUBLYLINKEDLIST_H
#define DOUBLYLINKEDLIST_H
#include <string>

struct Node {
    Node* previous;
    std::string url;
    std::string title;
    int time;
    Node* next;
};

class doublyLinkedList {
public:
    Node* head;
    doublyLinkedList();
    ~doublyLinkedList();
    int addWebSite(std::string url, std::string title, int count);
    void displayHistoryActive();
    void displayHistoryPassive();
};
#endif