#ifndef PUBLIC_FACILITIES_MODULE_H
#define PUBLIC_FACILITIES_MODULE_H
#pragma once
#include<iostream>
#include"CityManager.h"
#include"HashTable.h"
#include"HelperFunctions.h"
#include<fstream>
using namespace std;
#pragma once
class PublicFacilitiesModule {
private:
    CityGraph* cityGraph;
    HashTable facilityRegistry;    
    HashTable typeIndex;         

public:
    PublicFacilitiesModule() {
        cityGraph = CityManager::getCityGraph();
    }

    void addFacility(string facilityID, string name, string type,
        string location, double lat = 0.0, double lon = 0.0) {

        string normalizedID = toUpperCase(facilityID); 
        string normalizedType = toUpperCase(type);        

        string data = name + "|" + normalizedType + "|" + location + "|" +
            doubleToString(lat) + "|" + doubleToString(lon);
        facilityRegistry.insert(normalizedID, data);  
        string metadata = "ID:" + normalizedID + ",Type:" + normalizedType;
        cityGraph->addVertex(name, lat, lon, "FACILITY", metadata);

        string existingFacilities = typeIndex.search(normalizedType);  
        if (existingFacilities == "") {
            typeIndex.insert(normalizedType, facilityID); 
        }
        else {
            typeIndex.insert(normalizedType, existingFacilities + "," + facilityID);  
        }

        cout << "\n? Facility added: " << name << "\n";
        cout << "  Type: " << type << "\n";
        cout << "  Location: " << location << "\n";
        cout << "  GPS: (" << lat << ", " << lon << ")\n";
    }
    void loadFromCSV(string filename) {
        ifstream file(filename.c_str());
        if (!file.is_open()) {
            cout << "? Could not open file: " << filename << endl;
            return;
        }

        string line;
        getline(file, line); 

        int facilityCount = 0;

        cout << "\n=== LOADING FACILITIES DATA FROM CSV ===" << endl;

        while (getline(file, line)) {
            if (trim(line) == "") continue;

            string fields[10];
            int fieldCount = 0;
            splitString(line, ',', fields, fieldCount);

            //format: FacilityID,Name,Type,Location,Latitude,Longitude
            if (fieldCount >= 6) {
                string facilityID = trim(fields[0]);
                string name = trim(fields[1]);
                string type = trim(fields[2]);
                string location = trim(fields[3]);
                double lat = parseDouble(fields[4]);
                double lon = parseDouble(fields[5]);

                addFacility(facilityID, name, type, location, lat, lon);
                facilityCount++;
            }
        }

        file.close();

        cout << "\n  Facilities data loaded successfully!" << endl;
        cout << "  Total facilities: " << facilityCount << endl;
    }

    void connectFacilities(string f1, string f2, int distance) {
        cityGraph->addEdge(f1, f2, distance, true);        cityGraph->addEdge(f2, f1, distance);
        cout << "? Facilities connected: " << f1 << " <-> " << f2
            << " (" << distance << " km)\n";
    }
    void findNearestFacilityByType(string facilityType, double userLat, double userLon) {
        string normalizedType = toUpperCase(facilityType);

        cout << "\n==========================================\n";
        cout << "   NEAREST " << facilityType << " FINDER\n";
        cout << "==========================================\n";
        cout << "Your Location: (" << userLat << ", " << userLon << ")\n\n";

        string facilityIDs = typeIndex.search(normalizedType);

        if (facilityIDs == "") {
            cout << "No " << facilityType << " facilities found!\n";
            cout << "==========================================\n";
            return;
        }

        string ids[50];
        int count = 0;
        splitString(facilityIDs, ',', ids, count);

        string nearestName = "";
        double minDistance = 999999.0;
        double nearestLat = 0, nearestLon = 0;

        cout << "Calculating distances to all " << facilityType << " facilities:\n";
        cout << "------------------------------------\n";

        for (int i = 0; i < count; i++) {
            string facilityData = facilityRegistry.search(ids[i]);
            if (facilityData != "") {
                string fields[10];
                int fieldCount = 0;
                splitString(facilityData, '|', fields, fieldCount);

                if (fieldCount >= 5) {
                    string name = fields[0];
                    double facilityLat = parseDouble(fields[3]);
                    double facilityLon = parseDouble(fields[4]);
                    double dLat = (facilityLat - userLat) * 111.0;      // km per degree
                    double dLon = (facilityLon - userLon) * 111.0 * 0.8; // adjusted for latitude
                    double distance = sqrt(dLat * dLat + dLon * dLon);

                    cout << (i + 1) << ". " << name << " - "
                        << fixed << setprecision(2) << distance << " km\n";

                    if (distance < minDistance) {
                        minDistance = distance;
                        nearestName = name;
                        nearestLat = facilityLat;
                        nearestLon = facilityLon;
                    }
                }
            }
        }

        cout << "------------------------------------\n";
        if (nearestName != "") {
            cout << "\n? NEAREST " << facilityType << ": " << nearestName << "\n";
            cout << "  Distance: " << fixed << setprecision(2)
                << minDistance << " km\n";
            cout << "  Location: (" << nearestLat << ", " << nearestLon << ")\n";
        }
        cout << "==========================================\n";
    }

    void findShortestPath(string from, string to) {
        cout << "\n=== Finding Shortest Path Between Facilities ===" << endl;
        cout << "From: " << from << endl;
        cout << "To: " << to << endl;

        cityGraph->dijkstra(from, to);
    }
    void findShortestPathByID(string facilityID1, string facilityID2) {
        string data1 = facilityRegistry.search(toUpperCase(facilityID1));
        string data2 = facilityRegistry.search(toUpperCase(facilityID2));

        if (data1.empty() || data2.empty()) {
            cout << "? One or both facility IDs not found!" << endl;
            return;
        }

        string fields1[10], fields2[10];
        int count1 = 0, count2 = 0;
        splitString(data1, ',', fields1, count1);
        splitString(data2, ',', fields2, count2);

        if (count1 >= 1 && count2 >= 1) {
            findShortestPath(fields1[0], fields2[0]);
        }
    }
    void searchFacility(string facilityID) {
        cout << "\n=== Facility Search (Hash Lookup) ===\n";
        string normalizedID = toUpperCase(facilityID); 
        string result = facilityRegistry.search(normalizedID);  
        if (result != "") {
            string fields[10];
            int count = 0;
            splitString(result, '|', fields, count);

            cout << "Facility found!\n";
            cout << "  ID: " << normalizedID << "\n"; 
            if (count >= 1) cout << "  Name: " << fields[0] << "\n";
            if (count >= 2) cout << "  Type: " << fields[1] << "\n";
            if (count >= 3) cout << "  Location: " << fields[2] << "\n";
            if (count >= 4) cout << "  GPS: (" << fields[3] << ", " << fields[4] << ")\n";
        }
        else {
            cout << "Facility not found!\n";
        }
    }
    void listFacilitiesByType(string facilityType) {
        cout << "\n=== All " << facilityType << " Facilities ===\n";
        string normalizedType = toUpperCase(facilityType);  
        string facilityIDs = typeIndex.search(normalizedType);  

        if (facilityIDs == "") {
            cout << "No facilities of this type found!\n";
            return;
        }

        string ids[50];
        int count = 0;
        splitString(facilityIDs, ',', ids, count);

        cout << "Found " << count << " facility(ies):\n\n";

        for (int i = 0; i < count; i++) {
            string facilityData = facilityRegistry.search(ids[i]);
            if (facilityData != "") {
                string fields[10];
                int fieldCount = 0;
                splitString(facilityData, '|', fields, fieldCount);

                cout << (i + 1) << ". " << fields[0] << "\n";
                if (fieldCount >= 3) cout << "   Location: " << fields[2] << "\n";
                cout << "\n";
            }
        }
    }
    void findshortestpath(string from, string to) {
        cout << "Finding shortest path from:" << from << " to:" << to << endl;
        cityGraph->dijkstra(from, to);

    }
    void displayFacilityNetwork() {
        cout << "\n=== Public Facilities Network (Graph) ===\n";
        cityGraph->displayByType("FACILITY");
        cout << "\nTotal facilities: " << cityGraph->getVertexCount() << "\n";
    }



#endif
};
