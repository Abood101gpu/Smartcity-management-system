#ifndef FACULTY_NODE_H
#define FACULTY_NODE_H
#pragma once
struct FacultyNode {
    string name;
    string subject;
    string employeeID;
    FacultyNode* next;

    FacultyNode(string n, string s, string id)
        : name(n), subject(s), employeeID(id), next(nullptr) {
    }
};
#endif
