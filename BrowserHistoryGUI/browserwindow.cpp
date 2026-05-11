#include "browserwindow.h"
#include <QMessageBox>

BrowserWindow::BrowserWindow(QWidget *parent) : QWidget(parent), current(nullptr), visitCount(0) {
    setWindowTitle("Browser History Simulator");
    resize(600, 500);

    QGroupBox *addGroup = new QGroupBox("Add New Website");
    QFormLayout *form = new QFormLayout;
    urlEdit = new QLineEdit;
    titleEdit = new QLineEdit;
    addBtn = new QPushButton("Add & Go");
    form->addRow("URL:", urlEdit);
    form->addRow("Title:", titleEdit);
    form->addRow(addBtn);
    addGroup->setLayout(form);

    QGroupBox *navGroup = new QGroupBox("Navigation");
    QHBoxLayout *navLayout = new QHBoxLayout;
    backBtn = new QPushButton("\u2190 Back");
    forwardBtn = new QPushButton("Forward \u2192");
    currentPageLabel = new QLabel("No page loaded");
    currentPageLabel->setAlignment(Qt::AlignCenter);
    navLayout->addWidget(backBtn);
    navLayout->addWidget(currentPageLabel);
    navLayout->addWidget(forwardBtn);
    navGroup->setLayout(navLayout);

    QGroupBox *histGroup = new QGroupBox("History");
    QVBoxLayout *histLayout = new QVBoxLayout;
    historyList = new QListWidget;
    histLayout->addWidget(historyList);
    histGroup->setLayout(histLayout);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(addGroup);
    mainLayout->addWidget(navGroup);
    mainLayout->addWidget(histGroup);

    connect(addBtn, &QPushButton::clicked, this, &BrowserWindow::addWebsite);
    connect(backBtn, &QPushButton::clicked, this, &BrowserWindow::goBack);
    connect(forwardBtn, &QPushButton::clicked, this, &BrowserWindow::goForward);

    history.addWebSite("github.com", "GitHub", ++visitCount);
    history.addWebSite("stackoverflow.com", "StackOverflow", ++visitCount);
    history.addWebSite("linkedin.com", "LinkedIn", ++visitCount);
    current = history.head;
    while (current && current->next) current = current->next;
    updateDisplay();
}

void BrowserWindow::addWebsite() {
    QString url = urlEdit->text().trimmed();
    QString title = titleEdit->text().trimmed();
    if (url.isEmpty() || title.isEmpty()) {
        QMessageBox::warning(this, "Error", "Please fill both URL and title.");
        return;
    }
    history.addWebSite(url.toStdString(), title.toStdString(), ++visitCount);
    current = history.head;
    while (current->next) current = current->next;
    urlEdit->clear();
    titleEdit->clear();
    updateDisplay();
}

void BrowserWindow::goBack() {
    if (!current || !current->previous) {
        QMessageBox::information(this, "Navigation", "No previous page.");
        return;
    }
    current = current->previous;
    updateDisplay();
}

void BrowserWindow::goForward() {
    if (!current || !current->next) {
        QMessageBox::information(this, "Navigation", "No next page.");
        return;
    }
    current = current->next;
    updateDisplay();
}

void BrowserWindow::updateDisplay() {
    if (current) {
        currentPageLabel->setText(QString("Current: %1 (%2)").arg(QString::fromStdString(current->title), QString::fromStdString(current->url)));
    } else {
        currentPageLabel->setText("No page loaded");
    }
    historyList->clear();
    Node* temp = history.head;
    while (temp) {
        QString entry = QString("00:%1 - %2 (%3)").arg(temp->time).arg(QString::fromStdString(temp->title), QString::fromStdString(temp->url));
        QListWidgetItem *item = new QListWidgetItem(entry);
        if (temp == current) {
            item->setBackground(Qt::lightGray);
        }
        historyList->addItem(item);
        temp = temp->next;
    }
}