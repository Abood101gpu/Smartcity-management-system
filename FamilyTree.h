#ifndef FAMILY_TREE_H
#define FAMILY_TREE_H
#include<iostream>
using namespace std;
#include"PersonNode.h"
#pragma once
class FamilyTree {
private:
    PersonNode* root;

    void displayHelper(PersonNode* node, int level) {
        if (!node) return;

        for (int i = 0; i < level; i++) cout << "  ";
        cout << "- " << node->name << " (Age: " << node->age;
        if (node->relation != "") cout << ", " << node->relation;
        cout << ")" << endl;

        displayHelper(node->firstChild, level + 1);
        displayHelper(node->nextSibling, level);
    }

    PersonNode* findPerson(PersonNode* node, string name) {
        if (!node) return nullptr;
        if (node->name == name) return node;

        PersonNode* result = findPerson(node->firstChild, name);
        if (result) return result;

        return findPerson(node->nextSibling, name);
    }

    void destroyTree(PersonNode* node) {
        if (!node) return;
        destroyTree(node->firstChild);
        destroyTree(node->nextSibling);
        delete node;
    }

public:
    FamilyTree() : root(nullptr) {}

    ~FamilyTree() {
        destroyTree(root);
    }

    void setRoot(string name, int age, string cnic, string relation = "Head") {
        if (!root) {
            root = new PersonNode(name, age, cnic, relation);
            cout << "Family tree created with " << name << " as head\n";
        }
    }

    bool addChild(string parentName, string childName, int age, string cnic, string relation) {
        PersonNode* parent = findPerson(root, parentName);
        if (!parent) {
            cout << "Parent not found!\n";
            return false;
        }

        PersonNode* newChild = new PersonNode(childName, age, cnic, relation);
        if (!parent->firstChild) {
            parent->firstChild = newChild;
        }
        else {
            PersonNode* temp = parent->firstChild;
            while (temp->nextSibling) temp = temp->nextSibling;
            temp->nextSibling = newChild;
        }
        cout << "Added " << childName << " as " << relation << " of " << parentName << endl;
        return true;
    }

    void display() {
        if (!root) {
            cout << "Family tree is empty\n";
            return;
        }
        cout << "\n=== Family Tree (General Tree) ===\n";
        displayHelper(root, 0);
    }

    PersonNode* search(string name) {
        return findPerson(root, name);
    }

    PersonNode* getRoot() { return root; }
};
#endif
