#ifndef TREENODE_H
#define TREENODE_H

template<typename T> struct TreeNode {
    T value;
    TreeNode *left;
    TreeNode *right;

    TreeNode(T value) {
        this->value = value;
        left = nullptr;
        right = nullptr;
    }
};

#endif
