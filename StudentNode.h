#ifndef STUDENT_NODE_H
#define STUDENT_NODE_H
#pragma once
struct StudentNode {
    string name;
    string rollNo;
    StudentNode* next;

    StudentNode(string n, string r) : name(n), rollNo(r), next(nullptr) {}
};
#endif
