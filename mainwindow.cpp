#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "AVL.h"
#include "treap.h"
#include "Splay.h"

int now = 0;

AVL avl;
treap trp;
splay spl;
RomanBaldinTree RomanBaldinTree;
QGraphicsScene* avlS, *trpS, *splS, *RomanBaldinTreeS;
int scaleA = 25, scaleT = 25, scaleS = 25, scaleR = 25;
viem* vim;

//std::mt19937 rnd(time(nullptr));
viem::viem(QWidget *parent) : QGraphicsView(parent)
{

}

void viem::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        auto crd = mapToScene(event->pos());
        emit mousePressedSignal((int) crd.x(), (int) crd.y());
    }
    QGraphicsView::mousePressEvent(event);
}
 
MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
     ui->setupUi(this);

     vim = new viem;

     ui->verticalLayout->addWidget(vim);
     connect(vim, &viem::mousePressedSignal, this, &MainWindow::del);
     avlS = new QGraphicsScene();
     trpS = new QGraphicsScene();
     splS = new QGraphicsScene();
     RomanBaldinTreeS = new QGraphicsScene();
     vim->setScene(avlS);
     vim->setDragMode(QGraphicsView::ScrollHandDrag);
     vim->setCacheMode(QGraphicsView::CacheBackground);
     vim->setViewportUpdateMode(QGraphicsView::BoundingRectViewportUpdate);
     vim->setRenderHint(QPainter::Antialiasing);
     vim->setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
     vim->show();
}

void MainWindow::del(int x, int y) {
    if (now == 0) {
        int ans = avl.find(avl.root(), x, y, scaleA);
        if (ans == (long long)1e10) return;
        avl.erase(ans);
        avlS->clear();
        drawAVL(avl.root(), 0, 0, avl.height());
    }
    if (now == 1) {
        int ans = trp.find(trp.root(), x, y, scaleT);
        if (ans == (long long)1e9) return;
        trp.erase(ans);
        trpS->clear();
        drawTreap(trp.root(), 0, 0, trp.height());
    }
    if (now == 2) {
        int ans = spl.find(spl.root(), x, y, scaleS);
        if (ans == (long long)1e10) return;
        spl.erase(ans);
        splS->clear();

        drawSplay(spl.root(), 0, 0, spl.height());
    }
    if (now == 3) {
        int ans = RomanBaldinTree.find(RomanBaldinTree.root(), x, y, scaleR);
        if (ans == (int)1e10) return;
        RomanBaldinTree.erase(ans);
        RomanBaldinTreeS->clear();

        drawRomanBaldinTree(RomanBaldinTree.root(), 0, 0, RomanBaldinTree.height());
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}

int col (int n) {
    int ans = 0;
    n = std::abs(n);
    while (n != 0) n /= 10, ++ans;
    return ans;
}

void MainWindow::drawNode(int key, int x, int y, int rd, int preor = 1e10, bool is_red = true) {
    if (now == 0) {
        auto brush = QBrush(QColor(128, 128, 128));
        auto ellipse = new QGraphicsEllipseItem();
        ellipse->setRect(QRect(x, y, rd, rd));
        ellipse->setBrush(brush);
        avlS->addItem(ellipse); 
        brush.setColor(QColor(255, 254, 255));
        if (scaleA >= 6)  {
            auto num = new QGraphicsTextItem;
            num->setPlainText(QString::number(key));
            int n = col(key);
            num->setFont(QFont("Arial", int(0.56 * scaleA / std::sqrt(n))));
            num->setPos({x + rd / 4 - n * scaleA / 25, y + rd / 4 + n * scaleA / 25});
            avlS->addItem(num);
        }
    }
    if (now == 1) {
        auto brush = QBrush(QColor(128, 128, 128));
        auto ellipse = new QGraphicsEllipseItem();
        ellipse->setRect(QRect(x, y, rd, rd));
        ellipse->setBrush(brush);
        trpS->addItem(ellipse);
        brush.setColor(QColor(255, 254, 255));
        if (scaleT >= 6)  {
            auto num = new QGraphicsTextItem;
            num->setPlainText(QString::number(key));
            int n = col(key);
            num->setFont(QFont("Arial", int(0.56 * scaleT / std::sqrt(n))));
            num->setPos({x + rd / 4 - n * scaleT / 25, y + rd / 8 + n * scaleT / 25});
            trpS->addItem(num);
            num = new QGraphicsTextItem;
            num->setPlainText(QString::number(preor));
            num->setFont(QFont("Arial", int(0.56 * scaleT / std::sqrt(col(preor)))));
            num->setPos({x + rd * 2 / 8 - n * scaleT / 25, y + rd * 4 / 8 + n * scaleT / 25});
            trpS->addItem(num);
        }
    }
    if (now == 2) {
        auto brush = QBrush(QColor(128, 128, 128));
        auto ellipse = new QGraphicsEllipseItem();
        ellipse->setRect(QRect(x, y, rd, rd));
        ellipse->setBrush(brush);
        splS->addItem(ellipse);
        brush.setColor(QColor(255, 254, 255));
        if (scaleS >= 6)  {
            auto num = new QGraphicsTextItem;
            int n = col(key);
            num->setPlainText(QString::number(key));
            num->setFont(QFont("Arial", int(0.56 * scaleS / std::sqrt(n))));
            num->setPos({x + rd / 4 - n * scaleS / 25, y + rd / 4 + n * scaleS / 25});
            splS->addItem(num);
        }
    }
    if (now == 3) {
        if (!is_red) {
            auto brush = QBrush((QColor(128, 128, 128)));
            auto ellipse = new QGraphicsEllipseItem();
            ellipse->setRect(QRect(x, y, rd, rd));
            ellipse->setBrush(brush);
            RomanBaldinTreeS->addItem(ellipse);
        }
        else {
            auto brush = QBrush((QColor(255, 0, 0)));
            auto ellipse = new QGraphicsEllipseItem();
            ellipse->setRect(QRect(x, y, rd, rd));
            ellipse->setBrush(brush);
            RomanBaldinTreeS->addItem(ellipse);
        }
        auto brush = QBrush((QColor(128, 128, 128)));
        brush.setColor(QColor(255, 254, 255));
        if (scaleR >= 6)  {
            auto num = new QGraphicsTextItem;
            int n = col(key);
            num->setPlainText(QString::number(key));
            num->setFont(QFont("Arial", int(0.56 * scaleR / std::sqrt(n))));
            num->setPos({x + rd / 4 - n * scaleR / 25, y + rd / 4 + n * scaleR / 25});
            RomanBaldinTreeS->addItem(num);
        }
    }

}
int sz(AVL::node* vx) {
    if (vx == nullptr) return 0;
    return vx->size;
}

AVL::node *lf(AVL::node* vx) {
    if (vx == nullptr) return nullptr;
    return vx->left;
}
AVL::node *rf(AVL::node* vx) {
    if (vx == nullptr) return nullptr;
    return vx->right;
}


//void drawNode(int key, int x, int y, int rd, int pr = 1e10);

void MainWindow::drawAVL(AVL::node* vx, int x, int y, int h) {
    if (vx == nullptr) return;
    auto brush = QBrush(QColor(0, 0, 0));
    QPen pen = QPen();
    pen.setWidth(0.2 * scaleA);
    if (vx->left != nullptr) {
        auto line = new QGraphicsLineItem();
        line->setLine(x + scaleA, y + scaleA,
                      x + scaleA - scaleA * 2 * (sz(rf(vx->left)) + 1),
                      y + scaleA + scaleA * 3 * h);
        line->setPen(pen);
        avlS->addItem(line);
    }
    if (vx->right != nullptr) {
        auto line = new QGraphicsLineItem();
        line->setLine(x + scaleA, y + scaleA,
                      x + scaleA + scaleA * 2 * (sz(lf(vx->right)) + 1),
                      y + scaleA + scaleA * 3 * h);
        line->setPen(pen);
        avlS->addItem(line);

    }
    drawNode(vx->key, x, y, 2 * scaleA);
    vx->x = x;
    vx->y = y;
    drawAVL(vx->left, x - scaleA * 2 * (sz(rf(vx->left)) + 1), y + scaleA * 3 * h, h - 1);
    drawAVL(vx->right, x + scaleA * 2 * (sz(lf(vx->right))+ 1), y + scaleA * 3 * h, h - 1);
}

int sz(splay::node* vx) {
    if (vx == nullptr) return 0;
    return vx->size;
}
splay::node *lf(splay::node* vx) {
    if (vx == nullptr) return nullptr;
    return vx->left;
}
splay::node *rf(splay::node* vx) {
    if (vx == nullptr) return nullptr;
    return vx->right;
}

void MainWindow::drawSplay(splay::node* vx, int x, int y, int h) {
    if (vx == nullptr) return;
    auto brush = QBrush(QColor(0, 0, 0));
    QPen pen = QPen();
    pen.setWidth(0.2 * scaleS);
    if (vx->left != nullptr) {
        auto line = new QGraphicsLineItem();
        line->setLine(x + scaleS, y + scaleS,
                      x + scaleS - scaleS * 2 * (sz(rf(vx->left)) + 1),
                      y + scaleS + scaleS * 3 * std::min((int)log(sz(vx->left)) + 1, h));
        line->setPen(pen);
        splS->addItem(line);
    }
    if (vx->right != nullptr) {
        auto line = new QGraphicsLineItem();
        line->setLine(x + scaleS, y + scaleS,
                      x + scaleS + scaleS * 2 * (sz(lf(vx->right)) + 1),
                      y + scaleS + scaleS * 3 * std::min((int)log(sz(vx->right)) + 1, h));
        line->setPen(pen);
        splS->addItem(line);

    }
    drawNode(vx->key, x, y, 2 * scaleS);
    vx->x = x;
    vx->y = y;
    drawSplay(vx->left, x - scaleS * 2 * (sz(rf(vx->left)) + 1), y + scaleS * 3 * std::min((int)log(sz(vx->left)) + 1, h), h - 1);
    drawSplay(vx->right, x + scaleS * 2 * (sz(lf(vx->right))+ 1), y + scaleS * 3 * std::min((int)log(sz(vx->right)) + 1, h), h - 1);
}

int sz(treap::node* vx) {
    if (vx == nullptr) return 0;
    return vx->size;
}
treap::node *lf(treap::node* vx) {
    if (vx == nullptr) return nullptr;
    return vx->left;
}
treap::node *rf(treap::node* vx) {
    if (vx == nullptr) return nullptr;
    return vx->right;
}

void MainWindow::drawTreap(treap::node *vx, int x, int y, int h) {
    if (vx == nullptr) return;
    auto brush = QBrush(QColor(0, 0, 0));
    QPen pen = QPen();
    pen.setWidth(0.2 * scaleT);
    if (vx->left != nullptr) {
        auto line = new QGraphicsLineItem();
        line->setLine(x + scaleT, y + scaleT,
                      x + scaleT - scaleT * 2 * (sz(rf(vx->left)) + 1),
                      y + scaleT + scaleT * 3 * std::min((int)log(sz(vx->left)) + 1, h));
        line->setPen(pen);
        trpS->addItem(line);
    }
    if (vx->right != nullptr) {
        auto line = new QGraphicsLineItem();
        line->setLine(x + scaleT, y + scaleT,
                      x + scaleT + scaleT * 2 * (sz(lf(vx->right)) + 1),
                      y + scaleT + scaleT * 3 * std::min((int)log(sz(vx->right)) + 1, h));
        line->setPen(pen);
        trpS->addItem(line);

    }
    drawNode(vx->key, x, y, 2 * scaleT, vx->priority);
    vx->x = x;
    vx->y = y;
    drawTreap(vx->left, x - scaleT * 2 * (sz(rf(vx->left)) + 1), y + scaleT * 3 * std::min((int)log(sz(vx->left)) + 1, h), h - 1);
    drawTreap(vx->right, x + scaleT * 2 * (sz(lf(vx->right))+ 1), y + scaleT * 3 * std::min((int)log(sz(vx->right)) + 1, h), h - 1);
}

int sz(RomanBaldinTree::node* vx) {
    if (vx == nullptr) return 0;
    return vx->size;
}
RomanBaldinTree::node *lf(RomanBaldinTree::node* vx) {
    if (vx == nullptr) return nullptr;
    return vx->left;
}
RomanBaldinTree::node *rf(RomanBaldinTree::node* vx) {
    if (vx == nullptr) return nullptr;
    return vx->right;
}

void MainWindow::drawRomanBaldinTree(RomanBaldinTree::node *vx, int x, int y, int h) {
    if (vx == RomanBaldinTree.LIST) return;
    auto brush = QBrush(QColor(0, 0, 0));
    QPen pen = QPen();
    pen.setWidth(0.2 * scaleR);
    if (vx->left != RomanBaldinTree.LIST) {
        auto line = new QGraphicsLineItem();
        line->setLine(x + scaleR, y + scaleR,
                      x + scaleR - scaleR * 2 * (sz(rf(vx->left)) + 1),
                      y + scaleR + scaleR * 3 * h);
        line->setPen(pen);
        RomanBaldinTreeS->addItem(line);
    }
    if (vx->right != RomanBaldinTree.LIST) {
        auto line = new QGraphicsLineItem();
        line->setLine(x + scaleR, y + scaleR,
                      x + scaleR + scaleR * 2 * (sz(lf(vx->right)) + 1),
                      y + scaleR + scaleR * 3 * h);
        line->setPen(pen);
        RomanBaldinTreeS->addItem(line);
    }
    drawNode(vx->key, x, y, 2 * scaleR, 1, vx->color);
    vx->x = x;
    vx->y = y;
    drawRomanBaldinTree(vx->left, x - scaleR * 2 * (sz(rf(vx->left)) + 1), y + scaleR * 3 * h, h - 1);
    drawRomanBaldinTree(vx->right, x + scaleR * 2 * (sz(lf(vx->right))+ 1), y + scaleR * 3 * h, h - 1);

}

void MainWindow::mousePressEvent(QMouseEvent *event) {
    if (false) {
        avlS->clear();
    } else {
        //avlS->setBackgroundBrush({QColor(128, 128, 128)});
        QMimeData *data = new QMimeData;
        QDrag *drag = new QDrag(avlS);
        drag->setMimeData(data);
        drag->exec();
    }
}

void MainWindow::on_pushButton_5_clicked()
{
    bool ok;
        int num = QInputDialog::getText(this,
                                 QString::fromUtf8(""),
                                 QString::fromUtf8("Чиселко:"),
                                 QLineEdit::Normal,
                                 QDir::home().dirName(), &ok).split(" ")[0].toInt();
    if(now == 0) {
        avlS->clear();
        avl.insert(num);
        drawAVL(avl.root(), 0, 0, avl.height());
    }
    if (now == 1) {
        trpS->clear();
        trp.insert(num);
        drawTreap(trp.root(), 0, 0, trp.height());
    }
    if (now == 2) {
        splS->clear();
        spl.insert(num);
        drawSplay(spl.root(), 0, 0, spl.height());
    }
    if (now == 3) {
        RomanBaldinTreeS->clear();
        RomanBaldinTree.insert(num);
        drawRomanBaldinTree(RomanBaldinTree.root(), 0, 0, RomanBaldinTree.height());
    }


}

void MainWindow::on_pushButton_6_clicked()
{
    bool ok;
    int num = QInputDialog::getText(this,
                                 QString::fromUtf8(""),
                                 QString::fromUtf8("Чиселко:"),
                                 QLineEdit::Normal,
                                 QDir::home().dirName(), &ok).split(" ")[0].toInt();
    std::mt19937 gg(time(nullptr));
    if(now == 0) {
        avlS->clear();
        for (int i = 0; i < num; ++i) {
            avl.insert(gg() % 10000);
        }
        drawAVL(avl.root(), 0, 0, avl.height());
    }
    if(now == 1) {
        trpS->clear();
        for (int i = 0; i < num; ++i) {
            trp.insert(gg() % 10000);
        }
        drawTreap(trp.root(), 0, 0, trp.height());
    }
    if(now == 2) {
        splS->clear();
        for (int i = 0; i < num; ++i) {
            spl.insert(gg() % 10000);
        }
        drawSplay(spl.root(), 0, 0, spl.height());
    }
    if (now == 3) {
        RomanBaldinTreeS->clear();
        for (int i = 0; i < num; ++i) {
            RomanBaldinTree.insert(gg() % 10000);
        }
        drawRomanBaldinTree(RomanBaldinTree.root(), 0, 0, RomanBaldinTree.height());
    }

}

void MainWindow::on_pushButton_7_clicked()
{
    if (now == 0) {
        scaleA = std::min(scaleA + 2, 50);
        avlS->clear();
        drawAVL(avl.root(), 0, 0, avl.height());
    }
    if (now == 1) {
        scaleT = std::min(scaleT + 2, 50);
        trpS->clear();
        drawTreap(trp.root(), 0, 0, trp.height());
    }
    if (now == 2) {
        scaleS = std::min(scaleS + 2, 50);
        splS->clear();
        drawSplay(spl.root(), 0, 0, spl.height());
    }
    if (now == 3) {
        scaleR = std::min(scaleR + 2, 50);
        RomanBaldinTreeS->clear();
        drawRomanBaldinTree(RomanBaldinTree.root(), 0, 0, RomanBaldinTree.height());
    }
}

void MainWindow::on_pushButton_8_clicked()
{
    if (now == 0) {
        scaleA = std::max(scaleA - 2, 1);
        avlS->clear();
        drawAVL(avl.root(), 0, 0, avl.height());
    }
    if (now == 1) {
        scaleT = std::max(scaleT - 2, 1);
        trpS->clear();
        drawTreap(trp.root(), 0, 0, trp.height());
    }
    if (now == 2) {
        scaleS = std::max(scaleS - 2, 1);
        splS->clear();
        drawSplay(spl.root(), 0, 0, spl.height());
    }
    if (now == 3) {
        scaleR = std::max(scaleR - 2, 1);
        RomanBaldinTreeS->clear();
        drawRomanBaldinTree(RomanBaldinTree.root(), 0, 0, RomanBaldinTree.height());
    }
}

void MainWindow::on_pushButton_4_clicked()
{
    now = 0;
    vim->setScene(avlS);
}

void MainWindow::on_pushButton_3_clicked()
{
    now = 1;
    vim->setScene(trpS);
}

void MainWindow::on_pushButton_clicked()
{
    now = 2;
    vim->setScene(splS);
}

void MainWindow::on_pushButton_2_clicked()
{
    now = 3;
    vim->setScene(RomanBaldinTreeS);
}

void MainWindow::on_pushButton_9_clicked()
{
    if (now == 0) {
        avl.clear();
        avlS->clear();
    }
    if (now == 1) {
        trp.clear();
        trpS->clear();;
    }
    if (now == 2) {
        spl.clear();
        splS->clear();
    }
    if (now == 3) {
        RomanBaldinTree.clear();
        RomanBaldinTreeS->clear();
    }
}
