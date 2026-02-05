#ifndef CLASS_NODE_H
#define CLASS_NODE_H
#include"StudentNode.h"
#include<iostream>
using namespace std;
#pragma once

struct ClassNode {
    string className;
    StudentNode* students;     
    int studentCount;
    ClassNode* nextClass;

    ClassNode(string name)
        : className(name), students(nullptr), studentCount(0), nextClass(nullptr) {
    }

    ~ClassNode() {
        StudentNode* curr = students;
        while (curr) {
            StudentNode* temp = curr;
            curr = curr->next;
            delete temp;
        }
    }
};
#endif
