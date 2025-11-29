#include "AVL.h"

AVL::node::node(): key(0), size(1), height(1), left(nullptr), right(nullptr) {}
AVL::node::node(int key): key(key), size(1), height(1), left(nullptr), right(nullptr) {}

int AVL::find(AVL::node* vx, int x, int y, int sp) {
    if (vx == nullptr) return 1e10;
    if (x >= vx->x && x <= vx->x + sp * 2 && y >= vx->y && y <= vx->y + 2 * sp) {
        return vx->key;
    }
    return std::min(find(vx->left, x, y, sp), find(vx->right, x, y, sp));
}

AVL::AVL(): root_(nullptr), size_(0), height_(0) {}

int Hg(AVL::node* vx) {
    if (vx == nullptr) return 0;
    return vx->height;
}

int Size(AVL::node* vx) {
    if (vx == nullptr) return 0;
    return vx->size;
}

void AVL::upd(node* vx) {
    if (vx == nullptr) return;
    vx->size = 1 + Size(vx->left) + Size(vx->right);
    vx->height = 1 + std::max(Hg(vx->left), Hg(vx->right));
}

void AVL::l_rotate(AVL::node *&vx) {
    if (vx == nullptr) return;
    node* p = vx->right;
    vx->right = p->left;
    p->left = vx;
    vx = p;
    upd(vx->left);
    upd(vx->right);
    upd(vx);
}

void AVL::r_rotate(AVL::node *&vx) {
    if (vx == nullptr) return;
    node* p = vx->left;
    vx->left = p->right;
    p->right = vx;
    vx = p;
    upd(vx->left);
    upd(vx->right);
    upd(vx);
}

void AVL::l_bigRotate(AVL::node *&vx) {
    if (vx == nullptr) return;
    r_rotate(vx->right);
    l_rotate(vx);
    upd(vx);
}

void AVL::r_bigRotate(AVL::node *&vx) {
    if (vx == nullptr) return;
    l_rotate(vx->left);
    r_rotate(vx);
    upd(vx);
}

void AVL::balanced(node*& vx) {
    if (vx == nullptr) return;
    if (Hg(vx->left) + 1 < Hg(vx->right)) {
        if (Hg(vx->right->left) > Hg(vx->right->right)) l_bigRotate(vx);
        else l_rotate(vx);
    } else if (Hg(vx->right) + 1 < Hg(vx->left)) {
        if (Hg(vx->left->right) > Hg(vx->left->left)) r_bigRotate(vx);
        else r_rotate(vx);
    }
    upd(vx);
}

void AVL::insert(node *&vx, int key) {
    if (vx == nullptr) {
        vx = new node(key);
        return;
    }
    if (vx->key > key) {
        insert(vx->left, key);
        balanced(vx);
    } else if (vx->key < key) {
        insert(vx->right, key);
        balanced(vx);
    }
    upd(vx);
}

void AVL::insert(int key) {
    insert(root_, key);
    size_ = Size(root_);
    height_ = Hg(root_);
}

void AVL::in_order(AVL::node *vx) {
    if (vx == nullptr) return;
    in_order(vx->left);
    std::cout << vx->key << '\n';
    in_order(vx->right);
}

void AVL::out() {
    in_order(root_);
}

int AVL::del_left(AVL::node *&vx) {
    if (vx->left == nullptr) {
        int r = vx->key;
        node* q = vx;
        vx = vx->right;
        delete q;
        return r;
    }
    int r = del_left(vx->left);
    balanced(vx);
    return r;
}

void AVL::erase(AVL::node *&vx, int key) {
    if (vx == nullptr) return;
    if (key < vx->key) {
        erase(vx->left, key);
        balanced(vx);
        return;
    }
    if (key > vx->key) {
        erase(vx->right, key);
        balanced(vx);
        return;
    }

    if (vx->right == nullptr) {
        node* q = vx;
        vx = vx->left;
        delete q;
        return;
    }
    vx->key = del_left(vx->right);
    balanced(vx);
}

void AVL::erase(int key) {
    erase(root_, key);
    size_ = Size(root_);
    height_ = Hg(root_);
}

void AVL::clear(node* vx) {
    if (vx == nullptr) return;
    clear(vx->left);
    clear(vx->right);
    delete vx;
}

void AVL::clear() {
    clear(root_);
    root_ = nullptr;
    size_ = 0;
    height_ = 0;
}
