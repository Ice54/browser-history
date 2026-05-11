#ifndef BROWSERWINDOW_H
#define BROWSERWINDOW_H

#include <QWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QListWidget>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QFormLayout>

#include "doublyLinkedList.h"

class BrowserWindow : public QWidget {
    Q_OBJECT
public:
    explicit BrowserWindow(QWidget *parent = nullptr);

private slots:
    void addWebsite();
    void goBack();
    void goForward();
    void updateDisplay();

private:
    QLineEdit    *urlEdit;
    QLineEdit    *titleEdit;
    QPushButton  *addBtn;
    QPushButton  *backBtn;
    QPushButton  *forwardBtn;
    QLabel       *currentPageLabel;
    QListWidget  *historyList;

    doublyLinkedList history;
    Node* current;
    int visitCount;
};
#endif