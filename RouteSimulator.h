#ifndef ROUTE_SIMULATOR_H
#define ROUTE_SIMULATOR_H
#include<iostream>
using namespace std;
#include"BusStopNode.h"
#include"BusSimulationState.h"
#include<fstream>
#include<sstream>
#pragma once
class RouteSimulator {
private:
    BusSimulationState state;
    BusStopNode* routeHead;
    int stopDuration;  //minutes to stay at each stop
    int travelTimePerKm;  //minutes per km of travel

public:
    RouteSimulator() : routeHead(nullptr), stopDuration(2), travelTimePerKm(3) {}

    void initializeSimulation(string busNo, BusStopNode* route) {
        state.busNumber = busNo;
        state.currentStopIndex = 0;
        state.minutesElapsed = 0;
        state.minutesAtCurrentStop = 0;
        state.isMoving = false;
        state.simulationComplete = false;
        routeHead = route;

        // Count total stops
        state.totalStops = 0;
        BusStopNode* temp = route;
        while (temp) {
            state.totalStops++;
            temp = temp->next;
        }
        if (routeHead) {
            state.currentStopName = routeHead->stopName;
            if (routeHead->next) {
                state.nextStopName = routeHead->next->stopName;
            }
        }
    }

    void setStopDuration(int minutes) { stopDuration = minutes; }
    void setTravelSpeed(int minutesPerKm) { travelTimePerKm = minutesPerKm; }

    BusSimulationState getState() const { return state; }
    bool stepSimulation() {
        if (state.simulationComplete) {
            return false;
        }

        state.minutesElapsed++;

        if (!state.isMoving) {
            //currently stopped at a station
            state.minutesAtCurrentStop++;

            if (state.minutesAtCurrentStop >= stopDuration) {
                
                BusStopNode* currentNode = routeHead;
                for (int i = 0; i < state.currentStopIndex && currentNode; i++) {
                    currentNode = currentNode->next;
                }

                //checking if there's a next stop
                if (currentNode && currentNode->next) {
                    state.isMoving = true;
                    state.minutesAtCurrentStop = 0;
                    state.nextStopName = currentNode->next->stopName;
                }
                else {
                    state.simulationComplete = true;
                    return false;
                }
            }
        }
        else {
            state.minutesAtCurrentStop++;

            //calculating travel time (3-5 minutes per segment)
            int travelTime = 3 + (state.currentStopIndex % 3);

            if (state.minutesAtCurrentStop >= travelTime) {
                
                state.currentStopIndex++;
                state.isMoving = false;
                state.minutesAtCurrentStop = 0;

                //uppdating current stop name
                BusStopNode* currentNode = routeHead;
                for (int i = 0; i < state.currentStopIndex && currentNode; i++) {
                    currentNode = currentNode->next;
                }

                if (currentNode) {
                    state.currentStopName = currentNode->stopName;
                    if (currentNode->next) {
                        state.nextStopName = currentNode->next->stopName;
                    }
                    else {
                        state.nextStopName = "Final Destination";
                    }
                }
            }
        }

        return !state.simulationComplete;
    }


    void displayCurrentState() const {
        cout << "[Minute " << state.minutesElapsed << "] ";

        if (state.simulationComplete) {
            cout << " Simulation Complete - Arrived at Final Destination" << endl;
            return;
        }

        if (!state.isMoving) {
            cout << " Stopped at: " << state.currentStopName;
            cout << " (" << state.minutesAtCurrentStop << "/" << stopDuration << " min)";
        }
        else {
            cout << " Moving from " << state.currentStopName
                << " -> " << state.nextStopName;
        }

        cout << " [Stop " << (state.currentStopIndex + 1)
            << "/" << state.totalStops << "]" << endl;
    }

    void displayProgressBar() const {
        cout << "Progress: [";
        int barLength = 30;
        int progress = (state.currentStopIndex * barLength) / (state.totalStops > 0 ? state.totalStops : 1);

        for (int i = 0; i < barLength; i++) {
            if (i < progress) {
                cout << "->";
            }
            else if (i == progress) {
                cout << "->";
            }
            else {
                cout << " ";
            }
        }
        cout << "] " << ((state.currentStopIndex * 100) / (state.totalStops > 0 ? state.totalStops : 1))
            << "%" << endl;
    }
};
#endif
