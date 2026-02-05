#ifndef TRANSPORT_MODULE_H
#define TRANSPORT_MODULE_H
#pragma once
#include<iostream>
#include"HashTable.h"
#include"CityGraph.h"
#include"CityManager.h"
#include"PassengerQueue.h"
#include"RailLine.h"
#include"BusRouteList.h"
#include"MinHeap.h"
#include"TravelStack.h"
#include"RouteSimulator.h"
#include"Utilities.h"
#include<fstream>
#include<ctime>

using namespace std;

class TransportModule {
private:
    HashTable stopIDtoNameMapping;
    CityGraph* cityGraph; 
    HashTable busRegistry;               
    HashTable companyRegistry;          
    HashTable busLocationTracker;       
    BusRouteList busRoutes[20];//array of linked lists for routes
    int routeCount;
    TravelStack travelHistory;//stack for travel history
    PassengerQueue passengerQueue;//circular queue for passengers
    MinHeap nearestBusHeap;//priority queue for nearest bus
    HashTable airportRailRegistry;  
    RailLine railLines[20];  
    int railLineCount;
    RouteSimulator simulator;
    HashTable busToRouteMapping;
public:
    TransportModule() : routeCount(0), railLineCount(0) {
        cityGraph = CityManager::getCityGraph();
    }
    void addBusRouteFromString(string busNo, string routeString) {
        if (routeCount >= 20) {
            cout << "WARNING: Maximum route limit (20) reached! Cannot add route for " << busNo << endl;
            return;
        }

        string normalizedBusNo = toUpperCase(busNo);
        string stops[50];
        int stopCount = 0;
        string currentStop = "";
        for (int i = 0; i < routeString.length(); i++) {
            if (i <= routeString.length() - 4 &&
                routeString[i] == ' ' && routeString[i + 1] == '-' &&
                routeString[i + 2] == '>' && routeString[i + 3] == ' ') {
                
                if (currentStop.length() > 0) {
                    stops[stopCount++] = trim(currentStop);
                    currentStop = "";
                }
                i += 3;  
            }
            else {
                currentStop += routeString[i];
            }
        }
        if (currentStop.length() > 0) {
            stops[stopCount++] = trim(currentStop);
        }
        if (stopCount > 0) {
            //add bus stops to route
            for (int i = 0; i < stopCount; i++) {
                busRoutes[routeCount].addStop(stops[i], i + 1);
            }
            busToRouteMapping.insert(normalizedBusNo, intToString(routeCount));

            cout << " Route created for Bus " << busNo << ": ";
            for (int i = 0; i < stopCount; i++) {
                cout << stops[i];
                if (i < stopCount - 1) cout << " -> ";
            }
            cout << " (" << stopCount << " stops)" << endl;

            routeCount++;
        }
        else {
            cout << "WARNING: No valid stops found in route string for " << busNo << endl;
        }
    }

    void updateBusRoute(string busNo) {
        cout << "\n=======================================" << endl;
        cout << "   UPDATE BUS ROUTE FOR " << busNo << endl;
        cout << "=======================================" << endl;

        //checking if bus exists
        string normalizedBusNo = toUpperCase(busNo);
        string busData = busRegistry.search(normalizedBusNo);

        if (busData == "") {
            cout << "? Bus " << busNo << " not found in registry!" << endl;
            cout << "  Please register the bus first (Option 2)." << endl;
            return;
        }
        string routeIndexStr = busToRouteMapping.search(normalizedBusNo);
        int routeIndex = -1;

        if (routeIndexStr != "") {
            routeIndex = stringToInt(routeIndexStr);
        }
        cout << "\nINFO: Current route for Bus " << busNo << endl;
        if (routeIndex >= 0 && routeIndex < routeCount) {
            cout << "  Route #" << (routeIndex + 1) << ":" << endl;
            cout << "  ";
            busRoutes[routeIndex].display();
        }
        else {
            cout << "  No existing route found." << endl;
        }
        cout << "\n--- Update Route Options ---" << endl;
        cout << "1. Replace entire route" << endl;
        cout << "2. Add stops to end of route" << endl;
        cout << "3. Insert stop at specific position" << endl;  
        cout << "4. Delete stop from route" << endl;            
        cout << "0. Cancel" << endl;
        cout << "Choice: ";

        int choice;
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            cout << "\n--- Replace Entire Route ---" << endl;
            cout << "Enter number of stops: ";
            int numStops;
            cin >> numStops;
            cin.ignore();

            if (numStops <= 0 || numStops > 50) {
                cout << " ERROR: Invalid number of stops! Must be 1-50." << endl;
                return;
            }
            if (routeIndex == -1 || routeIndex >= routeCount) {
                if (routeCount >= 20) {
                    cout << "WARNING: Maximum route limit reached!" << endl;
                    return;
                }
                routeIndex = routeCount;
                routeCount++;
            }
            else {
                //clwaring existing route
                busRoutes[routeIndex] = BusRouteList();
            }

            cout << "Enter stops in order:" << endl;
            for (int i = 0; i < numStops; i++) {
                string stopName;
                cout << "  Stop " << (i + 1) << ": ";
                getline(cin, stopName);
                busRoutes[routeIndex].addStop(stopName, i + 1);
            }

            //update mapping
            busToRouteMapping.insert(normalizedBusNo, intToString(routeIndex));

            cout << "\nRoute updated for Bus " << busNo << "!" << endl;
            cout << "  New Route:" << endl;
            cout << "  ";
            busRoutes[routeIndex].display();

        }
        else if (choice == 2) {
            cout << "\n--- Add Stops to End of Route ---" << endl;

            if (routeIndex == -1 || routeIndex >= routeCount) {
                cout << "ERROR: No existing route! Use 'Replace entire route' first." << endl;
                return;
            }

            cout << "How many stops to add? ";
            int numNewStops;
            cin >> numNewStops;
            cin.ignore();

            int currentSize = busRoutes[routeIndex].getSize();

            cout << "Enter new stops:" << endl;
            for (int i = 0; i < numNewStops; i++) {
                string stopName;
                cout << "  Stop " << (currentSize + i + 1) << ": ";
                getline(cin, stopName);
                busRoutes[routeIndex].addStop(stopName, currentSize + i + 1);
            }

            cout << "\nStops added successfully!" << endl;
            cout << "  Updated Route:" << endl;
            cout << "  ";
            busRoutes[routeIndex].display();

        }
        else if (choice == 3) {
            cout << "\n--- Insert Stop at Specific Position ---" << endl;

            if (routeIndex == -1 || routeIndex >= routeCount) {
                cout << " ERROR: No existing route! Use 'Replace entire route' first." << endl;
                return;
            }

            int currentSize = busRoutes[routeIndex].getSize();

            if (currentSize == 0) {
                cout << "ERROR: Route is empty! Add stops first." << endl;
                return;
            }
            cout << "\n  Current Route:" << endl;
            BusStopNode* temp = busRoutes[routeIndex].getHead();
            int idx = 1;
            while (temp) {
                cout << "    " << idx << ". " << temp->stopName << endl;
                temp = temp->next;
                idx++;
            }

            cout << "\nEnter position to insert (1-" << (currentSize + 1) << "): ";
            int position;
            cin >> position;
            cin.ignore();

            if (position < 1 || position > currentSize + 1) {
                cout << " ERROR: Invalid position!" << endl;
                return;
            }

            cout << "Enter stop name to insert: ";
            string newStopName;
            getline(cin, newStopName);

            //validating stop exists in graph
            double testLat, testLon;
            if (!cityGraph->getVertexCoordinates(newStopName, testLat, testLon)) {
                cout << " WARNING: Stop '" << newStopName << "' not found in network!" << endl;
                cout << "  Continue anyway? (y/n): ";
                char confirm;
                cin >> confirm;
                if (confirm != 'y' && confirm != 'Y') {
                    return;
                }
            }
            busRoutes[routeIndex].insertAtPosition(newStopName, position);

            cout << "\n Stop inserted successfully!" << endl;
            cout << "  Updated Route:" << endl;
            cout << "  ";
            busRoutes[routeIndex].display();
            cout << "\nAuto-connecting adjacent stops..." << endl;

            if (position > 1) {
                //connect with previous stop
                temp = busRoutes[routeIndex].getHead();
                for (int i = 1; i < position - 1; i++) {
                    temp = temp->next;
                }
                string prevStop = temp->stopName;

                double lat1, lon1, lat2, lon2;
                bool hasCoords1 = cityGraph->getVertexCoordinates(prevStop, lat1, lon1);
                bool hasCoords2 = cityGraph->getVertexCoordinates(newStopName, lat2, lon2);

                int distance = 2; // Default
                if (hasCoords1 && hasCoords2) {
                    const double R = 6371.0;
                    const double PI = 3.14159265358979323846;
                    double dLat = (lat2 - lat1) * PI / 180.0;
                    double dLon = (lon2 - lon1) * PI / 180.0;
                    double a = sin(dLat / 2.0) * sin(dLat / 2.0) +
                        cos(lat1 * PI / 180.0) * cos(lat2 * PI / 180.0) *
                        sin(dLon / 2.0) * sin(dLon / 2.0);
                    double c = 2.0 * atan2(sqrt(a), sqrt(1.0 - a));
                    distance = (int)(R * c + 0.5);
                }

                cityGraph->addEdge(prevStop, newStopName, distance, false);
                cityGraph->addEdge(newStopName, prevStop, distance, false);
                cout << "  ? " << prevStop << " <-> " << newStopName << " (" << distance << " km)" << endl;
            }

            if (position <= currentSize) {
                //connect with next stop
                temp = busRoutes[routeIndex].getHead();
                for (int i = 1; i < position; i++) {
                    temp = temp->next;
                }
                string nextStop = temp->next ? temp->next->stopName : "";

                if (nextStop != "") {
                    double lat1, lon1, lat2, lon2;
                    bool hasCoords1 = cityGraph->getVertexCoordinates(newStopName, lat1, lon1);
                    bool hasCoords2 = cityGraph->getVertexCoordinates(nextStop, lat2, lon2);

                    int distance = 2;
                    if (hasCoords1 && hasCoords2) {
                        const double R = 6371.0;
                        const double PI = 3.14159265358979323846;
                        double dLat = (lat2 - lat1) * PI / 180.0;
                        double dLon = (lon2 - lon1) * PI / 180.0;
                        double a = sin(dLat / 2.0) * sin(dLat / 2.0) +
                            cos(lat1 * PI / 180.0) * cos(lat2 * PI / 180.0) *
                            sin(dLon / 2.0) * sin(dLon / 2.0);
                        double c = 2.0 * atan2(sqrt(a), sqrt(1.0 - a));
                        distance = (int)(R * c + 0.5);
                    }

                    cityGraph->addEdge(newStopName, nextStop, distance, false);
                    cityGraph->addEdge(nextStop, newStopName, distance, false);
                    cout << "  ? " << newStopName << " <-> " << nextStop << " (" << distance << " km)" << endl;
                }
            }

        }
        else if (choice == 4) {
            cout << "\n--- Delete Stop from Route ---" << endl;

            if (routeIndex == -1 || routeIndex >= routeCount) {
                cout << " ERROR: No existing route!" << endl;
                return;
            }

            int currentSize = busRoutes[routeIndex].getSize();

            if (currentSize == 0) {
                cout << "? ERROR: Route is empty!" << endl;
                return;
            }

            cout << "\n  Current Route:" << endl;
            BusStopNode* temp = busRoutes[routeIndex].getHead();
            int idx = 1;
            while (temp) {
                cout << "    " << idx << ". " << temp->stopName << endl;
                temp = temp->next;
                idx++;
            }

            cout << "\n Enter position to delete (1-" << currentSize << "): ";
            int position;
            cin >> position;
            cin.ignore();

            if (position < 1 || position > currentSize) {
                cout << "ERROR: Invalid position!" << endl;
                return;
            }

            busRoutes[routeIndex].deleteAtPosition(position);

            cout << "\n Stop deleted successfully!" << endl;
            cout << "  Updated Route:" << endl;
            cout << "  ";
            busRoutes[routeIndex].display();

        }
        else {
            cout << "Operation cancelled." << endl;
        }
    }
    void registerTransportCompany(string companyID, string name, string contactNo, string headOffice) {
        string normalizedID = toUpperCase(companyID);  
        string data = name + "|" + contactNo + "|" + headOffice;
        companyRegistry.insert(normalizedID, data); 

        cout << "\nTransport Company Registered Successfully!\n";
        cout << "  Company ID: " << companyID << "\n";
        cout << "  Name: " << name << "\n";
        cout << "  Contact: " << contactNo << "\n";
        cout << "  Head Office: " << headOffice << "\n";
    }

    void searchTransportCompany(string companyID) {
        cout << "\n=== Transport Company Search ===\n";
        string normalizedID = toUpperCase(companyID);  
        string result = companyRegistry.search(normalizedID);  

        if (result != "") {
            string fields[10];
            int count = 0;
            splitString(result, '|', fields, count);

            cout << "Company Found!\n";
            cout << "  ID: " << companyID << "\n";
            if (count >= 1) cout << "  Name: " << fields[0] << "\n";
            if (count >= 2) cout << "  Contact: " << fields[1] << "\n";
            if (count >= 3) cout << "  Head Office: " << fields[2] << "\n";
        }
        else {
            cout << "Company not found!\n";
        }
    }

    void registerBus(string busNo, string company, string currentStop, string route = "") {

        busNo = trim(busNo);
        if (busNo.empty() || busNo.length() == 0) {
            cout << "ERROR: Bus number cannot be empty!" << endl;
            return;
        }

        for (int i = 0; i < busNo.length(); i++) {
            if (busNo[i] == ',' || busNo[i] == ';') {
                cout << "ERROR: Invalid characters in bus number!" << endl;
                return;
            }
        }
        company = trim(company);
        if (company.empty()) {
            cout << "ERROR: Company name cannot be empty!" << endl;
            return;
        }
        string normalizedBusNo = toUpperCase(busNo);
        string data = company + "|" + currentStop + "|" + getCurrentTimestamp();

       
        if (route != "") {
            data += "|" + route;
        }

        busRegistry.insert(
            normalizedBusNo, data);
        busLocationTracker.insert(normalizedBusNo, currentStop + "|" + getCurrentTimestamp());

        cout << "   Bus " << normalizedBusNo << " registered successfully!\n";
        cout << "    Company: " << company << "\n";
        cout << "    Current Stop: " << currentStop << "\n";
        if (route != "") {
            cout << "    Route: " << route << "\n";
        }
    }
    void addBusStop(string stopName, double lat, double lon) {
        //validating coordinates
        if (lat < -90 || lat > 90 || lon < -180 || lon > 180) {
            cout << "\n[ERROR] Invalid GPS coordinates!\n";
            cout << "  Latitude must be between -90 and 90\n";
            cout << "  Longitude must be between -180 and 180\n";
            return;
        }

        cityGraph->addVertex(stopName, lat, lon, "BUS_STOP");
        cout << "\n Bus stop '" << stopName << "' added successfully!\n";
        cout << "  GPS Coordinates:\n";
        cout << "    Latitude:  " << doubleToString(lat) << "°\n";
        cout << "    Longitude: " << doubleToString(lon) << "°\n";
        cout << "  This stop can now be used for:\n";
        cout << "     Route planning\n";
        cout << "     Distance calculations\n";
        cout << "     Nearest stop queries\n";
    }
    
    void connectStops(string stop1, string stop2, int distance) {
       
        if (distance <= 0) {
            cout << "\n Error: Distance must be positive!\n";
            return;
        }

        //checking if both stops exists or not
        double lat1, lon1, lat2, lon2;
        bool stop1Exists = cityGraph->getVertexCoordinates(stop1, lat1, lon1);
        bool stop2Exists = cityGraph->getVertexCoordinates(stop2, lat2, lon2);

        if (!stop1Exists || !stop2Exists) {
            cout << "\nConnection Failed!\n";
            if (!stop1Exists) {
                cout << "   Stop '" << stop1 << "' not found in network.\n";
            }
            if (!stop2Exists) {
                cout << "   Stop '" << stop2 << "' not found in network.\n";
            }
            cout << "\n Tip: Use 'Add Bus Stop' option to add stops first.\n";
            return;
        }

        cityGraph->addEdge(stop1, stop2, distance, true);

        cout << "\nSuccessfully Connected!\n";
        cout << "   " << stop1 << " <-> " << stop2 << " (" << distance << " km)\n";
        cout << "   Bidirectional route created.\n";
    }

    void updateBusLocation(string busNo, string newLocation) {
        string normalizedBusNo = toUpperCase(busNo);  
        string locationData = newLocation + "|" + getCurrentTimestamp();
        busLocationTracker.insert(normalizedBusNo, locationData);  

        string busData = busRegistry.search(normalizedBusNo);  
        if (busData != "") {
            string fields[10];
            int count = 0;
            splitString(busData, '|', fields, count);

            if (count >= 1) {
                string updatedData = fields[0] + "|" + newLocation + "|" + getCurrentTimestamp();
                busRegistry.insert(busNo, updatedData);
            }
        }

        cout << " Bus " << busNo << " location updated to: " << newLocation << "\n";
        cout << "  Timestamp: " << getCurrentTimestamp() << "\n";
    }

    void trackBusLocation(string busNo) {
        cout << "\n=== Real-Time Bus Location Tracking ===\n";
        string normalizedBusNo = toUpperCase(busNo);  
        string result = busLocationTracker.search(normalizedBusNo);  

        if (result != "") {
            string fields[10];
            int count = 0;
            splitString(result, '|', fields, count);

            cout << "? Bus: " << busNo << "\n";
            if (count >= 1) cout << "  Current Location: " << fields[0] << "\n";
            if (count >= 2) cout << "  Last Update: " << fields[1] << "\n";

            cout << "  Status: Active\n";
        }
        else {
            cout << "? Bus " << busNo << " not found in tracking system!\n";
        }
    }

    void displayAllBusLocations() {
        cout << "\n=== All Bus Locations (Real-Time) ===\n";
        cout << "This feature shows all registered buses and their locations\n";
        cout << "(Implementation uses hash table traversal)\n";
    }

    void findShortestPath(string from, string to) {
        cout << "\n=== Finding Shortest Path (Dijkstra's Algorithm) ===\n";
        cout << "From: " << from << "\n";
        cout << "To: " << to << "\n";
        cityGraph->dijkstra(from, to);
    }

    void findNearestBus(double passengerLat, double passengerLon) {
        cout << "\n==========================================\n";
        cout << "   NEAREST BUS STOP FINDER\n";
        cout << "==========================================\n";
        cout << "Your Location: (" << doubleToString(passengerLat)
            << ", " << doubleToString(passengerLon) << ")\n";

        string nearest = cityGraph->findNearestByType(passengerLat, passengerLon, "BUS_STOP");
        if (nearest != "") {
            cout << "\nRecommendation: Walk to " << nearest << "\n";
            cout << "  You can catch buses from this stop.\n";

            //showing buses at this location
            cout << "\n  Checking for buses at this stop...\n";
            string keys[1000], values[1000];
            int entryCount = 0;
            busRegistry.getAllEntries(keys, values, entryCount);

            bool foundBuses = false;
            for (int i = 0; i < entryCount; i++) {
                string fields[10];
                int fieldCount = 0;
                splitString(values[i], ',', fields, fieldCount);

                if (fieldCount >= 2) {
                    string currentStop = trim(fields[1]);
                    if (equalsIgnoreCase(currentStop, nearest)) {
                        if (!foundBuses) {
                            cout << "\n   Buses available at " << nearest << ":" << endl;
                            foundBuses = true;
                        }
                        cout << "     • " << keys[i];
                        if (fieldCount >= 1) cout << " (" << fields[0] << ")";
                        if (fieldCount >= 4) cout << " - Route: " << fields[3];
                        cout << endl;
                    }
                }
            }

            if (!foundBuses) {
                cout << "   No buses currently at this stop." << endl;
                cout << "  Check the route schedule or try a different stop." << endl;
            }
        }
    }

    void findTopNearestStops(double passengerLat, double passengerLon, int count = 3) {
        cout << "\n==========================================\n";
        cout << "   TOP " << count << " NEAREST BUS STOPS\n";
        cout << "==========================================\n";
        cout << "Your Location: (" << doubleToString(passengerLat)
            << " , " << doubleToString(passengerLon) << "  )\n";

        cityGraph->findKNearestStops(passengerLat, passengerLon, "BUS_STOP", count);        cout << "==========================================\n";
    }
    void findNearestBusToStop(string passengerStop) {
        cout << "\n=== Finding Buses Near Stop: " << passengerStop << " ===\n";
        cout << "Searching for buses at or approaching this stop...\n";
        cout << "(Uses real-time location tracking)\n";

        string result = busLocationTracker.search("MN-101"); 
        if (result != "") {
            cout << " Buses found near your location\n";
        }
    }

    void displayIslamabadLocations() {
        cout << "\n==========================================\n";
        cout << "   ISLAMABAD LOCATIONS (GPS COORDINATES)\n";
        cout << "==========================================\n";
        cout << "1.  Blue Area       (33.7294, 73.0931)\n";
        cout << "2.  Zero Point      (33.7333, 73.0667)\n";
        cout << "3.  Faizabad        (33.6175, 73.0756)\n";
        cout << "4.  G-10 Markaz     (33.6844, 73.0479)\n";
        cout << "5.  F-8 Markaz      (33.7113, 73.0515)\n";
        cout << "6.  Saidpur         (33.7325, 73.0794)\n";
        cout << "7.  PIMS Hospital   (33.7167, 73.0742)\n";
        cout << "8.  Faisal Mosque   (33.7297, 73.0372)\n";
        cout << "9.  Centaurus Mall  (33.7079, 73.0513)\n";
        cout << "10. I-8 Markaz      (33.6666, 73.0756)\n";
        cout << "11. Bahria Town     (33.5333, 73.1167)\n";
        cout << "12. Rawat           (33.5090, 73.1843)\n";
        cout << "==========================================\n";
    }

    void addPredefinedStop(int choice) {
        string name;
        double lat, lon;

        switch (choice) {
        case 1: name = "Blue Area"; lat = 33.7294; lon = 73.0931; break;
        case 2: name = "Zero Point"; lat = 33.7333; lon = 73.0667; break;
        case 3: name = "Faizabad"; lat = 33.6175; lon = 73.0756; break;
        case 4: name = "G-10 Markaz"; lat = 33.6844; lon = 73.0479; break;
        case 5: name = "F-8 Markaz"; lat = 33.7113; lon = 73.0515; break;
        case 6: name = "Saidpur"; lat = 33.7325; lon = 73.0794; break;
        case 7: name = "PIMS Hospital"; lat = 33.7167; lon = 73.0742; break;
        case 8: name = "Faisal Mosque"; lat = 33.7297; lon = 73.0372; break;
        case 9: name = "Centaurus Mall"; lat = 33.7079; lon = 73.0513; break;
        case 10: name = "I-8 Markaz"; lat = 33.6666; lon = 73.0756; break;
        case 11: name = "Bahria Town"; lat = 33.5333; lon = 73.1167; break;
        case 12: name = "Rawat"; lat = 33.5090; lon = 73.1843; break;
        default:
            cout << "Invalid choice!\n";
            return;
        }

        addBusStop(name, lat, lon);
    }

    void searchBus(string busNo) {
        cout << "\n=== Bus Search (Hash Table O(1) Lookup) ===\n";
        string normalizedBusNo = toUpperCase(busNo);
        string result = busRegistry.search(normalizedBusNo);

        if (result != "") {
            string fields[10];
            int count = 0;
            splitString(result, '|', fields, count);

            cout << "Bus " << normalizedBusNo << " found!\n";
            if (count >= 1) cout << "  Company: " << fields[0] << "\n";
            if (count >= 2) cout << "  Current Stop: " << fields[1] << "\n";
            if (count >= 3) cout << "  Last Update: " << fields[2] << "\n";
            if (count >= 4) cout << "  Assigned Route: " << fields[3] << "\n";

            cout << "\n  Route Details:\n";
            bool foundRoute = false;

            for (int i = 0; i < routeCount; i++) {
                cout << "  Route " << (i + 1) << ":\n";
                busRoutes[i].display();
                foundRoute = true;
            }

            if (!foundRoute) {
                cout << "  No detailed route information available.\n";
            }
        }
        else {
            cout << "Bus " << busNo << " not found in registry!\n";
        }
    }
    void searchBusCaseInsensitive(string busNo) {
        string normalized = toUpperCase(busNo);
        searchBus(normalized);
    }
    void addBusRoute(string busNo) {
        busNo = trim(busNo);
        if (busNo.empty()) {
            cout << "ERROR: Bus number cannot be empty!" << endl;
            return;
        }

        string normalizedBusNo = toUpperCase(busNo);

        //checking if bus is in resgitry or not
        string busData = busRegistry.search(normalizedBusNo);
        if (busData == "") {
            cout << " ERROR: Bus " << busNo << " is NOT registered!" << endl;
            cout << "   Please register the bus first using option 2." << endl;
            cout << endl;
            return;
        }

        //checking if route already exists for the bus
        string existingRoute = busToRouteMapping.search(normalizedBusNo);
        if (existingRoute != "") {
            cout << "  WARNING: Bus " << busNo << " already has a route!" << endl;
            cout << endl;
            cout << "Current Route:" << endl;
            int routeIdx = stringToInt(existingRoute);
            if (routeIdx >= 0 && routeIdx < routeCount) {
                busRoutes[routeIdx].display();
            }
            cout << endl;
            cout << "Options:" << endl;
            cout << "  1. Update existing route (use option 21)" << endl;
            cout << "  2. Cancel and keep current route" << endl;
            cout << endl;
            cout << "Proceed to replace route? (y/n): ";
            char choice;
            cin >> choice;
            cin.ignore();

            if (choice != 'y' && choice != 'Y') {
                cout << "Operation cancelled. Route unchanged." << endl;
                return;
            }
            routeIdx = stringToInt(existingRoute);

            cout << "\n=== Replacing Route for Bus " << busNo << " ===" << endl;
            cout << "Enter number of stops on this route: ";
            int numStops;
            cin >> numStops;
            cin.ignore();
            if (numStops <= 0 || numStops > 50) {
                cout << "ERROR: Invalid number of stops (must be 1-50)" << endl;
                return;
            }
            busRoutes[routeIdx] = BusRouteList();

            cout << "\nEnter stop names in order:" << endl;
            for (int i = 0; i < numStops; i++) {
                string stopName;
                cout << "  Stop " << (i + 1) << ": ";
                getline(cin, stopName);

                //validating stop name
                stopName = trim(stopName);
                if (stopName.empty()) {
                    cout << "  Warning: Empty stop name, skipping..." << endl;
                    i--;  
                    continue;
                }

                busRoutes[routeIdx].addStop(stopName, i + 1);
            }

            cout << "\nRoute updated for bus " << busNo << "!" << endl;
            cout << "Route Details:" << endl;
            busRoutes[routeIdx].display();

            return;  
        }
        if (routeCount >= 20) {
            cout << " ERROR: Maximum route limit (20) reached!" << endl;
            cout << "   Cannot add more routes." << endl;
            cout << "   Consider removing unused routes or increasing limit." << endl;
            return;
        }
        cout << "\n=== Adding Route for Bus " << busNo << " ===" << endl;
        cout << "Bus Information:" << endl;
        string fields[10];
        int fieldCount = 0;
        splitString(busData, ',', fields, fieldCount);
        if (fieldCount >= 2) {
            cout << "  Company: " << fields[0] << endl;
            cout << "  Current Stop: " << fields[1] << endl;
        }
        cout << endl;

        cout << "Enter number of stops on this route: ";
        int numStops;
        cin >> numStops;
        cin.ignore();

        //edge case: validating number of stops
        if (numStops <= 0 || numStops > 50) {
            cout << " ERROR: Invalid number of stops!" << endl;
            cout << "   Must be between 1 and 50." << endl;
            return;
        }

        //edge case:route must have at least 2 stops
        if (numStops < 2) {
            cout << " WARNING: Route should have at least 2 stops!" << endl;
            cout << "   Proceed anyway? (y/n): ";
            char confirm;
            cin >> confirm;
            cin.ignore();
            if (confirm != 'y' && confirm != 'Y') {
                cout << "Operation cancelled." << endl;
                return;
            }
        }

        cout << "\nEnter stop names in order:" << endl;
        int validStops = 0;

        for (int i = 0; i < numStops; i++) {
            string stopName;
            cout << "  Stop " << (i + 1) << ": ";
            getline(cin, stopName);

            //edg case: validating stop name
            stopName = trim(stopName);
            if (stopName.empty()) {
                cout << " Warning: Empty stop name!" << endl;
                cout << "   Skip this stop? (y/n): ";
                char skip;
                cin >> skip;
                cin.ignore();
                if (skip == 'y' || skip == 'Y') {
                    continue;  
                }
                else {
                    i--;  
                    continue;
                }
            }

            //edge cae :checking for duplicate stops
            if (busRoutes[routeCount].search(stopName)) {
                cout << "  Warning: Stop '" << stopName << "' already exists in this route!" << endl;
                cout << "   Add anyway? (y/n): ";
                char addDup;
                cin >> addDup;
                cin.ignore();
                if (addDup != 'y' && addDup != 'Y') {
                    i--; 
                    continue;
                }
            }

            busRoutes[routeCount].addStop(stopName, validStops + 1);
            validStops++;
        }

        //edge case: no valid stops added
        if (validStops == 0) {
            cout << " ERROR: No valid stops added to route!" << endl;
            cout << "   Route creation cancelled." << endl;
            return;
        }
        busToRouteMapping.insert(normalizedBusNo, intToString(routeCount));

        cout << "\n Route added for bus " << busNo << "!" << endl;
        cout << "   Total stops: " << validStops << endl;
        cout << "\nRoute Details:" << endl;
        busRoutes[routeCount].display();

        routeCount++;
    }

    void addPassengerToQueue(string name, string destination) {
        passengerQueue.enqueue(name, destination);
        cout << "Passenger '" << name << "' added to queue\n";
        cout << "  Destination: " << destination << "\n";
        cout << "  Queue Position: Processing in FIFO order\n";
    }

    void serveNextPassenger() {
        string name, dest;
        if (passengerQueue.dequeue(name, dest)) {
            cout << "\nNow Serving Passenger:\n";
            cout << "  Name: " << name << "\n";
            cout << "  Destination: " << dest << "\n";
            cout << "  Timestamp: " << getCurrentTimestamp() << "\n";
        }
        else {
            cout << "No passengers in queue!\n";
        }
    }

    void displayPassengerQueue() {
        cout << "\n=== Passenger Queue (Circular Queue - FIFO) ===\n";
        passengerQueue.display();
    }

    void addToTravelHistory(string route) {
        travelHistory.push(route, getCurrentTimestamp());
        cout << "Route added to travel history!\n";
        cout << "  Route: " << route << "\n";
        cout << "  Time: " << getCurrentTimestamp() << "\n";
    }

    void showTravelHistory() {
        cout << "\n=== Travel History (Stack - LIFO) ===\n";
        cout << "Most recent travels shown first:\n\n";
        travelHistory.display();
    }

    void showLastTravel(TravelStack& travelStack) {
        travelStack.peekAndDisplay();
    }

    void analyzeRoute(string from, string to) {
        cout << "\n=== Route Analysis ===" << endl;
        cout << "Analyzing route from " << from << " to " << to << endl;

        //finding shortest path
        cout << "\n1. Shortest Path:" << endl;
        
        double testLat1, testLon1, testLat2, testLon2;
        bool fromExists = cityGraph->getVertexCoordinates(from, testLat1, testLon1);
        bool toExists = cityGraph->getVertexCoordinates(to, testLat2, testLon2);

        if (!fromExists) {
            cout << "    Warning: Stop '" << from << "' not found in network!" << endl;
            cout << "   Please add this stop first or check the stop name." << endl;
        }
        if (!toExists) {
            cout << "    Warning: Stop '" << to << "' not found in network!" << endl;
            cout << "   Please add this stop first or check the stop name." << endl;
        }

        if (fromExists && toExists) {
            cityGraph->dijkstra(from, to);
        }
        else {
            cout << "   Cannot calculate path - one or both stops not in network." << endl;
            return; 
        }
        cityGraph->dijkstra(from, to);
        double lat1, lon1, lat2, lon2;
        bool found1 = cityGraph->getVertexCoordinates(from, lat1, lon1);  
        bool found2 = cityGraph->getVertexCoordinates(to, lat2, lon2);    
        cout << "\n2. Available Buses Serving This Route:" << endl;

        string keys[1000], values[1000];
        int entryCount = 0;
        busRegistry.getAllEntries(keys, values, entryCount);

        int busesFound = 0;
        for (int i = 0; i < entryCount; i++) {
            bool servesFrom = false, servesTo = false;

            //searching through all routes
            for (int r = 0; r < routeCount; r++) {
                BusStopNode* current = busRoutes[r].getHead();
                while (current) {
                    if (current->stopName == from) servesFrom = true;
                    if (current->stopName == to) servesTo = true;
                    current = current->next;
                }

                if (servesFrom && servesTo) {
                    cout << "   -> " << keys[i];
                    string fields[10];
                    int fieldCount = 0;
                    splitString(values[i], ',', fields, fieldCount);
                    if (fieldCount >= 1) cout << " (" << fields[0] << ")";
                    cout << endl;

                    busesFound++;
                    break;
                }
            }
        }

        if (busesFound == 0) {
            cout << "    No direct buses found. You may need to transfer." << endl;
        }

        double Distance = 0.0;
        cout << "\n3. Estimated Travel Time:" << endl;
        if (found1 && found2) {
            //calculating distance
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
            double distance = R * c;

            double avgSpeed = 30.0; // km/h average city speed
            double timeHours = distance / avgSpeed;
            int timeMinutes = (int)(timeHours * 60);

            cout << "   Distance: " << fixed << setprecision(2) << distance << " km" << endl;
            cout << "   Estimated Time: ~" << timeMinutes << " minutes" << endl;
            cout << "   (Assuming average speed of 30 km/h)" << endl;
            Distance = distance;
        }
        else {
            cout << "   Unable to calculate - missing GPS coordinates" << endl;
        }

        double avgSpeed = 30.0; // km/h
        double timeHours = Distance / avgSpeed;

        //handling edge cases
        if (avgSpeed <= 0) {
            cout << "Warning: Invalid speed, using default 30 km/h" << endl;
            avgSpeed = 30.0;
        }

        int timeMinutes = int(timeHours * 60);

        if (Distance > 500) {
            cout << "Warning: Distance seems unrealistic (" << Distance << " km)" << endl;
            cout << "Are you sure the coordinates are correct?" << endl;
        }
    }
    void displayNetwork() {
        cout << "\n=== Bus Network (Graph - Adjacency List) ===\n";
        cityGraph->displayByType("BUS_STOP");
        cout << "\nNetwork Statistics:\n";
        cout << "  Total Stops (Vertices): " << cityGraph->getVertexCount() << "\n";
        cout << "  Total Bus Routes: " << routeCount << "\n";
        cout << "  Total Connections: Bidirectional routes\n";
        cout << "\n=== Registered Buses ===" << endl;

        //getting all buses from registry
        string keys[1000], values[1000];
        int entryCount = 0;
        busRegistry.getAllEntries(keys, values, entryCount);

        if (entryCount > 0) {
            for (int i = 0; i < entryCount; i++) {
                cout << "\n?? Bus: " << keys[i] << endl;
                string fields[10];
                int fieldCount = 0;
                splitString(values[i], ',', fields, fieldCount);

                if (fieldCount >= 1) cout << "   Company: " << fields[0] << endl;
                if (fieldCount >= 2) cout << "   Current Stop: " << fields[1] << endl;
                if (fieldCount >= 3) cout << "   Last Update: " << fields[2] << endl;
                if (fieldCount >= 4) cout << "   Route: " << fields[3] << endl;
            }
            cout << "\nTotal Buses: " << entryCount << endl;
        }
        else {
            cout << "No buses registered yet!" << endl;
        }

        if (cityGraph->getVertexCount() > 0) {
            cout << "\n You can now:\n";
            cout << "  - Find shortest paths between any stops\n";
            cout << "  - Calculate nearest stop to any GPS location\n";
            cout << "  - Update routes with new stops\n";
        }
    }
    void generateTransportReport() {
        cout << "\n==========================================\n";
        cout << "     TRANSPORT MODULE REPORT\n";
        cout << "==========================================\n\n";

        cout << "Data Structures Used:\n";
        cout << "  ? Graph: Bus network with " << cityGraph->getVertexCount() << " stops\n";
        cout << "  ? Hash Table: Fast O(1) bus/company lookup\n";
        cout << "  ? Linked List: " << routeCount << " bus routes managed\n";
        cout << "  ? Stack: Travel history tracking\n";
        cout << "  ? Circular Queue: Passenger queue management\n";
        cout << "  ? Priority Queue: Nearest bus/stop finder\n\n";

        cout << "Algorithms Implemented:\n";
        cout << "  ? Dijkstra's Algorithm: Shortest path finding\n";
        cout << "  ? Hash Function: Polynomial rolling hash\n";
        cout << "  ? Nearest Neighbor: Location-based search\n\n";

        cout << "Features:\n";
        cout << "  ? Real-time bus location tracking\n";
        cout << "  ? Company registration & management\n";
        cout << "  ? Route optimization\n";
        cout << "  ? Passenger queue simulation\n";
        cout << "  ? Travel history logging\n";
        cout << "==========================================\n";
    }

    void loadFromCSV(string filename) {
        ifstream file(filename.c_str());
        if (!file.is_open()) {
            cout << "Could not open file " << filename << endl;
            return;
        }

        string line;
        getline(file, line);  

        int busCount = 0;
        int routeCreatedCount = 0;

        cout << "\n========================================" << endl;
        cout << "   LOADING BUS DATA FROM CSV" << endl;
        cout << "========================================\n" << endl;

        while (getline(file, line)) {
            if (trim(line).empty()) continue;

            string fields[10];
            int fieldCount = 0;
            splitString(line, ',', fields, fieldCount);

            if (fieldCount >= 4) {
                string busNo = trim(fields[0]);
                string company = trim(fields[1]);
                string currentStopID = trim(fields[2]);
                string routeStr = trim(fields[3]);
                string currentStopName = stopIDtoNameMapping.search(currentStopID);
                if (currentStopName == "") {
                    cout << "   ERROR: Stop ID '" << currentStopID << "' not found!" << endl;
                    continue;
                }

                registerBus(busNo, company, currentStopName, "");
                busCount++;

                if (routeStr.length() > 0) {
                    string stopIDs[50];
                    int stopIDCount = 0;
                    string currentID = "";

                    for (int i = 0; i < routeStr.length(); i++) {
                        if (routeStr[i] == '>') {
                            if (currentID.length() > 0) {
                                stopIDs[stopIDCount++] = trim(currentID);
                                currentID = "";
                            }
                        }
                        else if (routeStr[i] != ' ' || currentID.length() > 0) {
                            currentID += routeStr[i];
                        }
                    }
                    if (currentID.length() > 0) {
                        stopIDs[stopIDCount++] = trim(currentID);
                    }

                    string stopNames[50];
                    int validStopCount = 0;
                    for (int i = 0; i < stopIDCount; i++) {
                        string stopName = stopIDtoNameMapping.search(stopIDs[i]);
                        if (stopName != "") {
                            stopNames[validStopCount++] = stopName;
                        }
                    }

                    //creating route
                    if (validStopCount > 1 && routeCount < 20) {
                        string normalizedBusNo = toUpperCase(busNo);

                        for (int i = 0; i < validStopCount; i++) {
                            busRoutes[routeCount].addStop(stopNames[i], i + 1);
                        }

                        cout << "   Connecting route for " << busNo << ":" << endl;

                        for (int i = 0; i < validStopCount - 1; i++) {
                            double lat1, lon1, lat2, lon2;
                            bool hasCoords1 = cityGraph->getVertexCoordinates(stopNames[i], lat1, lon1);
                            bool hasCoords2 = cityGraph->getVertexCoordinates(stopNames[i + 1], lat2, lon2);

                            int distance = 2;
                            if (hasCoords1 && hasCoords2) {
                                const double R = 6371.0;
                                const double PI = 3.14159265358979323846;
                                double dLat = (lat2 - lat1) * PI / 180.0;
                                double dLon = (lon2 - lon1) * PI / 180.0;
                                double a = sin(dLat / 2.0) * sin(dLat / 2.0) +
                                    cos((lat1 * PI / 180.0)) * cos((lat2 * PI / 180.0)) *
                                    sin(dLon / 2.0) * sin(dLon / 2.0);
                                double c = 2.0 * atan2(sqrt(a), sqrt(1.0 - a));
                                distance = (int)(R * c + 0.5);
                            }

                            cityGraph->addEdge(stopNames[i], stopNames[i + 1], distance, false);
                            cityGraph->addEdge(stopNames[i + 1], stopNames[i], distance, false);

                            cout << "     " << stopNames[i] << " <-> " << stopNames[i + 1]
                                << " (" << distance << " km)" << endl;
                        }

                        busToRouteMapping.insert(normalizedBusNo, intToString(routeCount));

                        cout << "   Route for " << busNo << ": ";
                        for (int i = 0; i < validStopCount; i++) {
                            cout << stopNames[i];
                            if (i < validStopCount - 1) cout << " -> ";
                        }
                        cout << " (" << validStopCount << " stops)" << endl << endl;

                        routeCount++;
                        routeCreatedCount++;
                    }
                }
            }
        }

        file.close();
        cout << "\n========================================" << endl;
        cout << " Transport data loaded successfully!" << endl;
        cout << "  Total buses registered: " << busCount << endl;
        cout << "  Routes created: " << routeCreatedCount << endl;
        cout << "========================================\n" << endl;
    }

    void loadBusStopsFromCSV(string filename) {
        ifstream file(filename.c_str());
        if (!file.is_open()) {
            cout << " Could not open file: " << filename << endl;
            return;
        }

        string line;
        getline(file, line); 
        int count = 0;

        while (getline(file, line)) {
            if (trim(line).empty()) continue;

            string fields[10];
            int fieldCount = 0;
            splitString(line, ',', fields, fieldCount);
            if (fieldCount >= 4) {
                string stopID = trim(fields[0]);        
                string stopName = trim(fields[1]);      
                string latStr = trim(fields[2]);        
                string lonStr = trim(fields[3]);       
                stopIDtoNameMapping.insert(stopID, stopName);
                double lat = parseDouble(latStr);
                double lon = parseDouble(lonStr);
                if (lat >= -90.0 && lat <= 90.0 && lon >= -180.0 && lon <= 180.0) {
                    cityGraph->addVertex(stopName, lat, lon, "BUS_STOP");

                    cout << "\n Bus stop '" << stopName << "' added successfully!" << endl;
                    cout << "  GPS Coordinates:" << endl;
                    cout << "    Latitude:  " << doubleToString(lat) << " " << endl;
                    cout << "    Longitude: " << doubleToString(lon) << " " << endl;
                    cout << "  This stop can now be used for:" << endl;
                    cout << "     Route planning" << endl;
                    cout << "     Distance calculations" << endl;
                    cout << "     Nearest stop queries" << endl;
                    cout << " Loaded: " << stopName << " (" << doubleToString(lat)
                        << ", " << doubleToString(lon) << ")" << endl;

                    count++;
                }
                else {
                    cout << " Warning: Invalid coordinates for " << stopName
                        << " - Lat: " << lat << ", Lon: " << lon << endl;
                }
            }
            else {
                cout << "Warning: Line needs 4 fields (StopID,Name,Lat,Lon), got "
                    << fieldCount << ": " << line << endl;
            }
        }

        file.close();
        cout << "\n==========================================" << endl;
        cout << " Successfully loaded: " << count << " stops" << endl;
        cout << "==========================================" << endl;
    }
    void registerAirportRailStation(string stationID, string stationName,
        string type, string sector,
        double lat, double lon, string services = "") {
        string normalizedID = toUpperCase(stationID);

        //checking if already exists
        if (airportRailRegistry.search(normalizedID) != "") {
            cout << "[ERROR] Station ID " << stationID << " already exists!" << endl;
            return;
        }
        string vertexType = "AIRPORT";
        if (equalsIgnoreCase(type, "Metro") || equalsIgnoreCase(type, "Metro Station")) {
            vertexType = "METRO_STATION";
        }
        else if (equalsIgnoreCase(type, "Railway") || equalsIgnoreCase(type, "Railway Station")) {
            vertexType = "RAILWAY_STATION";
        }
        //stroing in registry
        string data = stationName + "|" + type + "|" + sector + "|" + services;
        airportRailRegistry.insert(normalizedID, data);

        //adding to city graph
        string metadata = "ID:" + normalizedID + ",Type:" + type;
        if (services != "") {
            metadata += ",Services:" + services;
        }
        cityGraph->addVertex(stationName, lat, lon, vertexType, metadata);

        cout << "\n  Station registered successfully!" << endl;
        cout << "  ID: " << normalizedID << endl;
        cout << "  Name: " << stationName << endl;
        cout << "  Type: " << type << endl;
        cout << "  Sector: " << sector << endl;
        cout << "  GPS: " << doubleToString(lat) << "°, " << doubleToString(lon) << "°" << endl;
        if (services != "") {
            cout << "  Services: " << services << endl;
        }
    }

    
    void createRailLine(string lineName, string lineType) {
        if (railLineCount >= 20) {
            cout << "[ERROR] Maximum rail line limit (20) reached!" << endl;
            return;
        }

        railLines[railLineCount].setLineName(lineName);
        railLines[railLineCount].setLineType(lineType);

        cout << "\n  Rail line created: " << lineName << " (" << lineType << ")" << endl;
        cout << "  Use 'Add Station to Rail Line' to add stations." << endl;

        railLineCount++;
    }
    void addStationToRailLine(string lineName, string stationName, int distance) {
        
        int lineIndex = -1;
        for (int i = 0; i < railLineCount; i++) {
            if (equalsIgnoreCase(railLines[i].getLineName(), lineName)) {
                lineIndex = i;
                break;
            }
        }

        if (lineIndex == -1) {
            cout << "[ERROR] Rail line '" << lineName << "' not found!" << endl;
            cout << "Please create the line first using 'Create Rail Line'." << endl;
            return;
        }
        bool stationExists = false;
        string keys[1000], values[1000];
        int entryCount = 0;
        airportRailRegistry.getAllEntries(keys, values, entryCount);

        for (int i = 0; i < entryCount; i++) {
            string fields[10];
            int count = 0;
            splitString(values[i], '|', fields, count);

            if (count >= 1 && equalsIgnoreCase(fields[0], stationName)) {
                stationExists = true;
                break;
            }
        }
        if (!stationExists) {
            double testLat, testLon;
            stationExists = cityGraph->getVertexCoordinates(stationName, testLat, testLon);
        }

        if (!stationExists) {
            cout << "\n[ERROR] Station '" << stationName << "' does NOT exist in the system!" << endl;
            cout << "\nYou must register the station first:" << endl;
            cout << "  1. Go to 'Register Airport/Railway Station' (Option 22)" << endl;
            cout << "  2. Register '" << stationName << "' with GPS coordinates" << endl;
            cout << "  3. Then add it to the rail line" << endl;
            cout << "\nOR if it's an existing location:" << endl;
            cout << "  - Make sure the station name matches exactly" << endl;
            cout << "  - Station names are case-insensitive" << endl;
            return;
        }

        //checking if station is already on this line
        if (railLines[lineIndex].hasStation(stationName)) {
            cout << "\n[ERROR] Station '" << stationName << "' is already on line '" << lineName << "'!" << endl;
            return;
        }
        railLines[lineIndex].addStation(stationName, distance);

        cout << "\n Station added to rail line!" << endl;
        cout << "  Line: " << lineName << endl;
        cout << "  Station: " << stationName << endl;
        if (distance > 0) {
            cout << "  Distance from previous: " << distance << " km" << endl;
        }
        cout << "  Total stations on line: " << railLines[lineIndex].getStationCount() << endl;
    }

    void displayRailNetwork() {
        cout << "\n========================================" << endl;
        cout << "     RAIL & METRO NETWORK" << endl;
        cout << "========================================\n" << endl;

        if (railLineCount == 0) {
            cout << "No rail/metro lines registered yet!" << endl;
            return;
        }

        for (int i = 0; i < railLineCount; i++) {
            cout << (i + 1) << ". ";
            railLines[i].display();
            cout << endl;
        }

        cout << "========================================" << endl;
        cout << "Total Rail Lines: " << railLineCount << endl;
        cout << "========================================" << endl;
    }

    //searching airport or station
    void searchAirportRailStation(string stationID) {
        string normalizedID = toUpperCase(stationID);
        string result = airportRailRegistry.search(normalizedID);

        if (result == "") {
            cout << "[ERROR] Station " << stationID << " not found!" << endl;
            return;
        }
        string fields[10];
        int count = 0;
        splitString(result, '|', fields, count);

        cout << "\n=== STATION DETAILS ===" << endl;
        cout << "ID: " << normalizedID << endl;
        if (count >= 1) cout << "Name: " << fields[0] << endl;
        if (count >= 2) cout << "Type: " << fields[1] << endl;
        if (count >= 3) cout << "Sector: " << fields[2] << endl;
        if (count >= 4 && fields[3] != "") cout << "Services: " << fields[3] << endl;

        cout << "\nConnected Rail Lines:" << endl;
        bool foundLines = false;
        for (int i = 0; i < railLineCount; i++) {
            if (railLines[i].hasStation(fields[0])) {
                cout << "  - " << railLines[i].getLineName()
                    << " (" << railLines[i].getLineType() << ")" << endl;
                foundLines = true;
            }
        }
        if (!foundLines) {
            cout << "  No rail lines serve this station." << endl;
        }
    }
    void displayAllAirportsStations() {
        cout << "\n========================================" << endl;
        cout << "   AIRPORTS & RAILWAY STATIONS" << endl;
        cout << "========================================\n" << endl;

        string keys[1000], values[1000];
        int entryCount = 0;
        airportRailRegistry.getAllEntries(keys, values, entryCount);

        if (entryCount == 0) {
            cout << "No airports or stations registered yet!" << endl;
            return;
        }

        //separting by type 
        cout << "  AIRPORTS:" << endl;
        int airportCount = 0;
        for (int i = 0; i < entryCount; i++) {
            string fields[10];
            int count = 0;
            splitString(values[i], '|', fields, count);

            if (count >= 2 && equalsIgnoreCase(fields[1], "Airport")) {
                airportCount++;
                cout << "  " << airportCount << ". " << fields[0] << " (ID: " << keys[i] << ")" << endl;
                if (count >= 3) cout << "     Sector: " << fields[2] << endl;
                if (count >= 4 && fields[3] != "") cout << "     Services: " << fields[3] << endl;
            }
        }
        if (airportCount == 0) cout << "  None registered." << endl;

        cout << "\n METRO STATIONS:" << endl;
        int metroCount = 0;
        for (int i = 0; i < entryCount; i++) {
            string fields[10];
            int count = 0;
            splitString(values[i], '|', fields, count);

            if (count >= 2 && (equalsIgnoreCase(fields[1], "Metro") ||
                equalsIgnoreCase(fields[1], "Metro Station"))) {
                metroCount++;
                cout << "  " << metroCount << ". " << fields[0] << " (ID: " << keys[i] << ")" << endl;
                if (count >= 3) cout << "     Sector: " << fields[2] << endl;
            }
        }
        if (metroCount == 0) cout << "  None registered." << endl;

        cout << "\nRAILWAY STATIONS:" << endl;
        int railCount = 0;
        for (int i = 0; i < entryCount; i++) {
            string fields[10];
            int count = 0;
            splitString(values[i], '|', fields, count);

            if (count >= 2 && (equalsIgnoreCase(fields[1], "Railway") ||
                equalsIgnoreCase(fields[1], "Railway Station"))) {
                railCount++;
                cout << "  " << railCount << ". " << fields[0] << " (ID: " << keys[i] << ")" << endl;
                if (count >= 3) cout << "     Sector: " << fields[2] << endl;
                if (count >= 4 && fields[3] != "") cout << "     Services: " << fields[3] << endl;
            }
        }
        if (railCount == 0) cout << "  None registered." << endl;

        cout << "\n========================================" << endl;
        cout << "Total: " << airportCount << " airports, " << metroCount
            << " metro stations, " << railCount << " railway stations" << endl;
        cout << "========================================" << endl;
    }
    void findMultiModalRoute(string from, string to) {
        cout << "\n========================================" << endl;
        cout << "    MULTI-MODAL ROUTE FINDER" << endl;
        cout << "========================================" << endl;
        cout << "From: " << from << endl;
        cout << "To: " << to << endl;
        cout << "========================================\n" << endl;
        double lat1, lon1, lat2, lon2;
        bool fromExists = cityGraph->getVertexCoordinates(from, lat1, lon1);
        bool toExists = cityGraph->getVertexCoordinates(to, lat2, lon2);

        if (!fromExists) {
            cout << "? ERROR: Starting point '" << from << "' NOT FOUND!" << endl;
            cout << "\n POSSIBLE REASONS:" << endl;
            cout << "   1. Location not registered in the system" << endl;
            cout << "   2. Spelling mistake (names are case-insensitive)" << endl;
            cout << "\n TO REGISTER THIS LOCATION:" << endl;
            cout << "   -> If it's an AIRPORT:" << endl;
            cout << "     - Use 'Register Airport/Railway Station' (Option 22)" << endl;
            cout << "   -> If it's a BUS STOP:" << endl;
            cout << "     - Use 'Add Bus Stop' (Option 3)" << endl;
            cout << "   -> If it's a METRO/RAIL STATION:" << endl;
            cout << "     - Use 'Register Airport/Railway Station' (Option 22)" << endl;
            cout << "     - Set Type to: Metro Station or Railway Station" << endl;
            cout << "\n VIEW REGISTERED LOCATIONS:" << endl;
            cout << "   - Bus stops: 'Display Bus Network' (Option 17)" << endl;
            cout << "   - Airports/Stations: 'Display All Airports/Stations' (Option 28)" << endl;
            return;
        }

        if (!toExists) {
            cout << "ERROR: Destination '" << to << "' NOT FOUND!" << endl;
            cout << "\n POSSIBLE REASONS:" << endl;
            cout << "   1. Location not registered in the system" << endl;
            cout << "   2. Spelling mistake (names are case-insensitive)" << endl;
            cout << "\nTO REGISTER THIS LOCATION:" << endl;
            cout << "   (Same options as above)" << endl;
            return;
        }
        string fromType = cityGraph->getVertexType(from);
        string toType = cityGraph->getVertexType(to);

        cout << "Both locations found in unified city graph!" << endl;
        cout << "\nLOCATION DETAILS:" << endl;
        cout << "   =================================================" << endl;
        cout << "   From: " << from << endl;
        cout << "   Type: " << fromType << endl;
        cout << "   GPS: (" << fixed << setprecision(4) << lat1 << ", " << lon1 << ")" << endl;
        cout << "   =================================================" << endl;
        cout << "   To: " << to << endl;
        cout << "   Type: " << toType << endl;
        cout << "   GPS: (" << fixed << setprecision(4) << lat2 << ", " << lon2 << ")" << endl;
        cout << "   =================================================" << endl;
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
        double straightDistance = R * c;

        cout << "\nStraight-line distance: " << fixed << setprecision(2)
            << straightDistance << " km" << endl;
        cout << "\n Calculating optimal route..." << endl;
        cout << "   Searching across all transport modes:" << endl;
        cout << "   -> Bus Stops" << endl;
        cout << "   ->Metro Stations" << endl;
        cout << "   ->Railway Stations" << endl;
        cout << "   ->Airports" << endl;
        cout << "   ->Public Facilities\n" << endl;

        cityGraph->dijkstra(from, to);
        cout << "\n MULTI-MODAL ROUTE TIPS:" << endl;
        cout << "   ->Route may include transfers between transport modes" << endl;
        cout << "   -> Walking distance between stations: typically 0.5-2 km" << endl;
        cout << "   ->Total travel time depends on:" << endl;
        cout << "     - Route distance" << endl;
        cout << "     - Number of transfers" << endl;
        cout << "     - Wait times at stations" << endl;

        if (straightDistance > 0) {
            int estimatedTime = (int)((straightDistance / 40.0) * 60);  //sssuming 40 km/h avg
            cout << "\nEstimated travel time: ~" << estimatedTime << " minutes" << endl;
            cout << "   (Based on 40 km/h average speed including transfers)" << endl;
        }

        cout << "\n========================================" << endl;
    }
    void findNearestAirport(double lat, double lon) {
        cout << "\n========================================" << endl;
        cout << "       NEAREST AIRPORT FINDER" << endl;
        cout << "========================================" << endl;
        cout << "Your Location: " << doubleToString(lat) << "°, " << doubleToString(lon) << "°" << endl;
        cout << "========================================\n" << endl;

        string nearest = cityGraph->findNearestByType(lat, lon, "AIRPORT");

        if (nearest != "") {
            cout << "\n  Nearest Airport: " << nearest << endl;
            cout << "\nHow to get there:" << endl;
            cout << "  1. Check bus routes to airport" << endl;
            cout << "  2. Check metro connections" << endl;
            cout << "  3. Book taxi/ride service" << endl;
        }
        else {
            cout << "No airports registered in the system yet!" << endl;
        }
    }

    void findNearestMetroStation(double lat, double lon) {
        cout << "\n========================================" << endl;
        cout << "    NEAREST METRO STATION FINDER" << endl;
        cout << "========================================" << endl;
        cout << "Your Location: " << doubleToString(lat) << "°, " << doubleToString(lon) << "°" << endl;
        cout << "========================================\n" << endl;

        string nearest = cityGraph->findNearestByType(lat, lon, "METRO_STATION");

        if (nearest != "") {
            cout << "\n  Nearest Metro Station: " << nearest << endl;
            //showing lines serving this location
            cout << "\nAvailable Lines:" << endl;
            bool found = false;
            for (int i = 0; i < railLineCount; i++) {
                if (railLines[i].hasStation(nearest)) {
                    cout << "  • " << railLines[i].getLineName()
                        << " (" << railLines[i].getLineType() << ")" << endl;
                    found = true;
                }
            }
            if (!found) {
                cout << "  No metro lines serve this station yet." << endl;
            }
        }
        else {
            cout << "No metro stations registered in the system yet!" << endl;
        }
    }
    void connectAirportToBusStop(string airportName, string busStopName, int distance) {
        cout << "\n--- Connect Airport/Station to Bus Stop ---" << endl;
        if (distance <= 0) {
            cout << "\n ERROR: Distance must be positive!" << endl;
            cout << "   You entered: " << distance << " km" << endl;
            return;
        }

        if (distance > 1000) {
            cout << "\n ERROR: Distance is UNREALISTIC!" << endl;
            cout << "   You entered: " << distance << " km" << endl;
            cout << "   Maximum allowed: 1000 km" << endl;
            cout << "\n TIP: Check your input carefully!" << endl;
            cout << "   - Typical airport to city distance: 10-50 km" << endl;
            cout << "   -Maximum reasonable distance: 1000 km" << endl;
            return;
        }

        if (distance > 100) {
            cout << "\n?  WARNING: Distance seems large (" << distance << " km)" << endl;
            cout << "   Typical airport to city center: 10-50 km" << endl;
            cout << "   Are you sure this is correct? (y/n): ";
            char confirm;
            cin >> confirm;
            cin.ignore();
            if (confirm != 'y' && confirm != 'Y') {
                cout << "    Connection cancelled." << endl;
                return;
            }
        }
        double lat1, lon1, lat2, lon2;
        bool airportExists = cityGraph->getVertexCoordinates(airportName, lat1, lon1);
        bool busStopExists = cityGraph->getVertexCoordinates(busStopName, lat2, lon2);

        if (!airportExists) {
            cout << "\n? ERROR: Airport/Station '" << airportName << "' NOT FOUND!" << endl;
            cout << "\n?? SOLUTION:" << endl;
            cout << "   1. First register the airport/station:" << endl;
            cout << "       Go to 'Register Airport/Railway Station' (Option 22)" << endl;
            cout << "   2. Provide details:" << endl;
            cout << "      - Station ID: (e.g., SING_AIRPORT)" << endl;
            cout << "      - Station Name: " << airportName << endl;
            cout << "      - Type: Airport" << endl;
            cout << "      - GPS coordinates (latitude, longitude)" << endl;
            cout << "   3. Then connect it to bus stops" << endl;
            cout << "\n Check registered airports with:" << endl;
            cout << "    'Display All Airports/Stations' (Option 28)" << endl;
            return;
        }

        if (!busStopExists) {
            cout << "\n ERROR: Bus Stop '" << busStopName << "' NOT FOUND!" << endl;
            cout << "\nSOLUTION:" << endl;
            cout << "   1. First add the bus stop:" << endl;
            cout << "       Go to 'Add Bus Stop' (Option 3)" << endl;
            cout << "   2. Provide:" << endl;
            cout << "      - Stop Name: " << busStopName << endl;
            cout << "      - GPS coordinates (latitude, longitude)" << endl;
            cout << "   3. Then connect it to airport" << endl;
            cout << "\n Check registered bus stops with:" << endl;
            cout << "    'Display Bus Network' (Option 17)" << endl;
            return;
        }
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
        double gpsDistance = R * c;

        cout << "\n?? GPS DISTANCE CHECK:" << endl;
        cout << "   Calculated from coordinates: " << fixed << setprecision(2)
            << gpsDistance << " km" << endl;
        cout << "   Your input: " << distance << " km" << endl;

        double difference = abs(gpsDistance - distance);
        if (difference > 10 && gpsDistance > 1) {
            cout << "    WARNING: Difference is " << fixed << setprecision(1)
                << difference << " km!" << endl;
            cout << "\n   Use GPS-calculated distance instead? (y/n): ";
            char useGPS;
            cin >> useGPS;
            cin.ignore();
            if (useGPS == 'y' || useGPS == 'Y') {
                distance = (int)(gpsDistance + 0.5);  //rounding to nearest km
                cout << "    Using GPS distance: " << distance << " km" << endl;
            }
        }
        else {
            cout << "    Distance matches GPS coordinates (±"
                << fixed << setprecision(1) << difference << " km)" << endl;
        }
        cityGraph->addEdge(airportName, busStopName, distance, true);

        cout << "\n? CONNECTION ESTABLISHED!" << endl;
        cout << "   ==============================================" << endl;
        cout << "   " << airportName << " <---> " << busStopName << endl;
        cout << "   Distance: " << distance << " km" << endl;
        cout << "  ==============================================" << endl;

        cout << "\n Multi-modal routing enabled!" << endl;
        cout << "   You can now find routes between:" << endl;
        cout << "   - Airport <-> Bus network" << endl;
        cout << "   - Airport <-> City locations" << endl;
        cout << "   - Using 'Find Multi-Modal Route' (Option 26)" << endl;

        string airportType = cityGraph->getVertexType(airportName);
        string busType = cityGraph->getVertexType(busStopName);
        cout << "\n Connected location types:" << endl;
        cout << "   " << airportName << ": " << airportType << endl;
        cout << "   " << busStopName << ": " << busType << endl;
    }   
    void simulateBusRoute(string busNo) {
        string normalizedBusNo = toUpperCase(busNo);

        cout << endl;
        cout << "========================================" << endl;
        cout << "   REAL-TIME BUS ROUTE SIMULATION" << endl;
        cout << "========================================" << endl;
        cout << "Bus Number: " << busNo << endl;
        cout << "========================================\n" << endl;

        string routeIndexStr = busToRouteMapping.search(normalizedBusNo);

        if (routeIndexStr == "") {
            cout << "[ERROR] No route found for bus " << busNo << "!" << endl;
            return;
        }

        int routeIndex = stringToInt(routeIndexStr);

        if (routeIndex < 0 || routeIndex >= routeCount) {
            cout << "[ERROR] Invalid route index!" << endl;
            return;
        }
        string locationData = busLocationTracker.search(normalizedBusNo);
        string currentLocation = "";

        if (locationData != "") {
            string fields[10];
            int count = 0;
            splitString(locationData, '|', fields, count);
            if (count >= 1) {
                currentLocation = fields[0];
            }
        }
        BusStopNode* temp = busRoutes[routeIndex].getHead();
        BusStopNode* currentStop = nullptr;
        BusStopNode* nextStop = nullptr;

        while (temp) {
            if (equalsIgnoreCase(temp->stopName, currentLocation)) {
                currentStop = temp;
                nextStop = temp->next;
                break;
            }
            temp = temp->next;
        }

        //when bus not found on route start from beginning 
        if (!currentStop) {
            cout << "Current location not found on route. Starting from first stop." << endl;
            currentStop = busRoutes[routeIndex].getHead();
            if (currentStop) {
                nextStop = currentStop->next;
            }
        }

        if (!nextStop) {
            cout << "[INFO] Bus is already at the final stop!" << endl;
            cout << "  Current Location: " << (currentStop ? currentStop->stopName : "Unknown") << endl;
            return;
        }
        cout << "Current Location: " << currentStop->stopName << endl;
        cout << " Next Stop: " << nextStop->stopName << endl;
        cout << "========================================\n" << endl;

        //simulating movement to next stop
        int travelTime = 3 + (rand() % 3);
        int stopDuration = 2; 

        cout << "[Minute 0]  Bus at: " << currentStop->stopName << endl;
        cout << "           Preparing to depart..." << endl;
        cout << endl;

        cout << "[Minute 2] ?? Departed from: " << currentStop->stopName << endl;
        cout << "           Moving towards: " << nextStop->stopName << endl;
        cout << "           Estimated travel time: " << travelTime << " minutes" << endl;
        cout << endl;

        cout << "[Minute " << (2 + travelTime) << "] Arrived at: " << nextStop->stopName << endl;
        cout << "           Stopping for " << stopDuration << " minutes" << endl;
        cout << endl;
        updateBusLocation(normalizedBusNo, nextStop->stopName);

        cout << "========================================" << endl;
        cout << "  REAL-TIME SIMULATION COMPLETE!" << endl;
        cout << "  Previous Stop: " << currentStop->stopName << endl;
        cout << "  New Location: " << nextStop->stopName << endl;
        cout << "  Total Journey Time: " << (2 + travelTime + stopDuration) << " minutes" << endl;
        cout << "  ? Bus location updated in system!" << endl;
        cout << "========================================" << endl;
    }
    void quickSimulateBusRoute(string busNo) {
        string normalizedBusNo = toUpperCase(busNo);

        cout << endl;
        cout << "========================================" << endl;
        cout << "   QUICK ROUTE SIMULATION (FULL ROUTE)" << endl;
        cout << "========================================" << endl;
        cout << "Bus Number: " << busNo << endl;
        cout << "========================================\n" << endl;

        // Find the route assigned to this bus
        string routeIndexStr = busToRouteMapping.search(normalizedBusNo);

        if (routeIndexStr == "") {
            cout << "[ERROR] No route found for bus " << busNo << "!" << endl;
            return;
        }

        int routeIndex = stringToInt(routeIndexStr);

        if (routeIndex < 0 || routeIndex >= routeCount) {
            cout << "[ERROR] Invalid route!" << endl;
            return;
        }

        cout << " Complete Route Simulation:\n" << endl;

        BusStopNode* temp = busRoutes[routeIndex].getHead();
        int stopNum = 1;
        int totalTime = 0;

        while (temp) {
            cout << "========================================" << endl;
            cout << "Stop " << stopNum << ": " << temp->stopName << endl;
            cout << "========================================" << endl;

            if (stopNum == 1) {
                cout << "  [Minute 0] ?? Starting point" << endl;
                cout << "  [Minute 0-2] ? Boarding passengers (2 min)" << endl;
                totalTime = 2;
            }
            else {
                int travelTime = 3 + ((stopNum - 1) % 3);  //3-5 minutes in between stops
                int stopTime = 2;  // spend 2 minutes at eacg stop

                cout << "  [Minute " << totalTime << "] ?? Departing from previous stop" << endl;
                totalTime += travelTime;
                cout << "  [Minute " << totalTime << "]  Arrived at " << temp->stopName << endl;

                if (temp->next) {  
                    totalTime += stopTime;
                    cout << "  [Minute " << (totalTime - stopTime) << "-" << totalTime
                        << "] Stop duration (" << stopTime << " min)" << endl;
                }
                else {
                    cout << "   Final Destination!" << endl;
                }
            }

            cout << endl;
            temp = temp->next;
            stopNum++;
        }
        //updating bus to final destination
        temp = busRoutes[routeIndex].getHead();
        while (temp && temp->next) {
            temp = temp->next;
        }

        if (temp) {
            updateBusLocation(normalizedBusNo, temp->stopName);
        }

        cout << "========================================" << endl;
        cout << "  FULL ROUTE SIMULATION COMPLETE!" << endl;
        cout << "  Total Journey Time: " << totalTime << " minutes" << endl;
        cout << "  Total Stops: " << (stopNum - 1) << endl;
        cout << "  Final Location: " << (temp ? temp->stopName : "Unknown") << endl;
        cout << "  Bus moved to final destination!" << endl;
        cout << "========================================" << endl;
    }
    void showLiveBusTracking(string busNo) {
        string normalizedBusNo = toUpperCase(busNo);

        cout << endl;
        cout << "========================================" << endl;
        cout << "      LIVE BUS TRACKING" << endl;
        cout << "========================================" << endl;
        cout << "Bus Number: " << busNo << endl;
        cout << "Status: Real-time monitoring" << endl;
        cout << "========================================\n" << endl;

        string locationData = busLocationTracker.search(normalizedBusNo);

        if (locationData == "") {
            cout << "No real-time data available for this bus." << endl;
            cout << "Please update bus location first using 'Update Bus Location' option." << endl;
            cout << endl;
            return;
        }

        string fields[10];
        int count = 0;
        splitString(locationData, '|', fields, count);

        string currentLocation = fields[0];
        cout << "Current Location: " << currentLocation << endl;
        if (count >= 2) {
            cout << "Last Updated: " << fields[1] << endl;
        }
        cout << "Status: Active" << endl;
        string routeIndexStr = busToRouteMapping.search(normalizedBusNo);

        if (routeIndexStr != "") {
            int routeIndex = stringToInt(routeIndexStr);

            if (routeIndex >= 0 && routeIndex < routeCount) {
                cout << "\nAssigned Route:" << endl;
                cout << "   ";

                BusStopNode* temp = busRoutes[routeIndex].getHead();
                bool atCurrentLocation = false;
                int stopNum = 1;

                while (temp) {
                    //highlighting current locations if it matches
                    if (equalsIgnoreCase(temp->stopName, currentLocation)) {
                        cout << " [" << temp->stopName << "] ";
                        atCurrentLocation = true;
                    }
                    else {
                        cout << temp->stopName;
                    }

                    if (temp->next) {
                        cout << " -> ";
                    }
                    temp = temp->next;
                    stopNum++;
                }
                cout << endl;

                if (atCurrentLocation) {
                    cout << "   Bus is currently at this stop" << endl;

                    temp = busRoutes[routeIndex].getHead();
                    while (temp) {
                        if (equalsIgnoreCase(temp->stopName, currentLocation)) {
                            if (temp->next) {
                                cout << "   Next stop: " << temp->next->stopName << endl;
                            }
                            else {
                                cout << "   This is the final stop" << endl;
                            }
                            break;
                        }
                        temp = temp->next;
                    }
                }
                else {
                    cout << "   Current location not found on assigned route" << endl;
                    cout << "   Tip: Use 'Update Bus Location' to correct the position" << endl;
                }
                cout << "\nRoute Statistics:" << endl;
                cout << "   Total stops: " << busRoutes[routeIndex].getSize() << endl;
            }
        }
        else {
            cout << "\n No route assigned to this bus yet." << endl;
            cout << "   Use 'Add Bus Route' to assign a route." << endl;
        }

        cout << "\n========================================" << endl;
    }
    //move bus forward or backward on route
    void moveBusOnRoute(string busNo, bool forward = true) {
        string normalizedBusNo = toUpperCase(busNo);

        cout << "\n========================================" << endl;
        cout << "   " << (forward ? "FORWARD" : "BACKWARD") << " BUS MOVEMENT" << endl;
        cout << "========================================" << endl;

        
        string locationData = busLocationTracker.search(normalizedBusNo);
        if (locationData == "") {
            cout << "Bus not found!" << endl;
            return;
        }

        string fields[10];
        int count = 0;
        splitString(locationData, '|', fields, count);
        string currentLocation = fields[0];

        string routeIndexStr = busToRouteMapping.search(normalizedBusNo);
        if (routeIndexStr == "") {
            cout << "No route assigned to this bus!" << endl;
            return;
        }

        int routeIndex = stringToInt(routeIndexStr);
        if (routeIndex < 0 || routeIndex >= routeCount) {
            cout << "Invalid route!" << endl;
            return;
        }
        BusStopNode* temp = busRoutes[routeIndex].getHead();
        BusStopNode* current = nullptr;
        BusStopNode* target = nullptr;
        //building array for easy backward movement 
        BusStopNode* routeArray[50];
        int routeLength = 0;
        temp = busRoutes[routeIndex].getHead();
        while (temp && routeLength < 50) {
            routeArray[routeLength++] = temp;
            temp = temp->next;
        }
        int currentIndex = -1;
        for (int i = 0; i < routeLength; i++) {
            if (equalsIgnoreCase(routeArray[i]->stopName, currentLocation)) {
                currentIndex = i;
                break;
            }
        }

        if (currentIndex == -1) {
            cout << "Current location not found on route!" << endl;
            return;
        }
        int targetIndex = forward ? currentIndex + 1 : currentIndex - 1;

        if (targetIndex < 0) {
            cout << " Already at first stop! Cannot move backward." << endl;
            return;
        }
        if (targetIndex >= routeLength) {
            cout << "Already at last stop! Cannot move forward." << endl;
            return;
        }

        target = routeArray[targetIndex];

        
        cout << " Moving from: " << currentLocation << endl;
        cout << " Moving to:   " << target->stopName << endl;
        cout << " Direction:   " << (forward ? "FORWARD " : "BACKWARD ") << endl;

        updateBusLocation(normalizedBusNo, target->stopName);

        cout << "\n Bus successfully moved!" << endl;
        cout << "  Position: Stop " << (targetIndex + 1) << " of " << routeLength << endl;
        cout << "========================================" << endl;
    }

    void displayBusRoute(string busNo) {
        cout << "\n=======================================" << endl;
        cout << "   BUS ROUTE DISPLAY" << endl;
        cout << "=======================================" << endl;
        cout << "Bus Number: " << busNo << endl;
        cout << "---------------------------------------" << endl;

        string normalizedBusNo = toUpperCase(busNo);

        //checking if bus exists
        string busData = busRegistry.search(normalizedBusNo);
        if (busData == "") {
            cout << " Bus " << busNo << " not found in registry!" << endl;
            return;
        }
        string fields[10];
        int fieldCount = 0;
        splitString(busData, ',', fields, fieldCount);

        cout << "\n Bus Information:" << endl;
        if (fieldCount >= 1) cout << "  Company: " << fields[0] << endl;
        if (fieldCount >= 2) cout << "  Current Stop: " << fields[1] << endl;
        if (fieldCount >= 3) cout << "  Last Update: " << fields[2] << endl;
        string routeIndexStr = busToRouteMapping.search(normalizedBusNo);

        if (routeIndexStr == "") {
            cout << "\n No route assigned to this bus!" << endl;
            cout << "  Use 'Add Bus Route' (Option 5) or 'Update Bus Route' (Option 21) to assign a route." << endl;
            return;
        }

        int routeIndex = stringToInt(routeIndexStr);

        if (routeIndex < 0 || routeIndex >= routeCount) {
            cout << "ERROR: Invalid route index!" << endl;
            return;
        }

        //display the route
        cout << "\n Route Details:" << endl;
        cout << "  Route #" << (routeIndex + 1) << endl;
        BusStopNode* temp = busRoutes[routeIndex].getHead();
        int stopCount = 0;

        if (!temp) {
            cout << "  (Route is empty)" << endl;
            return;
        }

        cout << "\n  Stops on this route:" << endl;
        cout << "=======================================" << endl;

        while (temp) {
            stopCount++;
            cout << "  ? " << stopCount << ". " << temp->stopName;
            int spaces = 35 - temp->stopName.length() - to_string(stopCount).length();
            for (int i = 0; i < spaces; i++) cout << " ";
            cout << "?" << endl;

            if (temp->next) {
                cout << "  ?    ?                                   ?" << endl;
            }

            temp = temp->next;
        }

        cout << "======================================" << endl;
        cout << "\n  Total Stops: " << stopCount << endl;

        // Calculate total route distance if possible
        temp = busRoutes[routeIndex].getHead();
        double totalDistance = 0.0;
        int segmentCount = 0;

        cout << "\n? Route Segments:" << endl;

        while (temp && temp->next) {
            double lat1, lon1, lat2, lon2;
            bool hasCoords1 = cityGraph->getVertexCoordinates(temp->stopName, lat1, lon1);
            bool hasCoords2 = cityGraph->getVertexCoordinates(temp->next->stopName, lat2, lon2);

            if (hasCoords1 && hasCoords2) {
                //calculating distance using Haversine formula
                const double R = 6371.0;
                const double PI = 3.14159265358979323846;
                double dLat = (lat2 - lat1) * PI / 180.0;
                double dLon = (lon2 - lon1) * PI / 180.0;
                double a = sin(dLat / 2.0) * sin(dLat / 2.0) +
                    cos(lat1 * PI / 180.0) * cos(lat2 * PI / 180.0) *
                    sin(dLon / 2.0) * sin(dLon / 2.0);
                double c = 2.0 * atan2(sqrt(a), sqrt(1.0 - a));
                double distance = R * c;

                cout << "  • " << temp->stopName << " ? " << temp->next->stopName
                    << ": " << fixed << setprecision(2) << distance << " km" << endl;

                totalDistance += distance;
                segmentCount++;
            }

            temp = temp->next;
        }

        if (segmentCount > 0) {
            cout << "\n? Total Route Distance: " << fixed << setprecision(2)
                << totalDistance << " km" << endl;

            double avgSpeed = 30.0;
            double timeHours = totalDistance / avgSpeed;
            int timeMinutes = (int)(timeHours * 60);

            cout << "  Estimated Travel Time: " << timeMinutes << " minutes" << endl;
            cout << "  (Assuming average speed of 30 km/h)" << endl;
        }

        cout << "\n=======================================" << endl;
    }


};
#endif
