QT       += core gui widgets
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets
CONFIG += c++17
TARGET = BrowserHistoryGUI
TEMPLATE = app

SOURCES += \
    main.cpp \
    browserwindow.cpp \
    doublyLinkedList.cpp

HEADERS += \
    browserwindow.h \
    doublyLinkedList.h