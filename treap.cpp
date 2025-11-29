#include "treap.h"

std::mt19937 rnd(time(nullptr));

treap::node::node() {
    priority = rnd() % (int)1e6;
    key = 0;
    size = 1;
    height = 1;
    left = nullptr;
    right = nullptr;
}

treap::node::node(int data) {
    priority = rnd() % (int)1e6;
    key = data;
    size = 1;
    height = 1;
    left = nullptr;
    right = nullptr;
}



treap::treap(): root_(nullptr), size_(0), height_(0) {};

treap::node *treap::root() {
    return root_;
}

int treap::size() {
    return size_;
}

int treap::height() {
    return height_;
}

int Size(treap::node* vx) {
    if (vx == nullptr) return 0;
    return vx->size;
}

int Hg(treap::node* vx) {
    if (vx == nullptr) return 0;
    return vx->height;
}

void upd(treap::node* vx) {
    if (vx == nullptr) return;
    vx->size = Size(vx->left) + Size(vx->right) + 1;
    vx->height = 1 + std::max(Hg(vx->left), Hg(vx->right));
}

treap::node* treap::merge (node *left, node *right) {
    if (left == nullptr || right == nullptr) {
        return left != nullptr ? left : right;
    }

    if (left->priority < right->priority) {
        left->right = merge(left->right, right);
        upd(left);
        return left;
    }
    right->left = merge( left, right->left);
    upd(right);
    return right;
}

std::pair<treap::node*, treap::node*> treap::split(node *vx, int k) {
    if (vx == nullptr) return {nullptr, nullptr};
    if (vx->key < k) {
        auto tmp = split(vx->right, k);
        vx->right = tmp.first;
        upd(vx);
        return {vx, tmp.second};
    }
    auto tmp = split(vx->left, k);
    vx->left = tmp.second;
    upd(vx);
    return {tmp.first, vx};
}

bool treap::isExists(int data) {
    node* vx = root_;
    while (vx != nullptr) {
        if (vx->key == data) return 1;
        if (vx->key < data) vx = vx->right;
        else vx = vx->left;
    }
    return false;
}

void treap::insert(int data) {
    if (root_ == nullptr) {
        root_ = new node(data);
        size_ = root_->size;
        height_ = root_->height;
        return;
    }

    if (isExists(data)) return;

    node* p = new node(data);
    auto tmp  = split(root_, data);
    root_ = merge(tmp.first, merge(p, tmp.second));
    size_ = root_->size;
    height_ = root_->height;
}

void treap::erase(int key) {
    if (!isExists(key)) return;
    node* p = root_, *q = nullptr;
    while (p->key != key) {
        q = p;
        if (p->key < key) {
            p = p->right;
        }
        if (p->key > key) {
            p = p->left;
        }
    }
    if (q == nullptr) {
        root_ = merge(p->left, p->right);
        delete p;
    } else if (q->left == p) {
        q->left = merge(p->left, p->right);
        delete p;
    } else {
        q->right = merge(p->left, p->right);
        delete p;
    }
    height_ = root_->height;
    size_ = root_->size;
}

void treap::clr(node* vx) {
    if (vx == nullptr) return;
    clr(vx->left);
    clr(vx->right);
    delete vx;
}

void treap::clear() {
    clr(root_);
    size_ = 0;
    height_ = 0;
    root_ = nullptr;
}


int treap::find(treap::node *vx, int x, int y, int scale) {
        if (vx == nullptr) return 1e9;
        if (x >= vx->x && x <= vx->x + scale * 2 && y >= vx->y && y <= vx->y + 2 * scale) {
            return vx->key;
        }
        return std::min(find(vx->left, x, y, scale), find(vx->right, x, y, scale));
}
