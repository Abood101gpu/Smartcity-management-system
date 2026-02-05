#ifndef EMERGENCY_VEHICLE_NODE_H
#define EMERGENCY_VEHICLE_NODE_H
#pragma once
struct EmergencyVehicleNode {
    string vehicleID;
    string vehicleType; //could be ambulance or fire truck or police
    string currentLocation;
    bool isAvailable;
    string assignedFacility; //hospital or fire station ID
    EmergencyVehicleNode* next;

    EmergencyVehicleNode(string id, string type, string location, string facility)
        : vehicleID(id), vehicleType(type), currentLocation(location),
        isAvailable(true), assignedFacility(facility), next(nullptr) {
    }
};
#endif