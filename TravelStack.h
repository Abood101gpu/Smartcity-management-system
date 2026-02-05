#ifndef TRAVEL_STACK_H
#define TRAVEL_STACK_H
#include<iostream>
using namespace std;
#pragma once
class TravelStack {
private:
    static const int MAX_SIZE = 100;
    string locations[100];
    string timestamps[100];
    int top;
public:
    TravelStack() : top(-1) {}

    void push(string location, string timestamp) {

        //edge cases
        if (top >= MAX_SIZE - 1) {
            cout << "   ERROR: Stack overflow! Maximum capacity (" << MAX_SIZE << ") reached." << endl;
            cout << "   Cannot add more items to travel history." << endl;
            cout << "   Consider clearing old history or increasing MAX_SIZE." << endl;
            return;
        }
        //validating inputs before pushing
        if (location.empty()) {
            cout << "  Warning: Empty location, skipping push" << endl;
            return;
        }
        top++;
        locations[top] = location;
        timestamps[top] = timestamp;

    }

    bool pop(string& location, string& timestamp) {

        if (top >= 0) {
            location = locations[top];
            timestamp = timestamps[top];
            top--;
            return true;
        }
        return false;
    }

    bool isEmpty() { return top == -1; }

    void display() {
        if (top < 0) {
            cout << "No travel history\n";
            return;
        }
        cout << "\n=== Travel History (Most Recent First) ===\n";
        for (int i = top; i >= 0; i--) {
            cout << locations[i] << " [" << timestamps[i] << "]\n";
        }
    }
    void peekAndDisplay() {
        if (top < 0) {
            cout << "   [INFO] No travel history available." << endl;
            return;
        }

        cout << "\n=== Last Travel (Stack Peek) ===\n";
        cout << "   Location:  " << locations[top] << endl;
        cout << "   Timestamp: " << timestamps[top] << endl;
        cout << "   (Stack size: " << (top + 1) << " items)" << endl;
    }
};
#endif


