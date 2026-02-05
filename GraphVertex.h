#ifndef GRAPH_VERTEX_H
#define GRAPH_VERTEX_H
#include"EdgeNode.h"
#pragma once
struct GraphVertex {
    string name;
    double latitude;
    double longitude;
    string type;           
    string metadata;       
    EdgeNode* edges;
    GraphVertex* next;

    GraphVertex(string n, double lat = 0.0, double lon = 0.0,
        string t = "GENERIC", string meta = "")
        : name(n), latitude(lat), longitude(lon), type(t),
        metadata(meta), edges(nullptr), next(nullptr) {
    }
};
#endif
