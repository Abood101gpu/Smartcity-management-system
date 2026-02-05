
#ifndef EMERGENCY_INCIDENT_H 1
#define EMERGENCY_INCIDENT_H
#include<string>
#include<iostream>
using namespace std;
#pragma once
struct EmergencyIncident {
    string incidentID;
    string incidentType;  //for medical emergencies fire or police 
    string location;
    string timestamp;
    bool isActive;
    string assignedVehicle;

    EmergencyIncident() : isActive(false) {}
};
#endif

