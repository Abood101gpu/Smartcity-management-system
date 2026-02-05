#ifndef STATION_NODE_H
#define STATION_NODE_H
#pragma once
struct StationNode {
    string stationName;
    int distanceFromPrevious;  // in km
    StationNode* next;

    StationNode(string name, int dist = 0)
        : stationName(name), distanceFromPrevious(dist), next(nullptr) {
    }
};
#endif
