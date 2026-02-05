#ifndef HEAP_NODE_H
#define HEAP_NODE_H
#include<iostream>
using namespace std;
#pragma once
struct HeapNode {
    string name;
    int priority;
    string additionalInfo;

    HeapNode() : name(""), priority(0), additionalInfo("") {}
    HeapNode(string n, int p, string info = "")
        : name(n), priority(p), additionalInfo(info) {
    }
};
#endif
