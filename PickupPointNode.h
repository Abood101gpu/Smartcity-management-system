#ifndef PICKUP_POINT_NODE_H
#define PICKUP_POINT_NODE_H
#include<iostream>
using namespace std;
#pragma once
struct PickupPointNode { // for students buses
    string studentName;
    string studentCNIC;
    string pickupLocation;  //sector or stop name
    PickupPointNode* next;

    PickupPointNode(string name, string cnic, string location)
        : studentName(name), studentCNIC(cnic), pickupLocation(location), next(nullptr) {
    }
};
#endif