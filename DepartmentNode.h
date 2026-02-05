#ifndef DEPARTEMENT_NODE_H 
#define DEPARTEMENT_NODE_H
#include<iostream>
using namespace std;
#include"ClassNode.h"
#include"FacultyNode.h"

#pragma once

struct DepartmentNode {
    string deptName;
    ClassNode* classes;
    FacultyNode* faculty;      
    int facultyCount;
    DepartmentNode* nextDept;

    DepartmentNode(string name)
        : deptName(name), classes(nullptr), faculty(nullptr),
        facultyCount(0), nextDept(nullptr) {
    }

    ~DepartmentNode() {
        ClassNode* currClass = classes;
        while (currClass) {
            ClassNode* temp = currClass;
            currClass = currClass->nextClass;
            delete temp;
        }

        FacultyNode* currFac = faculty;
        while (currFac) {
            FacultyNode* temp = currFac;
            currFac = currFac->next;
            delete temp;
        }
    }
};
#endif
