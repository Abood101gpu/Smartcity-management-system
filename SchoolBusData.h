#ifndef SCHOOL_BUS_DATA_H
#define SCHOOL_BUS_DATA_H
#include<iostream>
using namespace std;
#include"PickupPointNode.h"
#include"BusRouteList.h"
#pragma once
class SchoolBusData {
private:
    string busNumber;
    string assignedSchoolID;
    string assignedSchoolName;
    string currentLocation;
    string driverName;
    string driverContact;
    int capacity;
    int currentOccupancy;
    PickupPointNode* pickupPoints;  // Linked list of pickup points
    BusRouteList route; 
    bool isActive;

public:
    SchoolBusData() : pickupPoints(nullptr), currentOccupancy(0), capacity(40), isActive(true) {}

    ~SchoolBusData() {
        PickupPointNode* current = pickupPoints;
        while (current) {
            PickupPointNode* temp = current;
            current = current->next;
            delete temp;
        }
    }
    void setBusNumber(string num) { busNumber = num; }
    void setAssignedSchool(string id, string name) {
        assignedSchoolID = id;
        assignedSchoolName = name;
    }
    void setDriver(string name, string contact) {
        driverName = name;
        driverContact = contact;
    }
    void setCapacity(int cap) { capacity = cap; }
    void setCurrentLocation(string loc) { currentLocation = loc; }
    void setActive(bool status) { isActive = status; }

    // Getters
    string getBusNumber() const { return busNumber; }
    string getSchoolID() const { return assignedSchoolID; }
    string getSchoolName() const { return assignedSchoolName; }
    string getCurrentLocation() const { return currentLocation; }
    string getDriverName() const { return driverName; }
    int getCapacity() const { return capacity; }
    int getOccupancy() const { return currentOccupancy; }
    bool getActiveStatus() const { return isActive; }

    bool addPickupPoint(string studentName, string cnic, string location) {
        if (currentOccupancy >= capacity) {
            cout << "[ERROR] Bus is at full capacity!" << endl;
            return false;
        }

        PickupPointNode* newNode = new PickupPointNode(studentName, cnic, location);
        if (!pickupPoints) {
            pickupPoints = newNode;
        }
        else {
            PickupPointNode* temp = pickupPoints;
            while (temp->next) temp = temp->next;
            temp->next = newNode;
        }
        currentOccupancy++;
        return true;
    }
    bool removePickupPoint(string studentCNIC) {
        if (!pickupPoints) return false;

        if (pickupPoints->studentCNIC == studentCNIC) {
            PickupPointNode* temp = pickupPoints;
            pickupPoints = pickupPoints->next;
            delete temp;
            currentOccupancy--;
            return true;
        }

        PickupPointNode* current = pickupPoints;
        while (current->next && current->next->studentCNIC != studentCNIC) {
            current = current->next;
        }

        if (current->next) {
            PickupPointNode* temp = current->next;
            current->next = current->next->next;
            delete temp;
            currentOccupancy--;
            return true;
        }
        return false;
    }
    void displayPickupPoints() const {
        if (!pickupPoints) {
            cout << "  No pickup points registered." << endl;
            return;
        }

        cout << "  Pickup Points (" << currentOccupancy << "/" << capacity << " students):" << endl;
        PickupPointNode* temp = pickupPoints;
        int count = 1;
        while (temp) {
            cout << "    " << count << ". " << temp->studentName
                << " (CNIC: " << temp->studentCNIC << ")" << endl;
            cout << "       Pickup at: " << temp->pickupLocation << endl;
            temp = temp->next;
            count++;
        }
    }
    BusRouteList& getRoute() { return route; }

    void display() {
        cout << "\n=== School Bus Information ===" << endl;
        cout << "Bus Number: " << busNumber << endl;
        cout << "Assigned School: " << assignedSchoolName << " (ID: " << assignedSchoolID << ")" << endl;
        cout << "Driver: " << driverName << " | Contact: " << driverContact << endl;
        cout << "Current Location: " << currentLocation << endl;
        cout << "Capacity: " << currentOccupancy << "/" << capacity << " students" << endl;
        cout << "Status: " << (isActive ? "Active" : "Inactive") << endl;
        displayPickupPoints();
        cout << "\nRoute: ";
        route.display();
    }
};
#endif
