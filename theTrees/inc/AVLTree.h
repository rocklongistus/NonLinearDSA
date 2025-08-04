#ifndef AVLTREE_H
#define AVLTREE_H

#include "BinaryTree.h"

template<typename T> struct AVLNode {
    T value;
    AVLNode *leftChild;
    AVLNode *rightChild;
    int height{0};

    AVLNode(T value) {
        this->value = value;
        leftChild = nullptr;
        rightChild = nullptr;
    }
};

template<typename T>
class AVLTree {
    AVLNode<T> *root;
public:
    static void demoAVLTree();
    void insertNode(T value) {
        this->root = insertNode(this->root, value);
    }
    void inOrderTraversal() {
        std::cout << "inOrder: " << std::endl;
        inOrderTraversal(this->root);
    }
    void deleteNode(T value) {
        this->root = deleteNode(this->root, value);
    }
private:
    AVLNode<T>* deleteNode(AVLNode<T> *root, T value);
    void inOrderTraversal(AVLNode<T> *root);
    int isLeftHeavy(AVLNode<T> *node);
    int isRightHeavy(AVLNode<T> *node);
    int balanceFactor(AVLNode<T> *node);
    AVLNode<T>* balance(AVLNode<T> *root);
    AVLNode<T>* leftRotate(AVLNode<T> *root);
    AVLNode<T>* rightRotate(AVLNode<T> *root);
    AVLNode<T>* insertNode(AVLNode<T> *root, T value);
    int heightOfTree(AVLNode<T> *node);
    void setHeight(AVLNode<T> *node);
    AVLNode<T>* findMinNode(AVLNode<T> *root);
};

template<typename T>
void AVLTree<T>::inOrderTraversal(AVLNode<T> *root) {
    if (root == nullptr) return;
    inOrderTraversal(root->leftChild);
    std::cout << root->value << std::endl;
    inOrderTraversal(root->rightChild);
}

template<typename T> int AVLTree<T>::heightOfTree(AVLNode<T> *node) {
    return (node == nullptr) ? -1 : node->height;
}

template<typename T> int AVLTree<T>::isLeftHeavy(AVLNode<T> *node) {
    return balanceFactor(node) > 1;
}

template<typename T> int AVLTree<T>::isRightHeavy(AVLNode<T> *node) {
    return balanceFactor(node) < -1;
}

template<typename T> int AVLTree<T>::balanceFactor(AVLNode<T> *node) {
    return (node == nullptr) ? 0 : (heightOfTree(node->leftChild) - heightOfTree(node->rightChild));
}

template<typename T> AVLNode<T>* AVLTree<T>::balance(AVLNode<T> *root) {
    if(isLeftHeavy(root)) {
        if(balanceFactor(root->leftChild) < 0) {
            std::cout << "Left Rotate " << root->leftChild->value << std::endl;
            root->leftChild = leftRotate(root->leftChild);
        }
        std::cout << "Right Rotate " << root->value << std::endl;
        return rightRotate(root);
    }
    else if(isRightHeavy(root)) {
        if(balanceFactor(root->rightChild) > 0) {
            std::cout << "Right rotate " << root->rightChild->value << std::endl;
            root->rightChild = rightRotate(root->rightChild);
        }
        std::cout << "Left Rotate " << root->value << std::endl;
        return leftRotate(root);
    }
    return root;
}

template<typename T> AVLNode<T>* AVLTree<T>::leftRotate(AVLNode<T> *root) {
    AVLNode<T> *newRoot = root->rightChild;
    root->rightChild = newRoot->leftChild;
    newRoot->leftChild = root;
    setHeight(root);
    setHeight(newRoot);
    return newRoot;
}

template<typename T> AVLNode<T>* AVLTree<T>::rightRotate(AVLNode<T> *root) {
    AVLNode<T> *newRoot = root->leftChild;
    root->leftChild = newRoot->rightChild;
    newRoot->rightChild = root;
    setHeight(root);
    setHeight(newRoot);
    return newRoot;
}

template<typename T> void AVLTree<T>::setHeight(AVLNode<T> *node) {
    node->height = std::max(heightOfTree(node->leftChild), heightOfTree(node->rightChild)) + 1;
}

template<typename T> AVLNode<T>* AVLTree<T>::insertNode(AVLNode<T> *root, T value) {
    if(root == nullptr) return new AVLNode<T>(value);
    if(value < root->value)
        root->leftChild = insertNode(root->leftChild, value);
    else
        root->rightChild = insertNode(root->rightChild, value);
    setHeight(root);
    return balance(root);
}

template<typename T>
AVLNode<T>* AVLTree<T>::deleteNode(AVLNode<T> *root, T value) {
    if (root == nullptr) {
        return root; // Value not found
    }

    if (value < root->value) {
        // Recur to the left subtree
        root->leftChild = deleteNode(root->leftChild, value);
    } else if (value > root->value) {
        // Recur to the right subtree
        root->rightChild = deleteNode(root->rightChild, value);
    } else {
        // Node to be deleted found
        if (root->leftChild == nullptr) {
            // Case 1: Node with only right child or no child
            AVLNode<T> *temp = root->rightChild;
            delete root;
            return temp;
        } else if (root->rightChild == nullptr) {
            // Case 2: Node with only left child
            AVLNode<T> *temp = root->leftChild;
            delete root;
            return temp;
        }

        // Case 3: Node with two children
        AVLNode<T> *temp = findMinNode(root->rightChild); // Find in-order successor
        root->value = temp->value;                   // Copy successor's value to this node
        root->rightChild = deleteNode(root->rightChild, temp->value); // Delete successor
    }
    return balance(root);
}

template<typename T>
AVLNode<T>* AVLTree<T>::findMinNode(AVLNode<T> *root) {
    while (root->leftChild != nullptr) {
        root = root->leftChild;
    }
    return root;
}

template<typename T> void AVLTree<T>::demoAVLTree() {
    AVLTree<int> *newTree = new AVLTree<int>();

    newTree->insertNode(10);

    newTree->insertNode(20);
    newTree->insertNode(2);
    newTree->insertNode(45);
    newTree->insertNode(12);
    newTree->insertNode(46);
    newTree->inOrderTraversal();

    newTree->deleteNode(12);
    newTree->inOrderTraversal();
}

#endif
