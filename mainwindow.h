#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsEllipseItem>
#include <QPen>
#include <QBrush>
#include <QColor>
#include <QDialog>
#include <QtGui>
#include <QInputDialog>
#include <QImage>
#include <QAbstractAnimation>
#include <QAnimationGroup>
#include <QString>
#include <QErrorMessage>
#include <QAbstractItemView>
#include <QPropertyAnimation>
#include <QTimer>
#include <QPoint>
#include <QFont>
#include <random>
#include <ctime>
#include "AVL.h"
#include "Splay.h"
#include "treap.h"
#include "RBT.h"

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = 0);
    void drawNode(int key, int x, int y, int rd, int preor, bool is_red);
    void drawAVL(AVL::node* vx, int x, int y, int h);
    void drawSplay(splay::node* vx, int x, int y, int h);
    void drawTreap(treap::node* vx, int x, int y, int h);
    void drawRomanBaldinTree(RomanBaldinTree::node* vx, int x, int y, int h);
    void mousePressEvent(QMouseEvent *event);
    ~MainWindow();

private slots:
    void on_pushButton_5_clicked();

    void on_pushButton_6_clicked();

    void on_pushButton_7_clicked();

    void on_pushButton_8_clicked();

    void del(int, int);

    void on_pushButton_4_clicked();

    void on_pushButton_3_clicked();

    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

    void on_pushButton_9_clicked();

private:
    Ui::MainWindow *ui;
};

class viem : public QGraphicsView {
    Q_OBJECT

public:
    viem(QWidget *parent = nullptr);

    void mousePressEvent(QMouseEvent *event) override;

signals:
    void mousePressedSignal(int x, int y);

private:
    int x = 0;
    int y = 0;
};

#endif // MAINWINDOW_H
