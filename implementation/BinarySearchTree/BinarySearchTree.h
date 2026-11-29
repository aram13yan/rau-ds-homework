#ifndef BINARYSEARCHTREE_H
#define BINARYSEARCHTREE_H

#include <algorithm>
#include <iostream>
#include <utility>

template <typename T>
class BinarySearchTree {
private:
    struct Node {
        T data;
        Node* left;
        Node* right;

        Node(const T& d) : data(d), left(nullptr), right(nullptr) {}
    };

    Node* _root;
    int _size;

    Node* insert_recursive(Node* node, const T& value) {
        if (node == nullptr) {
            Node* newNode = new Node(value);
            ++_size;
            return newNode;
        }

        if (value < node->data) {
            node->left = insert_recursive(node->left, value);
        } else if (node->data < value) {
            node->right = insert_recursive(node->right, value);
        }

        return node;
    }

    Node* remove_recursive(Node* node, const T& value) {
        if (node == nullptr) {
            return nullptr;
        }

        if (value < node->data) {
            node->left = remove_recursive(node->left, value);
            return node;
        }

        if (node->data < value) {
            node->right = remove_recursive(node->right, value);
            return node;
        }

        Node* replacement;

        if (node->left == nullptr) {
            replacement = node->right;
        } else if (node->right == nullptr) {
            replacement = node->left;
        } else {
            replacement = detach_min(node->right);
            replacement->left = node->left;
            replacement->right = node->right;
        }

        delete node;
        --_size;
        return replacement;
    }

    Node* find_recursive(Node* node, const T& value) const {
        if (node == nullptr) {
            return nullptr;
        }

        if (node->data == value) {
            return node;
        }

        if (node->data < value) {
            return find_recursive(node->right, value);
        } else {
            return find_recursive(node->left, value);
        }
    }

    void clear_recursive(Node* node) {
        if (node == nullptr) {
            return;
        }

        clear_recursive(node->left);
        clear_recursive(node->right);
        delete node;
    }

    int height_recursive(Node* node) const {
        if (node == nullptr) {
            return 0;
        }

        return 1 + std::max(height_recursive(node->left),
                            height_recursive(node->right));
    }

    Node* detach_min(Node*& node) {
        if (node->left != nullptr) {
            return detach_min(node->left);
        }

        Node* minNode = node;
        node = node->right;
        return minNode;
    }

    Node* copy_recursive(const Node* node) {
        if (node == nullptr) {
            return nullptr;
        }

        Node* copy = new Node(node->data);
        try {
            copy->left = copy_recursive(node->left);
            copy->right = copy_recursive(node->right);
        } catch (...) {
            clear_recursive(copy);
            throw;
        }

        return copy;
    }

    void print_value(const T& value, bool& first) const {
        if (!first) {
            std::cout << ' ';
        }
        std::cout << value;
        first = false;
    }

    void inorder_recursive(const Node* node, bool& first) const {
        if (node == nullptr) {
            return;
        }

        inorder_recursive(node->left, first);
        print_value(node->data, first);
        inorder_recursive(node->right, first);
    }

    void preorder_recursive(const Node* node, bool& first) const {
        if (node == nullptr) {
            return;
        }

        print_value(node->data, first);
        preorder_recursive(node->left, first);
        preorder_recursive(node->right, first);
    }

    void postorder_recursive(const Node* node, bool& first) const {
        if (node == nullptr) {
            return;
        }

        postorder_recursive(node->left, first);
        postorder_recursive(node->right, first);
        print_value(node->data, first);
    }

public:
    // 1. Конструктор по умолчанию
    BinarySearchTree() : _root(nullptr), _size(0) {}

    // 2. Деструктор
    ~BinarySearchTree() {
        clear();
    }

    // 3. Конструктор копирования
    BinarySearchTree(const BinarySearchTree& other)
        : _root(nullptr), _size(0) {
        _root = copy_recursive(other._root);
        _size = other._size;
    }

    // 4. Оператор присваивания
    BinarySearchTree& operator=(const BinarySearchTree& other) {
        if (this != &other) {
            BinarySearchTree copy(other);
            std::swap(_root, copy._root);
            std::swap(_size, copy._size);
        }

        return *this;
    }

    // 5. Вставить элемент
    void insert(const T& value) {
        _root = insert_recursive(_root, value);
    }

    // 6. Удалить элемент
    void remove(const T& value) {
        _root = remove_recursive(_root, value);
    }

    // 7. Найти элемент
    bool find(const T& value) const {
        return find_recursive(_root, value) != nullptr;
    }

    // 8. Симметричный обход
    void inorder() const {
        bool first = true;
        inorder_recursive(_root, first);
        std::cout << '\n';
    }

    // 9. Прямой обход
    void preorder() const {
        bool first = true;
        preorder_recursive(_root, first);
        std::cout << '\n';
    }

    // 10. Обратный обход
    void postorder() const {
        bool first = true;
        postorder_recursive(_root, first);
        std::cout << '\n';
    }

    // 11. Количество элементов
    int size() const {
        return _size;
    }

    // 12. Высота дерева
    int height() const {
        return height_recursive(_root);
    }

    // 13. Очистить дерево
    void clear() {
        clear_recursive(_root);
        _root = nullptr;
        _size = 0;
    }

    // 14. Проверить, пусто ли дерево
    bool is_empty() const {
        return _size == 0;
    }
};

#endif // BINARYSEARCHTREE_H
