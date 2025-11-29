#pragma once
#include "librares.h"


class AVL {
public:

    struct node {
        node();
        node(int key);

        int key;
        int size;
        int height;
        int x;
        int y;
        node *left;
        node * right;
    };

    node* root() {
        return root_;
    }

    AVL();

    int size() {
        return size_;
    }

    int height()  {
        return height_;
    }
    int find(node* vx, int x, int y, int sp);
    void insert(int key);
    void out();
    void erase(int key);
    void clear();

private:
    void upd(node* vx);
    void in_order(node* vx);
    void l_rotate(node*& vx);
    void l_bigRotate(node*& vx);
    void r_rotate(node*& vx);
    void r_bigRotate(node*& vx);
    void balanced(node*& vx);
    void insert(node*& vx, int key);
    int del_left(node*& vx);
    void erase(node*& vx, int key);
    void clear(node* vx);

    node* root_;
    int size_;
    int height_;
};
