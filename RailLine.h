#ifndef RAIL_LINE_H
#define RAIL_LINE_H
#include<iostream>
#include"StationNode.h"
#include"HelperFunctions.h"
using namespace std;
#pragma once
class RailLine {
private:
    string lineName;
    string lineType;  // "Metro", "Railway", "Tram"
    StationNode* head;
    int stationCount;
    int totalLength; 

public:
    RailLine() : head(nullptr), stationCount(0), totalLength(0) {}

    RailLine(string name, string type)
        : lineName(name), lineType(type), head(nullptr), stationCount(0), totalLength(0) {
    }

    ~RailLine() {
        StationNode* current = head;
        while (current) {
            StationNode* temp = current;
            current = current->next;
            delete temp;
        }
    }

    void setLineName(string name) { lineName = name; }
    void setLineType(string type) { lineType = type; }
    string getLineName() const { return lineName; }
    string getLineType() const { return lineType; }
    int getStationCount() const { return stationCount; }
    int getTotalLength() const { return totalLength; }

    void addStation(string stationName, int distanceFromPrevious = 0) {
        StationNode* newNode = new StationNode(stationName, distanceFromPrevious);

        if (!head) {
            head = newNode;
        }
        else {
            StationNode* temp = head;
            while (temp->next) temp = temp->next;
            temp->next = newNode;
            totalLength += distanceFromPrevious;
        }
        stationCount++;
    }

    bool hasStation(string stationName) const {
        StationNode* temp = head;
        while (temp) {
            if (equalsIgnoreCase(temp->stationName, stationName)) {
                return true;
            }
            temp = temp->next;
        }
        return false;
    }

    void display() const {
        if (!head) {
            cout << "  No stations on this line." << endl;
            return;
        }

        cout << "  Line: " << lineName << " (" << lineType << ")" << endl;
        cout << "  Stations: " << stationCount << " | Total Length: " << totalLength << " km" << endl;
        cout << "  Route: ";

        StationNode* temp = head;
        while (temp) {
            cout << temp->stationName;
            if (temp->next) {
                cout << " -> ";
            }
            temp = temp->next;
        }
        cout << endl;
        cout << "  Segments:" << endl;
        temp = head;
        int segmentNum = 1;
        while (temp && temp->next) {
            cout << "    " << segmentNum << ". " << temp->stationName
                << " <-> " << temp->next->stationName
                << " (" << temp->next->distanceFromPrevious << " km)" << endl;
            temp = temp->next;
            segmentNum++;
        }
    }

    StationNode* getHead() const { return head; }
};
#endif
