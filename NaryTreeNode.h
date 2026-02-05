#ifndef NARY_TREE_NODE_H
#define NARY_TREE_NODE_H
#pragma once
struct NaryTreeNode {
    string name;
    NaryTreeNode* firstChild;
    NaryTreeNode* nextSibling;

    NaryTreeNode(string n) : name(n), firstChild(nullptr), nextSibling(nullptr) {}
};
#endif


