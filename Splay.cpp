#include "Splay.h"

splay::node::node(): key(0), size(1), height(1), left(nullptr), right(nullptr), pr(nullptr) {}
splay::node::node(int key): key(key), size(1), height(1), left(nullptr), right(nullptr), pr(nullptr) {}
splay::splay(): root_(nullptr), size_(0), height_(0) {}

int splay::find(splay::node* vx, int x, int y, int sp) {
    if (vx == nullptr) return 1e10;
    if (x >= vx->x && x <= vx->x + sp * 2 && y >= vx->y && y <= vx->y + 2 * sp) {
        return vx->key;
    }
    return std::min(find(vx->left, x, y, sp), find(vx->right, x, y, sp));
}

int Size(splay::node* vx) {
    if (vx == nullptr) return 0;
    return vx->size;
}

int Hg(splay::node* vx) {
    if (vx == nullptr) return 0;
    return vx->height;
}

splay::node* pr(splay::node* vx) {
    if (vx == nullptr) return nullptr;
    return vx->pr;
}

splay::node* gr(splay::node* vx) {
    return pr(pr(vx));
}

void splay::upd(splay::node *vx) {
    if (vx == nullptr) return;
    vx->size = Size(vx->left) + 1 + Size(vx->right);
    vx->height = 1 + std::max(Hg(vx->left), Hg(vx->right));
};

void splay::l_rotate(splay::node *vx) {
    node *y = vx->right;
    vx->right = y->left;
    if (y->left != nullptr) {
        y->left->pr = vx;
    }
    y->pr = vx->pr;
    if (vx->pr == nullptr) {
        root_ = y;
    } else if (vx == vx->pr->left) {
        vx->pr->left = y;
    } else {
        vx->pr->right = y;
    }
    vx->right = y->left;
    y->left = vx;
    vx->pr = y;
    upd(vx->right);
    upd(vx->left);
    upd(vx);
}

void splay::r_rotate(splay::node *vx) {
    node *y = vx->left;
    vx->left = y->right;
    if (y->right != nullptr) {
        y->right->pr = vx;
    }
    y->pr = vx->pr;
    if (vx->pr == nullptr) {
        root_ = y;
    } else if (vx == vx->pr->right) {
        vx->pr->right = y;
    } else {
        vx->pr->left = y;
    }
    vx->left = y->right;
    y->right = vx;
    vx->pr = y;

    upd(vx->right);
    upd(vx->left);
    upd(vx);
}

void splay::spl(splay::node *vx) {
    while (pr(vx) != nullptr) {
        if (gr(vx) == nullptr) {
            if (vx == pr(vx)->left) {
                r_rotate(vx->pr);
            } else {
                l_rotate(vx->pr);
            }
        } else if (vx == vx->pr->left && vx->pr == vx->pr->pr->left) {
            r_rotate(vx->pr->pr);
            r_rotate(vx->pr);
        } else if (vx == vx->pr->right && vx->pr == vx->pr->pr->right) {
            l_rotate(vx->pr->pr);
            l_rotate(vx->pr);
        } else if (vx == vx->pr->right && vx->pr == vx->pr->pr->left) {
            l_rotate(vx->pr);
            r_rotate(vx->pr);
        } else {
            r_rotate(vx->pr);
            l_rotate(vx->pr);
        }
    }
}

void splay::insrt(int key) {
    splay::node *node = new splay::node(key);
    splay::node *y = nullptr;
    splay::node *x = root_;

    while (x != nullptr) {
        y = x;
        if (node->key < x->key) {
            x = x->left;
        } else {
            x = x->right;
        }
    }
    node->pr = y;
    if (y == nullptr) {
        root_ = node;
    } else if (node->key < y->key) {
        y->left = node;
    } else {
        y->right = node;
    }
    spl(node);
}

void splay::insert(int key) {

    insrt(key);
    absFixed(root_);

    size_ = root_->size;
    height_ = root_->height;

}

void splay::split(splay::node *&x, splay::node *&s, splay::node *&t) {
    spl(x);
    if (x->right) {
        t = x->right;
        t->pr = nullptr;
    } else {
        t = nullptr;
    }
    s = x;
    s->right = nullptr;
    x = nullptr;
}

splay::node *splay::join(splay::node *s, splay::node *t) {
        if (!s) {
            return t;
        }
        if (!t) {
            return s;
        }
        node* p = s;
        while (p->right != nullptr) p = p->right;
        splay::node *x = p;
        spl(x);
        x->right = t;
        t->pr = x;
        return x;
}
void splay::erase(node*&vx, int key) {
    splay::node *x = nullptr;
    splay::node *t, *s;
    while (vx != nullptr) {
        if (vx->key == key) {
            x = vx;
        }
        if (vx->key <= key) {
            vx = vx->right;
        } else {
            vx = vx->left;
        }
    }
    if (x == nullptr) {
        return;
    }
    split(x, s, t);
    if (s->left) {
        s->left->pr = nullptr;
    }
    root_ = join(s->left, t);
    delete s;
    s = nullptr;
}

void splay::erase(int key) {
    erase(root_, key);
    absFixed(root_);
    size_ = root_->size;
    height_ = root_->height;
}

void splay::absFixed(splay::node *x) {
    if (x == nullptr) return;
    absFixed(x->left);
    absFixed(x->right);
    upd(x);
}

void splay::clear(node* vx) {
    if (vx == nullptr) return;
    clear(vx->left);
    clear(vx->right);
    delete vx;
}

void splay::clear() {
    clear(root_);
    size_ = 0;
    height_ = 0;
    root_ = nullptr;
}
