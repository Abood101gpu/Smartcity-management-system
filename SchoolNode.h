#ifndef SCHOOL_NODE_H
#define SCHOOL_NODE_H
#include<iostream>
using namespace std;
#include"DepartmentNode.h"
#pragma once
struct SchoolNode {
    string schoolName;
    string sector;
    double rating;
    double latitude;           
    double longitude;          
    string subjects[20];       
    int subjectCount;
    DepartmentNode* departments;
    SchoolNode* nextSchool;

    SchoolNode(string name, string sec, double rat, double lat = 0.0, double lon = 0.0)
        : schoolName(name), sector(sec), rating(rat), latitude(lat), longitude(lon),
        subjectCount(0), departments(nullptr), nextSchool(nullptr) {
    }

    ~SchoolNode() {
        DepartmentNode* curr = departments;
        while (curr) {
            DepartmentNode* temp = curr;
            curr = curr->nextDept;
            delete temp;
        }
    }
};
#endif