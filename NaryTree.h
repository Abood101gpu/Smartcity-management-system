#ifndef NARY_TREE_H
#define NARY_TREE_H
#include<iostream>
using namespace std;
#include"NaryTreeNode.h"
#pragma once
class NaryTree {
private:
    NaryTreeNode* root;

    void displayHelper(NaryTreeNode* node, int level) {
        if (!node) return;

        for (int i = 0; i < level; i++) cout << "  ";
        cout << "- " << node->name << endl;

        displayHelper(node->firstChild, level + 1);
        displayHelper(node->nextSibling, level);
    }

    NaryTreeNode* findNode(NaryTreeNode* node, string name) {
        if (!node) return nullptr;
        string nodeName = node->name;
        string searchName = name;
        nodeName = trim(nodeName);
        searchName = trim(searchName);
        if (equalsIgnoreCase(nodeName, searchName)) return node;

        NaryTreeNode* result = findNode(node->firstChild, name);
        if (result) return result;

        return findNode(node->nextSibling, name);
    }
    void destroyTree(NaryTreeNode* node) {
        if (!node) return;
        destroyTree(node->firstChild);
        destroyTree(node->nextSibling);
        delete node;
    }
    
public:
    NaryTree() : root(nullptr) {}

    ~NaryTree() {
        destroyTree(root);
    }

    void setRoot(string name) {
        if (root) {
            cout << "\n WARNING: Tree already has a root (" << root->name << ")" << endl;
            cout << "   Creating new root will DESTROY ALL DATA!" << endl;
            cout << endl;
            cout << "Current tree has:" << endl;

            //counting children
            int childCount = 0;
            NaryTreeNode* child = root->firstChild;
            while (child) {
                childCount++;
                child = child->nextSibling;
            }

            cout << "   - Root: " << root->name << endl;
            cout << "   - Children: " << childCount << endl;
            cout << endl;
            cout << " OPERATION CANCELLED to protect your data!" << endl;
            cout << " Use option 2 'Add Street to Sector' to add to existing tree." << endl;
            cout << endl;

            return;  
        }
        root = new NaryTreeNode(name);
        cout << "Root sector created: " << name << endl;
    }


    bool addChild(string parentName, string childName) {
        NaryTreeNode* parent = findNode(root, parentName);
        if (!parent) return false;

        NaryTreeNode* newChild = new NaryTreeNode(childName);
        if (!parent->firstChild) {
            parent->firstChild = newChild;
        }
        else {
            NaryTreeNode* temp = parent->firstChild;
            while (temp->nextSibling) temp = temp->nextSibling;
            temp->nextSibling = newChild;
        }
        return true;
    }

    NaryTreeNode* getRoot() { return root; }

    void display() {
        if (!root) {
            cout << "Tree is empty\n";
            return;
        }
        cout << "\n=== N-ary Tree Structure ===\n";
        displayHelper(root, 0);
    }

   
};
#endif
