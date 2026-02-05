#ifndef HASH_NODE_H
#define HASH_NIDE_H
#include<iostream>
using namespace std;
#pragma once
class HashNode {
public:
    string key;
    string value;
    HashNode* next;
    HashNode(string k, string v) : key(k), value(v), next(nullptr) {}
};
#endif
