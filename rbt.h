#pragma once
#include "librares.h"

class RomanBaldinTree {
public:
    enum Color { RED = 1, BLACK = 0 };
    struct node {
        node();
        node(int key);
        int key;
        Color color;
        node *left;
        node *right;
        node *parent;
        int x, y;
        int size;
        int height;
    };

public:

    RomanBaldinTree();
    node* root() {
        return root_;
    }

    node* contains(int k);
    node* maximum(node *node);
    int size() {
        return size_;
    }
    int height() {
        return height_;
    }

    void leftRotate(node *x);
    void rightRotate(node *x);
    void insert(int key);
    void erase(int key);
    void clear();
    int find(node* vx, int x, int y, int scale);
    node* LIST = nullptr;

private:
    void absolutelyUpd(node*& vx);
    node* find(node *node, int key);
    void fixDelete(node *x);
    void RBSwap(node *u, node *v);
    void erase(node *node, int key);
    void fixInsert(node *k);
    void clear(node* vx);
    node *root_;
    int size_;
    int height_;


};
