#include <iostream>
#include <string>
#include "doublyLinkedList.h"
using namespace std;

int main() {
    doublyLinkedList history;
    history.addWebSite("github.com", "GitHub", 1);
    history.addWebSite("stackoverflow.com", "StackOverflow", 2);
    history.addWebSite("linkedin.com", "LinkedIn", 3);

    cout << "Passive History:\n";
    history.displayHistoryPassive();

    cout << "\nActive History Navigation:\n";
    history.displayHistoryActive();

    return 0;
}