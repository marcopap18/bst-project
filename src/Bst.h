#ifndef BST_H
#define BST_H

#include <iostream>
#include <memory>

class Bst {
private:
    struct Node {
        int value;
        std::unique_ptr<Node> left;
        std::unique_ptr<Node> right;

        Node(int v);
    };

    std::unique_ptr<Node> root;

    // helper
    void insert(std::unique_ptr<Node>& node, int x);
    bool find(Node* node, int x) const;
    bool erase(std::unique_ptr<Node>& node, int x);

    void inorder(Node* node) const;
    void preorder(Node* node) const;
    void postorder(Node* node) const;

    int height(Node* node) const;

    Node* min(Node* node);
    std::unique_ptr<Node> clone(const std::unique_ptr<Node>& node);

public:
    Bst();
    ~Bst() = default;

    // Rule of Five
    Bst(const Bst& other);
    Bst& operator=(const Bst& other);
    Bst(Bst&&) noexcept = default;
    Bst& operator=(Bst&&) noexcept = default;

    // API pubblica
    void insert(int x);
    bool find(int x) const;
    bool erase(int x);

    void inorder() const;
    void preorder() const;
    void postorder() const;

    int height() const;
};

#endif