#ifndef MIN_HEAP_H
#define MIN_HEAP_H
#include<iostream>
#include"HeapNode.h"
using namespace std;
#pragma once
class MinHeap {
private:
    static const int MAX_SIZE = 100;
    HeapNode arr[100];
    int size;

    void heapifyUp(int idx) {
        while (idx > 0) {
            int parent = (idx - 1) / 2;
            if (arr[idx].priority < arr[parent].priority) {
                HeapNode temp = arr[idx];
                arr[idx] = arr[parent];
                arr[parent] = temp;
                idx = parent;
            }
            else break;
        }
    }

    void heapifyDown(int idx) {
        while (true) {
            int left = 2 * idx + 1;
            int right = 2 * idx + 2;
            int smallest = idx;

            if (left < size && arr[left].priority < arr[smallest].priority)
                smallest = left;
            if (right < size && arr[right].priority < arr[smallest].priority)
                smallest = right;

            if (smallest != idx) {
                HeapNode temp = arr[idx];
                arr[idx] = arr[smallest];
                arr[smallest] = temp;
                idx = smallest;
            }
            else break;
        }
    }

public:
    MinHeap() : size(0) {}

    void insert(string name, int priority, string info = "") {
        if (size < MAX_SIZE) {
            arr[size] = HeapNode(name, priority, info);
            heapifyUp(size);
            size++;
        }
        else {
            cout << "Heap is full!\n";
        }
    }

    HeapNode extractMin() {
        //edge case of empty node
        if (size <= 0) {
            cout << "ERROR: Cannot extract from empty heap!" << endl;
            HeapNode emptyNode;
            emptyNode.priority = -999999; //error indicator
            return emptyNode;
        }

        if (size == 1) {
            size--;
            return arr[0];
        }

        HeapNode minNode = arr[0];
        arr[0] = arr[size - 1];
        size--;
        if (size > 0) {
            heapifyDown(0);
        }
        return minNode;
    }

    HeapNode peek() {
        if (size > 0) return arr[0];
        return HeapNode();
    }
    void displayAsRankings() {
        if (size == 0) {
            cout << "No rankings available!\n";
            return;
        }
        struct TempNode {
            string name;
            int priority;
            string location;

            TempNode() : name(""), priority(0), location("") {}
        };

        TempNode temp[100];
        int tempSize = 0;

        for (int i = 0; i < size; i++) {
            temp[i].name = arr[i].name;
            temp[i].priority = arr[i].priority;
            temp[i].location = arr[i].additionalInfo;  
            tempSize++;
        }
        for (int i = 0; i < tempSize - 1; i++) {
            for (int j = 0; j < tempSize - i - 1; j++) {
                if (temp[j].priority > temp[j + 1].priority) {
                    TempNode t = temp[j];
                    temp[j] = temp[j + 1];
                    temp[j + 1] = t;
                }
            }
        }

        //displaying as rankings
        for (int i = 0; i < tempSize; i++) {
            double actualRating = double(-temp[i].priority) / 10;

            cout << (i + 1) << ". " << temp[i].name << "\n";
            cout << "   Rating: " << actualRating << "/50";
            cout << " | Sector: " << temp[i].location << "\n";

            cout << "   [";
            for (int j = 0; j < actualRating / 5; j++) cout << "?";
            for (int j = actualRating / 5; j < 10; j++) cout << "?";
            cout << "]\n\n";
        }
    }


    bool isEmpty() { return size == 0; }
    int getSize() { return size; }

    void display() {
        if (size == 0) {
            cout << "Heap is empty\n";
            return;
        }
        cout << "\n=== Priority Queue (Min Heap) ===\n";
        for (int i = 0; i < size; i++) {
            cout << arr[i].name << " (Priority: " << arr[i].priority << ")";
            if (arr[i].additionalInfo != "") {
                cout << " - " << arr[i].additionalInfo;
            }
            cout << endl;
        }
    }
};
#endif
