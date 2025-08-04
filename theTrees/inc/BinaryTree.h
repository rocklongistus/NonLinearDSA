#ifndef BINARYTREE_H
#define BINARYTREE_H

#include "TreeNode.h"
#include <iostream>

template <typename T> class BinaryTree {
protected:
    TreeNode<T> *root{ nullptr };
public:
    void heightOfTree() { std::cout << "Height of Tree : " << heightOfTree(this->root) << std::endl; }
    void preOrderTraversal() {
        std::cout << "preOrder: " << std::endl;
        preOrderTraversal(this->root);
    }
    void inOrderTraversal() {
        std::cout << "inOrder: " << std::endl;
        inOrderTraversal(this->root);
    }
    void postOrderTraversal() {
        std::cout << "postOrder" << std::endl;
        postOrderTraversal(this->root);
    }
    void findAtDistance(int distance) {
        findAtDistance(this->root, distance);
        std::cout << std::endl;
    }
    void levelOrderTraversal() {
        std::cout << "LevelOrder: " << std::endl;
        for(int i = 0; i <= heightOfTree(this->root); i++) {
            findAtDistance(i);
        }
    }
    void checkEquality(BinaryTree<T> *otherTree) {
        if(otherTree == nullptr){
            std::cout << "Empty Tree input" << std::endl;
            return;
        }
        if(checkEquality(this->root, otherTree->root))
            std::cout << "Trees are equal" << std::endl;
        else
            std::cout << "Trees are unequal" << std::endl;
    }

protected:
    void findAtDistance(TreeNode<T> *root, int distance);
    bool isLeafNode(TreeNode<T> *node);
    int heightOfTree(TreeNode<T> *root);
    void preOrderTraversal(TreeNode<T> *root);
    void inOrderTraversal(TreeNode<T> *root);
    void postOrderTraversal(TreeNode<T> *root);
    bool checkEquality(TreeNode<T> *nodeOne, TreeNode<T> *nodeTwo);
};

template<typename T> bool BinaryTree<T>::isLeafNode(TreeNode<T> *node) {
    return (node->left == nullptr && node->right == nullptr);
}

template<typename T> int BinaryTree<T>::heightOfTree(TreeNode<T> *node) {
    if(node == nullptr) return -1;
    if(isLeafNode(node)) return 0;
    return (1 + (std::max(heightOfTree(node->left), heightOfTree(node->right))));
}

template<typename T> bool BinaryTree<T>::checkEquality(TreeNode<T> *nodeOne, TreeNode<T> *nodeTwo) {
    if(nodeOne == nullptr && nodeTwo == nullptr) return true;
    if(nodeOne != nullptr && nodeTwo != nullptr) {
        if(nodeOne->value == nodeTwo->value) {
            return checkEquality(nodeOne->left, nodeTwo->left) && checkEquality(nodeOne->right, nodeTwo->right);
        }
    } return false;
}

template<typename T> void BinaryTree<T>::findAtDistance(TreeNode<T> *root, int distance) {
    if(root == nullptr) return;
    if(distance == 0) std::cout << root->value << " ";
    findAtDistance(root->left, distance - 1);
    findAtDistance(root->right, distance - 1);
}

template<typename T>
void BinaryTree<T>::preOrderTraversal(TreeNode<T> *root) {
    if (root == nullptr) return;
    std::cout << root->value << std::endl;
    preOrderTraversal(root->left);
    preOrderTraversal(root->right);
}

template<typename T>
void BinaryTree<T>::inOrderTraversal(TreeNode<T> *root) {
    if (root == nullptr) return;
    inOrderTraversal(root->left);
    std::cout << root->value << std::endl;
    inOrderTraversal(root->right);
}

template<typename T>
void BinaryTree<T>::postOrderTraversal(TreeNode<T> *root) {
    if (root == nullptr) return;
    postOrderTraversal(root->left);
    postOrderTraversal(root->right);
    std::cout << root->value << std::endl;
}

#endif
