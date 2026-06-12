#include "Bst.h"

using namespace std;

// ===== NODE =====

Bst::Node::Node(int v)
        : value(v), left(nullptr), right(nullptr) {}

// ===== COSTRUTTORI =====

Bst::Bst() : root(nullptr) {}

Bst::Bst(const Bst& other) {
    root = clone(other.root);
}

Bst& Bst::operator=(const Bst& other) {
    if (this != &other)
        root = clone(other.root);
    return *this;
}

// ===== CLONE =====

unique_ptr<Bst::Node> Bst::clone(const unique_ptr<Node>& node) {
    if (!node) return nullptr;

    auto newNode = make_unique<Node>(node->value);
    newNode->left = clone(node->left);
    newNode->right = clone(node->right);
    return newNode;
}

// ===== INSERT =====

void Bst::insert(unique_ptr<Node>& node, int x) {
    if (!node) {
        node = make_unique<Node>(x);
        return;
    }

    if (x < node->value)
        insert(node->left, x);
    else if (x > node->value)
        insert(node->right, x);
}

void Bst::insert(int x) {
    insert(root, x);
}

// ===== FIND =====

bool Bst::find(Node* node, int x) const {
    if (!node) return false;
    if (node->value == x) return true;
    if (x < node->value) return find(node->left.get(), x);
    return find(node->right.get(), x);
}

bool Bst::find(int x) const {
    return find(root.get(), x);
}

// ===== ERASE =====

Bst::Node* Bst::min(Node* node) {
    while (node && node->left)
        node = node->left.get();
    return node;
}

bool Bst::erase(unique_ptr<Node>& node, int x) {
    if (!node) return false;

    if (x < node->value)
        return erase(node->left, x);

    if (x > node->value)
        return erase(node->right, x);

    // 0 figli
    if (!node->left && !node->right) {
        node.reset();
        return true;
    }

    // 1 figlio
    if (!node->left) {
        node = move(node->right);
        return true;
    }

    if (!node->right) {
        node = move(node->left);
        return true;
    }

    // 2 figli
    Node* succ = min(node->right.get());
    node->value = succ->value;
    return erase(node->right, succ->value);
}

bool Bst::erase(int x) {
    return erase(root, x);
}

// ===== PRINT =====

void Bst::inorder(Node* node) const {
    if (!node) return;
    inorder(node->left.get());
    cout << node->value << " ";
}

void Bst::inorder() const {
    inorder(root.get());
    cout << "\n";
}

void Bst::preorder(Node* node) const {
    if (!node) return;
    cout << node->value << " ";
    preorder(node->left.get());
    preorder(node->right.get());
}

void Bst::preorder() const {
    preorder(root.get());
    cout << "\n";
}

void Bst::postorder(Node* node) const {
    if (!node) return;
    postorder(node->left.get());
    postorder(node->right.get());
    cout << node->value << " ";
}

void Bst::postorder() const {
    postorder(root.get());
    cout << "\n";
}

// ===== HEIGHT =====

int Bst::height(Node* node) const {
    if (!node) return 0;
    return 1 + max(height(node->left.get()), height(node->right.get()));
}

int Bst::height() const {
    return height(root.get());
}