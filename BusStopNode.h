#ifndef BUS_STOP_NODE_H
#define BUS_STOP_NODE_H
#pragma once

struct BusStopNode {
    string stopName;
    int stopID;
    BusStopNode* next;
    BusStopNode(string name, int id) : stopName(name), stopID(id), next(nullptr) {}
};
#endif
