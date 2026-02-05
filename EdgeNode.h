#ifndef EDGE_NODE_H
#define EDGE_NODE_H
#include<iostream>
using namespace std;
#pragma once

struct EdgeNode {
    string destination;
    int weight;
    EdgeNode* next;

    EdgeNode(string dest, int w) : destination(dest), weight(w), next(nullptr) {}
};
#endif
