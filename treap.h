#pragma once
#include "librares.h"

class treap {
public:
    struct node {

        node();
        node(int data);

        int priority;
        int key;
        int size;
        int height;
        node *left;
        node *right;
        int x;
        int y;
    };

    treap();
    int size();
    int height();
    int find(node* vx, int x, int y, int scale);
    node* root();
    bool isExists(int data);
    void insert(int data);
    void erase(int data);
    void clear();

private:
    void clr(node* vx);
    node* merge (node *left, node *right);
    std::pair<node*, node*> split(node *vx, int k);
    node* root_;
    int size_;
    int height_;
};
