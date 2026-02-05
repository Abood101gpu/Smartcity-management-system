#ifndef BUS_ROUTE_LIST_H
#define BUS_ROUTE_LIST_H
#pragma once
#include <iostream>
using namespace std;
#include "BusStopNode.h"

class BusRouteList {
private:
    BusStopNode* head;
    int size;

public:
    BusRouteList() : head(nullptr), size(0) {}

    ~BusRouteList() {
        BusStopNode* current = head;
        while (current) {
            BusStopNode* temp = current;
            current = current->next;
            delete temp;
        }
    }

    //insertting stops at valid index
    void insertAtPosition(string stopName, int position) {
        if (position < 1) {
            cout << "Invalid position!" << endl;
            return;
        }

        BusStopNode* newNode = new BusStopNode(stopName, position);

        if (position == 1) {
            
            newNode->next = head; // insert at head
            head = newNode;
            size++;
            updateStopNumbers(); 
            return;
        }

    
        BusStopNode* temp = head;
        for (int i = 1; i < position - 1 && temp; i++) {
            temp = temp->next;
        }

        if (!temp) {
            cout << "Position out of range!" << endl;
            delete newNode;
            return;
        }

        newNode->next = temp->next;
        temp->next = newNode;
        size++;

        updateStopNumbers(); // after inserion all stop numbers are updated
    }

    
    void deleteAtPosition(int position) { // deleting stop at position 1 
        if (position < 1 || !head) {
            cout << "Invalid position or empty route!" << endl;
            return;
        }

        if (position == 1) {
            BusStopNode* temp = head;
            head = head->next;
            delete temp;
            size--;
            updateStopNumbers();
            return;
        }

        BusStopNode* temp = head;
        for (int i = 1; i < position - 1 && temp->next; i++) {
            temp = temp->next;
        }

        if (!temp->next) {
            cout << "Position out of range!" << endl;
            return;
        }
        BusStopNode* toDelete = temp->next;
        temp->next = toDelete->next;
        delete toDelete;
        size--;
        updateStopNumbers(); // updating stop numbers after deletion
    }
    void updateStopNumbers() {
        BusStopNode* temp = head;
        int num = 1;
        while (temp) {
            temp->stopID = num++;  
            temp = temp->next;
        }
    }

    void addStop(string stopName, int stopID) {
        BusStopNode* newNode = new BusStopNode(stopName, stopID);
        if (!head) {
            head = newNode;
        }
        else {
            BusStopNode* temp = head;
            while (temp->next) temp = temp->next;
            temp->next = newNode;
        }
        size++;
    }

    void removeStop(string stopName) {
        if (!head) return;

        if (head->stopName == stopName) {
            BusStopNode* temp = head;
            head = head->next;
            delete temp;
            size--;
            return;
        }

        BusStopNode* current = head;
        while (current->next && current->next->stopName != stopName) {
            current = current->next;
        }

        if (current->next) {
            BusStopNode* temp = current->next;
            current->next = current->next->next;
            delete temp;
            size--;
        }
    }

    bool search(string stopName) {
        BusStopNode* temp = head;
        while (temp) {
            if (temp->stopName == stopName) return true;
            temp = temp->next;
        }
        return false;
    }

    void display() {
        if (!head) {
            cout << "Empty route\n";
            return;
        }
        BusStopNode* temp = head;
        cout << "Route: ";
        while (temp) {
            cout << temp->stopName << " (ID:" << temp->stopID << ")";
            if (temp->next) cout << " -> ";
            temp = temp->next;
        }
        cout << endl;
    }

    int getSize() const {
        return size;
    }

    BusStopNode* getHead() {
        return head;
    }
};
#endif
