#ifndef HASH_TABLE_H
#define HASH_TABLE_H
#include<iostream>
using namespace std;
#include"HashNode.h"
#pragma once
class HashTable {
private:
    static const int TABLE_SIZE = 100;
    HashNode* table[100];

    //polynomial rolling hash function
    int hashFunction(string key) {

        //edge case
        if (key.empty()) {
            return 0;
        }
        unsigned long hash = 0;
        const int prime = 31;

        for (int i = 0; i < key.length(); i++) {
            //preventing overflow by taking modulo during calculations
            hash = (hash * prime + key[i]) % TABLE_SIZE;
        }
        return hash;
    }

public:
    HashTable() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            table[i] = nullptr;
        }
    }

    ~HashTable() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            HashNode* current = table[i];
            while (current) {
                HashNode* temp = current;
                current = current->next;
                delete temp;
            }
        }
    }

    void getAllEntries(string keys[], string values[], int& count) {
        count = 0;
        for (int i = 0; i < TABLE_SIZE; i++) {
            HashNode* current = table[i];
            while (current && count < 1000) { 
                keys[count] = current->key;
                values[count] = current->value;
                count++;
                current = current->next;
            }
        }
    }

    void insert(string key, string value) {
        //edge case:empty key validation
        if (key.empty()) {
            cout << "ERROR: Cannot insert empty key!" << endl;
            return;
        }
        //edge case for very long keys
        if (key.length() > 100) {
            cout << "Warning: Very long key (" << key.length() << " chars)" << endl;
        }


        int idx = hashFunction(key);

        //checking if key already exists
        HashNode* current = table[idx];
        while (current) {
            if (current->key == key) {
                current->value = value; 
                return;
            }
            current = current->next;
        }

        //inserting new node at beginning of chain
        HashNode* newNode = new HashNode(key, value);
        newNode->next = table[idx];
        table[idx] = newNode;
    }
    int getTableSize() { return TABLE_SIZE; }
    HashNode* getBucketNode(int index) { return table[index]; }
    string search(string key) {
        int idx = hashFunction(key);
        HashNode* current = table[idx];

        while (current) {
            if (current->key == key) return current->value;
            current = current->next;
        }
        return "";
    }

    bool remove(string key) {
        int idx = hashFunction(key);
        HashNode* current = table[idx];
        HashNode* prev = nullptr;

        while (current) {
            if (current->key == key) {
                if (prev) {
                    prev->next = current->next;
                }
                else {
                    table[idx] = current->next;
                }
                delete current;
                return true;
            }
            prev = current;
            current = current->next;
        }
        return false;
    }

    void display() {
        cout << "\n=== Hash Table Contents ===\n";
        int itemCount = 0;
        for (int i = 0; i < TABLE_SIZE; i++) {
            if (table[i]) {
                HashNode* current = table[i];
                while (current) {
                    cout << current->key << ": " << current->value << endl;
                    current = current->next;
                    itemCount++;
                }
            }
        }
        if (itemCount == 0) {
            cout << "Hash table is empty\n";
        }
    }
};
#endif
