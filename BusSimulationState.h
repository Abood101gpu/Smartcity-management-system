#ifndef BUS_SIMULATION_STATE_H
#define BUS_SIMULATION_STATE_H
#include<iostream>
using namespace std;
#pragma once

// simulation state of bus this is used for bonus
struct BusSimulationState {
    string busNumber;
    int currentStopIndex;
    int totalStops;
    string currentStopName;
    string nextStopName;
    int minutesElapsed;
    int minutesAtCurrentStop;
    bool isMoving;
    bool simulationComplete;

    BusSimulationState()
        : currentStopIndex(0), totalStops(0), minutesElapsed(0),
        minutesAtCurrentStop(0), isMoving(false), simulationComplete(false) {
    }
};
#endif
