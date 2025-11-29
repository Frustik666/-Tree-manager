#-------------------------------------------------
#
# Project created by QtCreator 2024-05-12T15:28:14
#
#-------------------------------------------------

QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = trees
TEMPLATE = app


SOURCES += main.cpp\
        mainwindow.cpp \
    AVL.cpp \
    Splay.cpp \
    treap.cpp \
    RBT.cpp

HEADERS  += mainwindow.h \
    AVL.h \
    Splay.h \
    treap.h \
    RBT.h

FORMS    += mainwindow.ui
