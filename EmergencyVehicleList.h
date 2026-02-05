#ifndef EMERGENCY_VEHICLE_LIST_H
#define EMERGENCY_VEHICLE_LIST_H
#include<iostream>
using namespace std;
#include"EmergencyVehicleNode.h"
#include"HelperFunctions.h"
#include"CityGraph.h"

#pragma once
class EmergencyVehicleList {
private:
    EmergencyVehicleNode* head;
    int count;

public:
    EmergencyVehicleList() : head(nullptr), count(0) {}

    ~EmergencyVehicleList() {
        EmergencyVehicleNode* current = head;
        while (current) {
            EmergencyVehicleNode* temp = current;
            current = current->next;
            delete temp;
        }
    }

    void addVehicle(string id, string type, string location, string facility) {
        EmergencyVehicleNode* newNode = new EmergencyVehicleNode(id, type, location, facility);

        if (!head) {
            head = newNode;
        }
        else {
            EmergencyVehicleNode* temp = head;
            while (temp->next) temp = temp->next;
            temp->next = newNode;
        }
        count++;
    }

    EmergencyVehicleNode* findVehicle(string vehicleID) {
        EmergencyVehicleNode* temp = head;
        while (temp) {
            if (equalsIgnoreCase(temp->vehicleID, vehicleID)) {
                return temp;
            }
            temp = temp->next;
        }
        return nullptr;
    }
    EmergencyVehicleNode* findNearestAvailableVehicle(string type, string location,
        CityGraph* graph) {
        EmergencyVehicleNode* nearest = nullptr;
        double minDistance = 999999.0;

        //getting location coordinates
        double targetLat, targetLon;
        bool locationFound = graph->getVertexCoordinates(location, targetLat, targetLon);

        if (!locationFound) {
            EmergencyVehicleNode* temp = head;
            while (temp) {
                if (equalsIgnoreCase(temp->vehicleType, type) && temp->isAvailable) {
                    return temp; //returning first available vehicle
                }
                temp = temp->next;
            }
            return nullptr; 
        }

        //location found:calculating nearest vehicle based on distance
        EmergencyVehicleNode* temp = head;
        while (temp) {
            if (equalsIgnoreCase(temp->vehicleType, type) && temp->isAvailable) {
                double vehicleLat, vehicleLon;
                if (graph->getVertexCoordinates(temp->currentLocation, vehicleLat, vehicleLon)) {
                    //calculating distance using haversine
                    const double R = 6371.0;
                    const double PI = 3.14159265358979323846;

                    double lat1Rad = targetLat * PI / 180.0;
                    double lat2Rad = vehicleLat * PI / 180.0;
                    double dLat = (vehicleLat - targetLat) * PI / 180.0;
                    double dLon = (vehicleLon - targetLon) * PI / 180.0;

                    double a = sin(dLat / 2.0) * sin(dLat / 2.0) +
                        cos(lat1Rad) * cos(lat2Rad) *
                        sin(dLon / 2.0) * sin(dLon / 2.0);
                    double c = 2.0 * atan2(sqrt(a), sqrt(1.0 - a));
                    double distance = R * c;

                    if (distance < minDistance) {
                        minDistance = distance;
                        nearest = temp;
                    }
                }
                else {
                    if (nearest == nullptr) {
                        nearest = temp;
                    }
                }
            }
            temp = temp->next;
        }
        return nearest;
    }

    void displayAll() {
        if (!head) {
            cout << "No emergency vehicles registered." << endl;
            return;
        }

        EmergencyVehicleNode* temp = head;
        int num = 1;
        while (temp) {
            cout << num << ". " << temp->vehicleID << " (" << temp->vehicleType << ")" << endl;
            cout << "   Location: " << temp->currentLocation << endl;
            cout << "   Status: " << (temp->isAvailable ? "Available" : "On Mission") << endl;
            cout << "   Facility: " << temp->assignedFacility << endl;
            cout << endl;
            temp = temp->next;
            num++;
        }
    }

    void displayByType(string type) {
        bool found = false;
        EmergencyVehicleNode* temp = head;
        int num = 1;

        while (temp) {
            if (equalsIgnoreCase(temp->vehicleType, type)) {
                found = true;
                cout << num << ". " << temp->vehicleID << endl;
                cout << "   Location: " << temp->currentLocation << endl;
                cout << "   Status: " << (temp->isAvailable ? "Available" : "On Mission") << endl;
                cout << "   Facility: " << temp->assignedFacility << endl;
                cout << endl;
                num++;
            }
            temp = temp->next;
        }

        if (!found) {
            cout << "No " << type << " vehicles found." << endl;
        }
    }

    int getCount() const { return count; }
    EmergencyVehicleNode* getHead() { return head; }
};
#endif


