#ifndef PASSENGER_QUEUE_H
#define PASSENGER_QUEUE_H
#include<iostream>
using namespace std;
#pragma once
class PassengerQueue {
private:
    static const int MAX_SIZE = 50;
    string passengerNames[50];
    string destinations[50];
    int front, rear, count;
public:
    PassengerQueue() : front(0), rear(-1), count(0) {}

    void enqueue(string name, string destination) {
        if (count < MAX_SIZE) {
            rear = (rear + 1) % MAX_SIZE;
            passengerNames[rear] = name;
            destinations[rear] = destination;
            count++;
        }
        else {
            cout << "Queue is full!\n";
        }
    }

    bool dequeue(string& name, string& destination) {
        if (count > 0) {
            name = passengerNames[front];
            destination = destinations[front];
            front = (front + 1) % MAX_SIZE;
            count--;
            return true;
        }
        return false;
    }

    bool isEmpty() { return count == 0; }
    bool isFull() { return count == MAX_SIZE; }

    void display() {
        if (count == 0) {
            cout << "Queue is empty\n";
            return;
        }
        cout << "\n=== Passenger Queue ===\n";
        int idx = front;
        for (int i = 0; i < count; i++) {
            cout << (i + 1) << ". " << passengerNames[idx]
                << " -> " << destinations[idx] << endl;
            idx = (idx + 1) % MAX_SIZE;
        }
    }

    int getCount() { return count; }
};
#endif
