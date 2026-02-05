#ifndef CITY_GRAPH_H
#define CITY_GRAPH_H
#include"GraphVertex.h"
#include"EdgeNode.h"
#include<iostream>
#include<iomanip>
using namespace std;
#pragma once
class CityGraph {
private:
    GraphVertex* vertices[1000];
    int vertexCount;

    int findVertexIndex(string name) const {
        for (int i = 0; i < vertexCount; i++) {
            if (vertices[i]->name == name) return i;
        }
        return -1;
    }

    double calculateHaversineDistance(double lat1, double lon1,
        double lat2, double lon2) const {
        const double R = 6371.0;
        const double PI = 3.14159265358979323846;

        double lat1Rad = lat1 * PI / 180.0;
        double lat2Rad = lat2 * PI / 180.0;
        double dLat = (lat2 - lat1) * PI / 180.0;
        double dLon = (lon2 - lon1) * PI / 180.0;

        double a = sin(dLat / 2.0) * sin(dLat / 2.0) +
            cos(lat1Rad) * cos(lat2Rad) *
            sin(dLon / 2.0) * sin(dLon / 2.0);
        double c = 2.0 * atan2(sqrt(a), sqrt(1.0 - a));

        return R * c;
    }

public:
    CityGraph() : vertexCount(0) {
        for (int i = 0; i < 1000; i++) {
            vertices[i] = nullptr;
        }
    }

    ~CityGraph() {
        for (int i = 0; i < vertexCount; i++) {
            EdgeNode* edge = vertices[i]->edges;
            while (edge) {
                EdgeNode* temp = edge;
                edge = edge->next;
                delete temp;
            }
            delete vertices[i];
        }
    }
    string getVertexType(string name) const {
        int idx = findVertexIndex(name);
        if (idx == -1) return "";
        return vertices[idx]->type;
    }

    //adding vertex with string type
    void addVertex(string name, double lat, double lon,
        string type = "GENERIC", string metadata = "") {
        if (findVertexIndex(name) != -1) {
            cout << "This Location already exists: " << name << endl;
            return;
        }

        if (vertexCount >= 1000) {
            cout << "City graph is full!" << endl;
            return;
        }

        vertices[vertexCount] = new GraphVertex(name, lat, lon, type, metadata);
        vertexCount++;
    }

    //adding edge between nodes
    void addEdge(string from, string to, int weight, bool bidirectional = true) {
        //edge case
        if (weight < 0) {
            cout << "   ERROR: Negative edge weight not allowed!" << endl;
            cout << "   Dijkstra's algorithm requires non-negative weights." << endl;
            return;
        }
        //edge case:zero weight edge 
        if (weight == 0) {
            cout << " Warning: Edge with zero weight detected" << endl;
            cout << "   Is this intentional? (y/n): ";
            char confirm;
            cin >> confirm;
            if (confirm != 'y' && confirm != 'Y') {
                return;
            }
        }
        //edge case:unrealistic distance
        if (weight > 1000) {
            cout << "   Warning: Very large distance (" << weight << " km)" << endl;
            cout << "   Are you sure this is correct? (y/n): ";
            char confirm;
            cin >> confirm;
            if (confirm != 'y' && confirm != 'Y') {
                return;
            }
        }
        int fromIndex = findVertexIndex(from);
        if (fromIndex == -1) {
            cout << "Error: Source location " << from << " not found: " << from << endl;
            return;
        }
        //edge case:check if edge already exists
        EdgeNode* edge = vertices[fromIndex]->edges;
        while (edge) {
            if (edge->destination == to) {
                cout << "   Warning: Edge from '" << from << "' to '" << to << "' already exists!" << endl;
                cout << "   Current weight: " << edge->weight << " km" << endl;
                cout << "   Update to " << weight << " km? (y/n): ";
                char confirm;
                cin >> confirm;
                if (confirm == 'y' || confirm == 'Y') {
                    edge->weight = weight;
                    cout << "Edge weight updated!" << endl;
                }
                return;
            }
            edge = edge->next;
        }

        EdgeNode* newEdge = new EdgeNode(to, weight);
        newEdge->next = vertices[fromIndex]->edges;
        vertices[fromIndex]->edges = newEdge;

        if (bidirectional) {
            int toIndex = findVertexIndex(to);
            if (toIndex != -1) {
                EdgeNode* reverseEdge = new EdgeNode(from, weight);
                reverseEdge->next = vertices[toIndex]->edges;
                vertices[toIndex]->edges = reverseEdge;
            }
        }
    }
    void getLocationsByType(string type, string names[], int& count) const {
        count = 0;
        for (int i = 0; i < vertexCount && count < 100; i++) {
            if (vertices[i]->type == type) {
                names[count] = vertices[i]->name;
                count++;
            }
        }
    }

    //to find nearest location of specific type
    string findNearestByType(double targetLat, double targetLon, string type) const {
        string nearest = "";
        double minDistance = 999999.0;

        cout << "\n?? Searching for nearest " << type << "..." << endl;
        cout << "==========================================" << endl;

        for (int i = 0; i < vertexCount; i++) {
            if (vertices[i]->type == type) {
                double dist = calculateHaversineDistance(
                    targetLat, targetLon,
                    vertices[i]->latitude, vertices[i]->longitude
                );

                cout << "   • " << vertices[i]->name
                    << " - " << fixed << setprecision(2) << dist << " km" << endl;

                if (dist < minDistance) {
                    minDistance = dist;
                    nearest = vertices[i]->name;
                }
            }
        }

        cout << "==========================================" << endl;
        if (!nearest.empty()) {
            cout << "  Nearest: " << nearest << " (" << minDistance << " km)" << endl;
        }

        return nearest;
    }
    void findKNearestStops(double targetLat, double targetLon, string type, int k = 3) const {
        if (k <= 0 || k > 100) {
            cout << "Invalid k value. Must be between 1 and 100." << endl;
            return;
        }
        //structure used to store location and distance
        struct LocationDistance {
            string name;
            double distance;
            double lat;
            double lon;
        };

        LocationDistance locations[100];
        int count = 0;
        //calculate distance of all locations of different types
        for (int i = 0; i < vertexCount; i++) {
            if (vertices[i]->type == type) {
                double dist = calculateHaversineDistance(
                    targetLat, targetLon,
                    vertices[i]->latitude, vertices[i]->longitude
                );

                locations[count].name = vertices[i]->name;
                locations[count].distance = dist;
                locations[count].lat = vertices[i]->latitude;
                locations[count].lon = vertices[i]->longitude;
                count++;
            }
        }

        if (count == 0) {
            cout << "No " << type << " locations found!" << endl;
            return;
        }

        //bubble sort applied to sort locations by distance
        for (int i = 0; i < count - 1; i++) {
            for (int j = 0; j < count - i - 1; j++) {
                if (locations[j].distance > locations[j + 1].distance) {
                    // Swap
                    LocationDistance temp = locations[j];
                    locations[j] = locations[j + 1];
                    locations[j + 1] = temp;
                }
            }
        }

        //displaying top K locations
        int displayCount = (k < count) ? k : count;

        cout << "\n=== TOP " << displayCount << " NEAREST " << type << " LOCATIONS ===" << endl;

        for (int i = 0; i < displayCount; i++) {
            cout << (i + 1) << ". " << locations[i].name;
            cout << " - " << fixed << setprecision(2) << locations[i].distance << " km" << endl;
            cout << "   GPS: (" << locations[i].lat << ", " << locations[i].lon << ")" << endl;
        }

        if (count > displayCount) {
            cout << "\n(" << (count - displayCount) << " more locations available)" << endl;
        }
    }
    // Dijkstra's algorithm used for finding shortest distance 
    void dijkstra(string start, string end) const {
        if (vertexCount == 0) {
            cout << "ERROR: Graph is empty! Add locations first." << endl;
            return;
        }

        if (start == end) {
            cout << "   Start and end locations are the same!" << endl;
            cout << "   Distance: 0 km" << endl;
            cout << "   You're already at the destination!" << endl;
            return;
        }

        int startIdx = findVertexIndex(start);
        int endIdx = findVertexIndex(end);

        if (startIdx == -1 || endIdx == -1) {
            cout << "ERROR: Location not found!" << endl;

            //edge case
            if (startIdx == -1) {
                cout << "   '" << start << "' not found. Did you mean:" << endl;
                // in case of error show first three locations
                int count = 0;
                for (int i = 0; i < vertexCount && count < 3; i++) {
                    cout << "   - " << vertices[i]->name << endl;
                    count++;
                }
            }
            if (endIdx == -1) {
                cout << "   '" << end << "' not found. Did you mean:" << endl;
                //show first three locations if error and location not found
                int count = 0;
                for (int i = 0; i < vertexCount && count < 3; i++) {
                    cout << "   - " << vertices[i]->name << endl;
                    count++;
                }
            }
            return;
        }

        int dist[1000];
        bool visited[1000];
        int parent[1000];

        for (int i = 0; i < vertexCount; i++) {
            dist[i] = 999999;
            visited[i] = false;
            parent[i] = -1;
        }

        dist[startIdx] = 0;
        //main loop for algorithm
        for (int count = 0; count < vertexCount - 1; count++) {
            int minDist = 999999;
            int u = -1;
            //finding unvisited vertex with shortest distance
            for (int i = 0; i < vertexCount; i++) {
                if (!visited[i] && dist[i] < minDist) {
                    minDist = dist[i];
                    u = i;
                }
            }

            if (u == -1) break; //when vertices end leave the loop

            visited[u] = true;

            EdgeNode* edge = vertices[u]->edges; // updating distances of adjacent vertices
            while (edge) {
                int v = findVertexIndex(edge->destination);
                if (v != -1 && !visited[v] &&
                    dist[u] + edge->weight < dist[v]) {
                    dist[v] = dist[u] + edge->weight;
                    parent[v] = u; //parent set for path reconstruction
                }
                edge = edge->next;
            }
        }
        if (dist[endIdx] >= 999999) {
            cout << "? No path found from " << start << " to " << end << "!" << endl;
            return;
        }
        cout << "  Shortest distance: " << dist[endIdx] << " km" << endl;
        cout << "    Path: ";
        int path[1000];
        int pathLength = 0;
        int curr = endIdx;
        int safetyCounter = 0;
        //building path array backwards(from destination to source)
        while (curr != -1 && safetyCounter < vertexCount) {
            //detect selp loop
            if (curr == parent[curr]) {
                cout << "\n ERROR: Cycle detected in path at "
                    << vertices[curr]->name << "!" << endl;
                return;
            }

            path[pathLength++] = curr;
            curr = parent[curr];
            safetyCounter++;
        }
        //checking if reconstruction succeeded 
        if (safetyCounter >= vertexCount) {
            cout << "\n? ERROR: Path reconstruction exceeded vertex count!" << endl;
            cout << "   This usually means a cycle in the parent array." << endl;
            return;
        }

        //to verify the path starts at source
        if (pathLength > 0 && path[pathLength - 1] != startIdx) {
            cout << "\n? ERROR: Path does not connect to source!" << endl;
            return;
        }

        //printing path from source to destination
        for (int i = pathLength - 1; i >= 0; i--) {
            cout << vertices[path[i]]->name;
            if (i > 0) cout << " -> ";
        }
        cout << endl;
    }
    void displayByType(string type) const {
        cout << "\n=== " << type << " Network ===" << endl;
        bool found = false;

        for (int i = 0; i < vertexCount; i++) {
            if (vertices[i]->type == type) {
                found = true;
                cout << "  " << vertices[i]->name
                    << " (" << vertices[i]->latitude << ", "
                    << vertices[i]->longitude << ")";

                if (!vertices[i]->metadata.empty()) {
                    cout << " [" << vertices[i]->metadata << "]";
                }

                EdgeNode* edge = vertices[i]->edges;
                if (edge) {
                    cout << " -> ";
                    while (edge) {
                        cout << edge->destination << "(" << edge->weight << "km)";
                        if (edge->next) cout << ", ";
                        edge = edge->next;
                    }
                }
                cout << endl;
            }
        }

        if (!found) {
            cout << "   (No " << type << " locations registered)" << endl;
        }
    }
    // for displaying all city
    void displayAll() const {
        cout << "\n========================================" << endl;
        cout << "       UNIFIED CITY GRAPH                 " << endl;
        cout << "==========================================\n" << endl;

        for (int i = 0; i < vertexCount; i++) {
            cout << "[" << vertices[i]->type << "] ";
            cout << vertices[i]->name << " ("
                << vertices[i]->latitude << ", "
                << vertices[i]->longitude << ")";

            EdgeNode* edge = vertices[i]->edges;
            if (edge) {
                cout << " -> ";
                while (edge) {
                    cout << edge->destination << "(" << edge->weight << "km)";
                    if (edge->next) cout << ", ";
                    edge = edge->next;
                }
            }
            cout << endl;
        }

        cout << "\nTotal locations: " << vertexCount << endl;
    }

    bool getVertexCoordinates(string name, double& lat, double& lon) const {
        int idx = findVertexIndex(name);
        if (idx == -1) return false;
        lat = vertices[idx]->latitude;
        lon = vertices[idx]->longitude;
        return true;
    }

    int getVertexCount() const { return vertexCount; }
};
#endif
