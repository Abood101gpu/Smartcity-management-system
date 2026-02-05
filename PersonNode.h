#ifndef PERSONE_NODE_H
#define PERSON_NODE_H
#include<iostream>
using namespace std;
#pragma once
struct PersonNode {
    string name;
    int age;
    string cnic;
    string relation;
    PersonNode* firstChild;
    PersonNode* nextSibling;

    PersonNode(string n, int a, string c, string rel = "")
        : name(n), age(a), cnic(c), relation(rel),
        firstChild(nullptr), nextSibling(nullptr) {
    }
};
#endif
