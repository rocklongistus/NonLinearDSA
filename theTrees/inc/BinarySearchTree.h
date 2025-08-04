#ifndef BINARY_SEARCH_TREE_H
#define BINARY_SEARCH_TREE_H

#include "BinaryTree.h"
#include <algorithm>
#include <limits>
#include <optional>
#include <ostream>
#include <stdexcept>

template<typename T> class BinarySearchTree : public BinaryTree<T>{
public:
    static void demoBST();
    void insertNode(T value);
    bool findNode(T value);
    void findMin() { std::cout << "Min of Tree : " << findMin(this->root) << std::endl; }
    void validate() {
        if(validate(this->root, std::numeric_limits<T>::min(), std::numeric_limits<T>::max())) {
            std::cout << "Tree is BST" << std::endl;
        } else std::cout << "Tree is not BST" << std::endl;
    }
    void deleteNode(T value) {
        this->root = deleteNode(this->root, value);
    }
private:
    TreeNode<T>* deleteNode(TreeNode<T> *root, T value);
    TreeNode<T>* findMinNode(TreeNode<T> *root);
    T findMin(TreeNode<T> *root);
    bool validate(TreeNode<T> *root, T min, T max);
};

template<typename T> bool BinarySearchTree<T>::validate(TreeNode<T> *root, T min, T max) {
    if(root == nullptr) return true;
    if(root->value < min || root->value > max) return false;
    return validate(root->left, min, root->value - 1) && validate(root->right, root->value + 1, max);
}

template<typename T> T BinarySearchTree<T>::findMin(TreeNode<T> *root) {
    if(root == nullptr) throw std::runtime_error("Tree is empty");
    TreeNode<T> *current = root;
    while(current->left != nullptr){
        current = current->left;
    } return current->value;
}

template<typename T> void BinarySearchTree<T>::insertNode(T value) {
    TreeNode<T> *newNode = new TreeNode<T>(value);

    if (this->root == nullptr) {
        this->root = newNode;
        return;
    }

    TreeNode<T> *current = this->root;
    while (current != nullptr) {
        if (value < current->value) {
        if (current->left == nullptr) {
            current->left = newNode;
            break;
        }
        current = current->left;
        } else {
        if (current->right == nullptr) {
            current->right = newNode;
            break;
        }
        current = current->right;
        }
    }
}

template<typename T> bool BinarySearchTree<T>::findNode(T value) {
    TreeNode<T> *current = this.root;
    while (current != nullptr) {
        if (value < current->value) {
            current = current->left;
        } else if (value > current->value) {
            current = current->right;
        } else return true;
    } return false;
}

template<typename T>
TreeNode<T>* BinarySearchTree<T>::deleteNode(TreeNode<T> *root, T value) {
    if (root == nullptr) {
        return root; // Value not found
    }

    if (value < root->value) {
        // Recur to the left subtree
        root->left = deleteNode(root->left, value);
    } else if (value > root->value) {
        // Recur to the right subtree
        root->right = deleteNode(root->right, value);
    } else {
        // Node to be deleted found
        if (root->left == nullptr) {
            // Case 1: Node with only right child or no child
            TreeNode<T> *temp = root->right;
            delete root;
            return temp;
        } else if (root->right == nullptr) {
            // Case 2: Node with only left child
            TreeNode<T> *temp = root->left;
            delete root;
            return temp;
        }

        // Case 3: Node with two children
        TreeNode<T> *temp = findMinNode(root->right); // Find in-order successor
        root->value = temp->value;                   // Copy successor's value to this node
        root->right = deleteNode(root->right, temp->value); // Delete successor
    }
    return root;
}

template<typename T>
TreeNode<T>* BinarySearchTree<T>::findMinNode(TreeNode<T> *root) {
    while (root->left != nullptr) {
        root = root->left;
    }
    return root;
}

template<typename T> void BinarySearchTree<T>::demoBST() {
    BinarySearchTree<int> *tree = new BinarySearchTree<int>();

    BinarySearchTree<int> *treeNew = new BinarySearchTree<int>();

    tree->heightOfTree();

    tree->insertNode(10);
    tree->insertNode(20);
    tree->insertNode(2);
    tree->insertNode(45);
    tree->insertNode(12);
    tree->insertNode(46);

    treeNew->insertNode(10);
    treeNew->insertNode(20);
    treeNew->insertNode(2);
    treeNew->insertNode(45);
    treeNew->insertNode(12);
    treeNew->insertNode(46);

    tree->inOrderTraversal();
    tree->preOrderTraversal();
    tree->postOrderTraversal();

    tree->heightOfTree();
    tree->findMin();

    tree->checkEquality(treeNew);

    tree->validate();

    tree->findAtDistance(3);

    tree->levelOrderTraversal();

    BinarySearchTree<int> *bst = new BinarySearchTree<int>();

    bst->insertNode(50);
    bst->insertNode(30);
    bst->insertNode(70);
    bst->insertNode(20);
    bst->insertNode(40);
    bst->insertNode(60);
    bst->insertNode(80);

    std::cout << "Before Deletion:" << std::endl;
    bst->inOrderTraversal();

    bst->deleteNode(70); // Deleting a node with two children
    std::cout << "After Deletion:" << std::endl;
    bst->inOrderTraversal();
}

#endif
