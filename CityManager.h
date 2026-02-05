#ifndef CITY_MANAGER_H
#define CITY_MANAGER_H
#include"CityGraph.h"
#include<iostream>
using namespace std;
#pragma once
class CityManager {
private:
    static CityGraph* cityGraph;
    CityManager() {}

public:
    static CityGraph* getCityGraph() {
        if (!cityGraph) {
            cityGraph = new CityGraph();
        }
        return cityGraph;
    }

    static void cleanup() {
        if (cityGraph) {
            delete cityGraph;
            cityGraph = nullptr;
        }
    }
};

CityGraph* CityManager::cityGraph = nullptr;
#endif