#include "RBT.h"

void upd(RomanBaldinTree::node* vx) {
    vx->size = 1 + vx->left->size + vx->right->size;
    vx->height = 1 + std::max(vx->left->height, vx->right->height);
}

RomanBaldinTree::node::node(): size(0), height(0), left(nullptr), right(nullptr), parent(nullptr), key(0)  {}
RomanBaldinTree::node::node(int key): size(0), height(0), left(nullptr), right(nullptr), parent(nullptr), key(key)  {}

RomanBaldinTree::RomanBaldinTree() {
    LIST = new node;
    LIST->color = BLACK;
    LIST->left = nullptr;
    LIST->right = nullptr;
    root_ = LIST;
}

RomanBaldinTree::node* RomanBaldinTree::find(node *node, int key) {
    if (node == LIST) {
        return nullptr;
    }
    if (key == node->key) {
        return node;
    }
    if (key < node->key) {
        return find(node->left, key);
    }
    return find(node->right, key);
}

void RomanBaldinTree::fixDelete(node *x) {
    node *s;
    while (x != root_ && x->color == BLACK) {
        if (x == x->parent->left) {
            s = x->parent->right;
            if (s->color == RED) {
                s->color = BLACK;
                x->parent->color = RED;
                leftRotate(x->parent);
                s = x->parent->right;
            }

            if (s->left->color == BLACK && s->right->color == BLACK) {
                s->color = RED;
                x = x->parent;
            } else {
                if (s->right->color == BLACK) {
                    s->left->color = BLACK;
                    s->color = RED;
                    rightRotate(s);
                    s = x->parent->right;
                }

                s->color = x->parent->color;
                x->parent->color = BLACK;
                s->right->color = BLACK;
                leftRotate(x->parent);
                x = root_;
            }
        } else {
            s = x->parent->left;
            if (s->color == RED) {
                s->color = BLACK;
                x->parent->color = RED;
                rightRotate(x->parent);
                s = x->parent->left;
            }

            if (s->right->color == BLACK && s->left->color == BLACK) {
                s->color = RED;
                x = x->parent;
            } else {
                if (s->left->color == BLACK) {
                    s->right->color = BLACK;
                    s->color = RED;
                    leftRotate(s);
                    s = x->parent->left;
                }

                s->color = x->parent->color;
                x->parent->color = BLACK;
                s->left->color = BLACK;
                rightRotate(x->parent);
                x = root_;
            }
        }
    }
    x->color = BLACK;
}


void RomanBaldinTree::RBSwap(node *u, node *v) {
    if (u->parent == nullptr) {
        root_ = v;
    } else if (u == u->parent->left) {
        u->parent->left = v;
    } else {
        u->parent->right = v;
    }
    v->parent = u->parent;
}

RomanBaldinTree::node* RomanBaldinTree::contains(int k) {
    return find(this->root_, k);
}

RomanBaldinTree::node *RomanBaldinTree::maximum(RomanBaldinTree::node *node) {
    while (node->right != LIST) {
        node = node->right;
    }
    return node;
}

void RomanBaldinTree::erase(node *node, int key) {
    RomanBaldinTree::node* z = LIST;
    RomanBaldinTree::node* x, *y;
    while (node != LIST) {
        if (node->key == key) {
            z = node;
        }
        if (node->key <= key) {
            node = node->right;
        } else {
            node = node->left;
        }
    }
    if (z == LIST) {
        return;
    }
    y = z;
    int y_original_color = y->color; // renamed
    if (z->left == LIST) {
        x = z->right;
        RBSwap(z, z->right);
    } else if (z->right == LIST) {
        x = z->left;
        RBSwap(z, z->left);
    } else {
        y = maximum(z->left);
        y_original_color = y->color;
        x = y->left;
        if (y->parent == z) {
            x->parent = y;
        } else {
            RBSwap(y, y->left);
            y->left = z->left;
            y->left->parent = y;
        }

        RBSwap(z, y);
        y->right = z->right;
        y->right->parent = y;
        y->color = z->color;
    }
    delete z;
    z = nullptr;
    if (y_original_color == BLACK) {
        fixDelete(x);
    }
}

void RomanBaldinTree::fixInsert(node *k) {
    node* u;
    while (k->parent->color == RED) {
        if (k->parent == k->parent->parent->right) {
            u = k->parent->parent->left;
            if (u->color == RED) {
                u->color = BLACK;
                k->parent->color = BLACK;
                k->parent->parent->color = RED;
                k = k->parent->parent;
            } else {
                if (k == k->parent->left) {
                    k = k->parent;
                    rightRotate(k);
                }
                k->parent->color = BLACK;
                k->parent->parent->color = RED;
                leftRotate(k->parent->parent);
            }
        } else {
            u = k->parent->parent->right;
            if (u->color == RED) {
                u->color = BLACK;
                k->parent->color = BLACK;
                k->parent->parent->color = RED;
                k = k->parent->parent;
            } else {
                if (k == k->parent->right) {
                    k = k->parent;
                    leftRotate(k);
                }
                k->parent->color = BLACK;
                k->parent->parent->color = RED;
                rightRotate(k->parent->parent);
            }
        }
        if (k == root_) {
            break;
        }
    }
    root_->color = BLACK;
}


void RomanBaldinTree::leftRotate(node *x) {
    node * y = x->right;
    x->right = y->left;
    if (y->left != LIST) {
        y->left->parent = x;
    }
    y->parent = x->parent;
    if (x->parent == nullptr) {
        this->root_ = y;
    } else if (x == x->parent->left) {
        x->parent->left = y;
    } else {
        x->parent->right = y;
    }
    y->left = x;
    x->parent = y;
//    upd(x->left);
//    upd(x->right);
//    upd(x);
}

void RomanBaldinTree::rightRotate(node *x) {
    if (x == nullptr) return;
    node *y = x->left;
    x->left = y->right;
    if (y->right != LIST) {
        y->right->parent = x;
    }
    y->parent = x->parent;
    if (x->parent == nullptr) {
        root_ = y;
    } else if (x == x->parent->right) {
        x->parent->right = y;
    } else {
        x->parent->left = y;
    }
    y->right = x;
    x->parent = y;
//    upd(x->left);
//    upd(x->right);
//    upd(x);
}

void RomanBaldinTree::insert(int key) {
    if (this->contains(key)) return;
    node *nd = new node(key);
    nd->left = LIST;
    nd->right = LIST;
    nd->color = RED;

    node *y = nullptr;
    node *x = root_;

    while (x != LIST) {
        y = x;
        if (nd->key < x->key) {
            x = x->left;
        } else {
            x = x->right;
        }
    }

    nd->parent = y;
    if (y == nullptr) {
        root_ = nd;
    } else if (nd->key < y->key) {
        y->left = nd;
    } else {
        y->right = nd;
    }

    if (nd->parent == nullptr) {
        nd->color = BLACK;
        return;
    }

    if (nd->parent->parent == nullptr) {
        return;
    }

    fixInsert(nd);
    absolutelyUpd(root_);
    size_ = root_->size;
    height_ = root_->height;
}

void RomanBaldinTree::erase(int key) {
    erase(root_, key);
    absolutelyUpd(root_);
    size_ = root_->size;
    height_ = root_->height;
}

void RomanBaldinTree::absolutelyUpd(node*& vx) {
    if (vx == LIST) return;
    absolutelyUpd(vx->left);
    absolutelyUpd(vx->right);
    upd(vx);
}

int RomanBaldinTree::find(RomanBaldinTree::node* vx, int x, int y, int scale) {
    if (vx == nullptr) return 1e10;
    if (x >= vx->x && x <= vx->x + scale * 2 && y >= vx->y && y <= vx->y + 2 * scale) {
        return vx->key;
    }
    return std::min(find(vx->left, x, y, scale), find(vx->right, x, y, scale));
}

void RomanBaldinTree::clear(node* vx) {
    if (vx == nullptr) return;
    clear(vx->left);
    clear(vx->right);
    delete vx;
}

void RomanBaldinTree::clear() {
    clear(root_);
    root_ = nullptr;
    size_ = 0;
    height_ = 0;
}
