#pragma once
#include "librares.h"

class splay {
public:
    struct node {
        node();
        explicit node(int key);

        int key;
        int size;
        int height;
        int x;
        int y;
        node *left;
        node *right;
        node *pr;
    };

    splay();
    void insert(int key);
    void erase(int key);
    node* root() {
        return root_;
    }

    int size() {
        return size_;
    }
    int height() {
        return height_;
    }

    void absFixed(node* x);
    int find(node* vx, int x, int y, int sp);
    void clear();


private:
    void upd(node* vx);
    void spl(node* vx);
    void l_rotate(node* vx);
    void r_rotate(node* vx);
    void insrt(int key);
    node *join(node *s, node *t);
    void split(splay::node *&x, splay::node *&s, splay::node *&t);
    void erase(node*& vx, int key);
    void clear(node* vx);

    node* root_;
    int size_;
    int height_;
};
