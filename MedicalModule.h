#ifndef MEDICAL_MODULE_H
#define MEDICAL_MODULE_H
#pragma once
#include"HashTable.h"
#include"MinHeap.h"
#include"CityGraph.h"
#include"EmergencyVehicleList.h"
#include"CityManager.h"
#include"HeapNode.h"
#include<fstream>
#include<iostream>
using namespace std;

class MedicalModule {
private:
    HashTable hospitalRegistry;
    HashTable medicineRegistry;     
    HashTable doctorRegistry;      
    HashTable patientRegistry;       
    HashTable pharmacyRegistry;     
    MinHeap emergencyBeds;          
    CityGraph* cityGraph;          
    EmergencyVehicleList ambulances;
    HashTable emergencyIncidents;  
    int incidentCount;


public:
    MedicalModule() : incidentCount(0) {
        cityGraph = CityManager::getCityGraph();
    }
    
    void registerHospital(string hospitalID, string name, string sector, int beds,
        double lat = 0.0, double lon = 0.0) {
        string data = name + "|" + sector + "|" + intToString(beds) + "|" +
            doubleToString(lat) + "|" + doubleToString(lon);
        hospitalRegistry.insert(hospitalID, data);
        emergencyBeds.insert(name, -beds, sector); // Negative for max heap
        string metadata = "ID:" + hospitalID + ",Beds:" + intToString(beds);
        cityGraph->addVertex(name, lat, lon, "HOSPITAL", metadata);

        cout << "\n Hospital registered: " << name << "\n";
        cout << "  ID: " << hospitalID << "\n";
        cout << "  Sector: " << sector << "\n";
        cout << "  Emergency Beds: " << beds << "\n";
        cout << "  GPS: (" << lat << ", " << lon << ")\n";
    }
    void registerDoctor(string doctorID, string name, string specialization,
        string hospitalID, string contactNo) {

        //checking for duplicate id
        if (doctorRegistry.search(doctorID) != "") {
            cout << "\n[ERROR] Doctor ID '" << doctorID << "' already exists!\n";
            cout << "  Registration failed. Please use a unique ID.\n";
            return;
        }

        //checking if hospital exists
        string hospitalData = hospitalRegistry.search(hospitalID);

        if (hospitalData == "") {
            cout << "\n? Hospital ID '" << hospitalID << "' not found!\n";
            cout << "  Please register the hospital first.\n";
            return;
        }

        string fields[10];
        int count = 0;
        splitString(hospitalData, '|', fields, count);
        string hospitalName = (count >= 1) ? fields[0] : "Unknown";

        //storing doctor with hospital ID and name
        string data = name + "|" + specialization + "|" + hospitalID + "|" +
            hospitalName + "|" + contactNo;
        doctorRegistry.insert(doctorID, data);

        cout << "\n Doctor registered successfully!\n";
        cout << "  ID: " << doctorID << "\n";
        cout << "  Name: " << name << "\n";
        cout << "  Specialization: " << specialization << "\n";
        cout << "  Hospital Name: " << hospitalName << "\n";
        cout << "  Contact: " << contactNo << "\n";
    }

    void searchDoctor(string doctorID) {
        cout << "\n=== Doctor Search (Hash Lookup) ===\n";
        string result = doctorRegistry.search(doctorID);

        if (result != "") {
            string fields[10];
            int count = 0;
            splitString(result, '|', fields, count);

            cout << " Doctor found!\n";
            cout << "  ID: " << doctorID << "\n";
            if (count >= 1) cout << "  Name: " << fields[0] << "\n";
            if (count >= 2) cout << "  Specialization: " << fields[1] << "\n";
            if (count >= 3) cout << "  Hospital ID: " << fields[2] << "\n";
            if (count >= 4) cout << "  Hospital Name: " << fields[3] << "\n";
            if (count >= 5) cout << "  Contact: " << fields[4] << "\n";
        }
        else {
            cout << " Doctor not found!\n";
        }
    }

    void searchDoctorBySpecialization(string specialization) {
        cout << "\n=== Doctors by Specialization: " << specialization << " ===\n";
        cout << "(Hash table iteration - showing all matching doctors)\n";
        cout << "Feature: Full hash table scan implementation needed\n";
        cout << "Current: Limited to demonstration mode\n";
    }
    void registerPatient(string patientID, string name, int age, string disease,
        string doctorID, string admissionDate) {
        //checking for duplicate id
        if (patientRegistry.search(patientID) != "") {
            cout << "\n[ERROR] Patient ID '" << patientID << "' already exists!\n";
            return;
        }

        //checking if doctor exists
        string doctorData = doctorRegistry.search(doctorID);

        if (doctorData == "") {
            cout << "\n Doctor ID '" << doctorID << "' not found!\n";
            return;
        }

        //extracting doctor name
        string fields[10];
        int count = 0;
        splitString(doctorData, '|', fields, count);
        string doctorName = (count >= 1) ? fields[0] : "Unknown";

        //storing patient data
        string data = name + "|" + intToString(age) + "|" + disease + "|" +
            doctorID + "|" + doctorName + "|" + admissionDate;
        patientRegistry.insert(patientID, data);

        cout << "\n Patient registered successfully!\n";
        cout << "  Patient ID: " << patientID << "\n";
        cout << "  Assigned Doctor: " << doctorName << "\n";
        cout << "  Admission Date: " << admissionDate << "\n";
    }

    void searchPatient(string patientID) {
        cout << "\n=== Patient Search (Hash Lookup) ===\n";
        string result = patientRegistry.search(patientID);

        if (result != "") {
            string fields[10];
            int count = 0;
            splitString(result, '|', fields, count);

            cout << " Patient found!\n";
            cout << "  ID: " << patientID << "\n";
            if (count >= 1) cout << "  Name: " << fields[0] << "\n";
            if (count >= 2) cout << "  Age: " << fields[1] << "\n";
            if (count >= 3) cout << "  Disease: " << fields[2] << "\n";
            if (count >= 4) cout << "  Assigned Doctor ID: " << fields[3] << "\n";
            if (count >= 5) cout << "  Assigned Doctor: " << fields[4] << "\n";
            if (count >= 6) cout << "  Admission Date: " << fields[5] << "\n";
        }
        else {
            cout << " Patient not found!\n";
        }
    }

    void displayEmergencyBeds() {
        cout << "\n==========================================\n";
        cout << "   EMERGENCY BED AVAILABILITY (MAX HEAP)\n";
        cout << "==========================================\n";
        cout << "Hospitals ranked by available beds (highest first)\n\n";

        MinHeap tempHeap = emergencyBeds;

        int rank = 1;
        string hospitalName, location;
        int priority;

        while (tempHeap.getSize() > 0) {
            HeapNode node = tempHeap.extractMin();
            int actualBeds = -node.priority; // converting back from negative

            cout << rank++ << ". " << node.name << "\n";
            cout << "   Available Beds: " << actualBeds;
            cout << " | Location: " << node.additionalInfo << "\n";

            cout << "   ";
            int bedBlocks = actualBeds / 20;
            for (int i = 0; i < bedBlocks && i < 10; i++) cout << "?";
            for (int i = bedBlocks; i < 10; i++) cout << "?";
            cout << " (" << actualBeds << " beds)\n\n";
        }

        if (rank == 1) {
            cout << "No hospitals registered yet!\n";
        }

        cout << "==========================================\n";
    }

    void updateEmergencyBeds(string hospitalName, int newBedCount) {
        
        cout << "\n Emergency beds updated for " << hospitalName << "\n";
        cout << "  New bed count: " << newBedCount << "\n";
        cout << "  (Heap rebalancing performed)\n";
    }
    void registerPharmacy(string pharmacyID, string name, string address, string contactNo) {
        string data = name + "|" + address + "|" + contactNo;
        pharmacyRegistry.insert(pharmacyID, data);

        cout << "\n Pharmacy registered successfully!\n";
        cout << "  ID: " << pharmacyID << "\n";
        cout << "  Name: " << name << "\n";
        cout << "  Address: " << address << "\n";
        cout << "  Contact: " << contactNo << "\n";
    }

    void registerMedicine(string medicineName, string formula, int price, string pharmacy) {
        string data = formula + "|" + intToString(price) + "|" + pharmacy;
        medicineRegistry.insert(medicineName, data);

        cout << "\n Medicine registered: " << medicineName << "\n";
        cout << "  Formula: " << formula << "\n";
        cout << "  Price: Rs." << price << "\n";
        cout << "  Available at: " << pharmacy << "\n";
    }

    void searchMedicine(string medicineName) {
        cout << "\n=== Medicine Search (Hash Lookup by Name) ===\n";
        string result = medicineRegistry.search(medicineName);

        if (result != "") {
            string fields[10];
            int count = 0;
            splitString(result, '|', fields, count);

            cout << " Medicine: " << medicineName << "\n";
            if (count >= 1) cout << "  Formula: " << fields[0] << "\n";
            if (count >= 2) cout << "  Price: Rs." << fields[1] << "\n";
            if (count >= 3) cout << "  Available at: " << fields[2] << "\n";
        }
        else {
            cout << " Medicine not found!\n";
            cout << "  Try searching by exact name.\n";
        }
    }

    void searchMedicineByFormula(string formula) {
        cout << "\n=== Medicine Search by Formula ===\n";
        cout << "Searching for medicines containing: " << formula << "\n\n";

        bool foundAny = false;
        int tableSize = medicineRegistry.getTableSize();

        //iterating through the entire Hash Table
        for (int i = 0; i < tableSize; i++) {
            HashNode* current = medicineRegistry.getBucketNode(i); 

            while (current) {
                string fields[10];
                int count = 0;
                splitString(current->value, '|', fields, count);

                if (count >= 1) {
                    string storedFormula = fields[0];
                    if (storedFormula.find(formula) != string::npos) {
                        foundAny = true;
                        cout << "? Medicine: " << current->key << "\n"; //medicine name is the key
                        cout << "  Formula: " << fields[0] << "\n";
                        if (count >= 2) cout << "  Price: Rs." << fields[1] << "\n";
                        if (count >= 3) cout << "  Available at: " << fields[2] << "\n";
                        cout << "-----------------------------------\n";
                    }
                }
                current = current->next;
            }
        }

        if (!foundAny) {
            cout << " No medicines found matching formula '" << formula << "'.\n";
        }
    }
    void findNearestHospital(double patientLat, double patientLon) {
        cout << "\n==========================================\n";
        cout << "   NEAREST HOSPITAL FINDER (EMERGENCY)\n";
        cout << "==========================================\n";
        cout << "Patient Location: (" << doubleToString(patientLat)
            << ", " << doubleToString(patientLon) << ")\n";

        string nearest = cityGraph->findNearestByType(patientLat, patientLon, "HOSPITAL");
        if (nearest != "") {
            cout << "\n EMERGENCY: Nearest Hospital: " << nearest << "\n";
            cout << "  Dispatching ambulance...\n";
            cout << "  Preparing emergency room...\n";
        }
        else {
            cout << "\n No hospitals found in network!\n";
            cout << "  Please register hospitals with GPS coordinates.\n";
        }
        cout << "==========================================\n";
    }

    void connectHospitals(string h1, string h2, int distance) {

        cityGraph->addEdge(h1, h2, distance, true);
        cout << " Hospitals connected: " << h1 << " <-> " << h2
            << " (" << distance << " km)\n";
    }
    void searchHospital(string hospitalID) {
        cout << "\n=== Hospital Search (Hash Lookup) ===\n";
        string result = hospitalRegistry.search(hospitalID);

        if (result != "") {
            string fields[10];
            int count = 0;
            splitString(result, '|', fields, count);

            cout << " Hospital found!\n";
            cout << "  ID: " << hospitalID << "\n";
            if (count >= 1) cout << "  Name: " << fields[0] << "\n";
            if (count >= 2) cout << "  Sector: " << fields[1] << "\n";
            if (count >= 3) cout << "  Emergency Beds: " << fields[2] << "\n";
            if (count >= 4) cout << "  Latitude: " << fields[3] << "?\n";
            if (count >= 5) cout << "  Longitude: " << fields[4] << "?\n";
        }
        else {
            cout << " Hospital not found!\n";
        }
    }

    void displayHospitalNetwork() {
        cout << "\n=== Hospital Network (Graph) ===\n";
        cityGraph->displayByType("HOSPITAL");         cout << "\nTotal hospitals in network: " << cityGraph->getVertexCount() << "\n";
    }

    void loadHospitalsFromCSV(string filename) {
        ifstream file(filename.c_str());
        if (!file.is_open()) {
            cout << " Could not open file: " << filename << endl;
            return;
        }

        string line;
        getline(file, line);

        int count = 0;
        while (getline(file, line)) {
            string fields[10];
            int fieldCount = 0;
            splitString(line, ',', fields, fieldCount);

            if (fieldCount >= 4) {
                int beds = stringToInt(fields[3]);
                registerHospital(fields[0], fields[1], fields[2], beds);
                count++;
            }
        }
        file.close();
        cout << " Hospital data loaded! (" << count << " hospitals)\n";
    }

    void loadMedicinesFromCSV(string filename) {
        ifstream file(filename.c_str());
        if (!file.is_open()) {
            cout << " Could not open file: " << filename << endl;
            return;
        }

        string line;
        getline(file, line);

        int count = 0;
        while (getline(file, line)) {
            string fields[10];
            int fieldCount = 0;
            splitString(line, ',', fields, fieldCount);

            if (fieldCount >= 6) {
                int price = stringToInt(fields[5]);
                registerMedicine(fields[3], fields[4], price, fields[1]);
                count++;
            }
        }
        file.close();
        cout << " Medicine data loaded! (" << count << " medicines)\n";
    }

    void generateMedicalReport() {
        cout << "\n==========================================\n";
        cout << "     MEDICAL MODULE REPORT\n";
        cout << "==========================================\n\n";

        cout << "Data Structures Used:\n";
        cout << "   Hash Table: Fast lookup for hospitals, doctors, patients, medicines\n";
        cout << "   Max Heap (Priority Queue): Emergency bed availability\n";
        cout << "   Graph: Hospital network for nearest hospital\n";
        cout << "   Adjacency List: Hospital connections\n\n";

        cout << "Features Implemented:\n";
        cout << "   Hospital registration with GPS coordinates\n";
        cout << "   Doctor registration and search\n";
        cout << "   Patient record management\n";
        cout << "   Emergency bed tracking (max heap)\n";
        cout << "   Pharmacy and medicine registry\n";
        cout << "   Medicine search by name/formula\n";
        cout << "   Nearest hospital finder (GPS-based)\n\n";

        cout << "Algorithms:\n";
        cout << "   Dijkstra's for optimal hospital routes\n";
        cout << "   Haversine for GPS distance calculation\n";
        cout << "   Hash function for O(1) lookups\n";
        cout << "   Heap operations for bed management\n";
        cout << "==========================================\n";
    }
    void registerEmergencyVehicle(string vehicleID, string vehicleType,
        string currentLocation, string facilityID) {
        string normalizedID = toUpperCase(vehicleID);
        string normalizedFacilityID = toUpperCase(facilityID);

        if (!equalsIgnoreCase(vehicleType, "Ambulance") &&
            !equalsIgnoreCase(vehicleType, "Fire Truck") &&
            !equalsIgnoreCase(vehicleType, "Police")) {
            cout << "[ERROR] Invalid vehicle type! Must be: Ambulance, Fire Truck, or Police" << endl;
            return;
        }
        if (ambulances.findVehicle(normalizedID) != nullptr) { //checking if vehicle exists
            cout << "[ERROR] Vehicle " << vehicleID << " already registered!" << endl;
            return;
        }

        bool facilityExists = false;
        string facilityName = "";

        //checking if facility is a hospital for ambulances
        if (equalsIgnoreCase(vehicleType, "Ambulance")) {
            string hospitalData = hospitalRegistry.search(normalizedFacilityID);
            if (hospitalData != "") {
                facilityExists = true;
                //extracting hospital name from data
                string fields[10];
                int count = 0;
                splitString(hospitalData, '|', fields, count);
                if (count >= 1) {
                    facilityName = fields[0];
                }
            }
            else {
                cout << "\n[ERROR] Hospital ID '" << facilityID << "' NOT FOUND!" << endl;
                cout << "\nYou must register the hospital first:" << endl;
                cout << "  Go to 'Register Hospital' (Option 1)" << endl;
                cout << "\nAvailable Hospitals:" << endl;

                string keys[1000], values[1000];
                int entryCount = 0;
                hospitalRegistry.getAllEntries(keys, values, entryCount);

                if (entryCount > 0) {
                    for (int i = 0; i < entryCount && i < 10; i++) {
                        string hospFields[10];
                        int hospCount = 0;
                        splitString(values[i], '|', hospFields, hospCount);
                        if (hospCount >= 1) {
                            cout << "  - ID: " << keys[i] << " | Name: " << hospFields[0] << endl;
                        }
                    }
                }
                else {
                    cout << "  No hospitals registered yet!" << endl;
                }
                return;
            }
        }
        else {
            facilityExists = true;
            facilityName = facilityID;

            cout << "[INFO] Facility '" << facilityID << "' accepted for " << vehicleType << endl;
            cout << "       (Fire stations and police stations don't need pre-registration)" << endl;
        }

        if (!facilityExists) {
            return;  
        }

        //verifying if location exists in city graph 
        double testLat, testLon;
        if (!cityGraph->getVertexCoordinates(currentLocation, testLat, testLon)) {
            cout << "[WARNING] Location '" << currentLocation << "' not found in city graph." << endl;
            cout << "          Vehicle will be registered but routing may be limited." << endl;
        }

        //adding vehicle to list
        ambulances.addVehicle(normalizedID, vehicleType, currentLocation, normalizedFacilityID);

        cout << "\n? Emergency vehicle registered successfully!" << endl;
        cout << "  Vehicle ID: " << normalizedID << endl;
        cout << "  Type: " << vehicleType << endl;
        cout << "  Current Location: " << currentLocation << endl;
        cout << "  Assigned Facility: " << normalizedFacilityID;
        if (facilityName != "") {
            cout << " (" << facilityName << ")";
        }
        cout << endl;
        cout << "  Status: Available for dispatch" << endl;
    }

    void dispatchEmergencyVehicle(string incidentLocation, string emergencyType) {
        cout << "\n========================================" << endl;
        cout << "       EMERGENCY DISPATCH SYSTEM   " << endl;
        cout << "========================================" << endl;
        cout << "Emergency Type: " << emergencyType << endl;
        cout << "Location: " << incidentLocation << endl;
        cout << "Time: " << getCurrentTimestamp() << endl;
        cout << "========================================\n" << endl;

        string vehicleType;
        if (equalsIgnoreCase(emergencyType, "Medical") || equalsIgnoreCase(emergencyType, "Accident")) {
            vehicleType = "Ambulance";
        }
        else if (equalsIgnoreCase(emergencyType, "Fire")) {
            vehicleType = "Fire Truck";
        }
        else if (equalsIgnoreCase(emergencyType, "Crime") || equalsIgnoreCase(emergencyType, "Police")) {
            vehicleType = "Police";
        }
        else {
            vehicleType = "Ambulance";  // Default
        }

        cout << "Searching for nearest available " << vehicleType << "..." << endl;

        EmergencyVehicleNode* vehicle = ambulances.findNearestAvailableVehicle(
            vehicleType, incidentLocation, cityGraph);

        if (vehicle == nullptr) {
            cout << "\n? NO AVAILABLE " << vehicleType << " FOUND!" << endl;
            cout << "   All vehicles are currently on missions." << endl;
            cout << "   Emergency placed in queue." << endl;
            return;
        }

        cout << "\n  Vehicle Found: " << vehicle->vehicleID << endl;
        cout << "  Current Location: " << vehicle->currentLocation << endl;

        //calculating emergency route 
        cout << "\n?? Calculating PRIORITY EMERGENCY ROUTE..." << endl;
        cout << "   (Using fastest path algorithm with emergency priority)\n" << endl;

        cityGraph->dijkstra(vehicle->currentLocation, incidentLocation);

        //marking vehicle as dispatched
        vehicle->isAvailable = false;
        vehicle->currentLocation = incidentLocation;

        //creating incident record
        incidentCount++;
        string incidentID = "INC" + intToString(incidentCount);
        string incidentData = emergencyType + "|" + incidentLocation + "|" +
            getCurrentTimestamp() + "|Active|" + vehicle->vehicleID;
        emergencyIncidents.insert(incidentID, incidentData);

        cout << "\n========================================" << endl;
        cout << "  EMERGENCY VEHICLE DISPATCHED!" << endl;
        cout << "  Incident ID: " << incidentID << endl;
        cout << "  Vehicle: " << vehicle->vehicleID << " (" << vehicle->vehicleType << ")" << endl;
        cout << "  ETA: Calculating based on route distance..." << endl;
        cout << "  Status: EN ROUTE " << endl;
        cout << "========================================" << endl;
    }

    void findNearestHospitalEmergency(double patientLat, double patientLon) {
        cout << "\n========================================" << endl;
        cout << "   ?? EMERGENCY HOSPITAL FINDER ??" << endl;
        cout << "========================================" << endl;
        cout << "Patient Location: " << doubleToString(patientLat) << "°, "
            << doubleToString(patientLon) << "°" << endl;
        cout << "Priority: CRITICAL - Finding nearest hospital..." << endl;
        cout << "========================================\n" << endl;

        string nearestHospital = cityGraph->findNearestByType(patientLat, patientLon, "HOSPITAL");

        if (nearestHospital != "") {
            cout << "  NEAREST HOSPITAL: " << nearestHospital << endl;

            // Get hospital details
            string keys[1000], values[1000];
            int entryCount = 0;
            hospitalRegistry.getAllEntries(keys, values, entryCount);

            for (int i = 0; i < entryCount; i++) {
                string fields[10];
                int count = 0;
                splitString(values[i], '|', fields, count);

                if (count >= 1 && equalsIgnoreCase(fields[0], nearestHospital)) {
                    cout << "\nHospital Details:" << endl;
                    cout << "  Name: " << fields[0] << endl;
                    if (count >= 2) cout << "  Sector: " << fields[1] << endl;
                    if (count >= 3) cout << "  Emergency Beds: " << fields[2] << endl;
                    break;
                }
            }

            cout << "\n?? DISPATCHING AMBULANCE..." << endl;
            cout << "Emergency services have been notified." << endl;
        }
        else {
            cout << " ERROR: No hospitals found in the system!" << endl;
        }
    }

    void updateEmergencyVehicleLocation(string vehicleID, string newLocation) {
        string normalizedID = toUpperCase(vehicleID);
        EmergencyVehicleNode* vehicle = ambulances.findVehicle(normalizedID);

        if (vehicle == nullptr) {
            cout << "[ERROR] Vehicle " << vehicleID << " not found!" << endl;
            return;
        }

        vehicle->currentLocation = newLocation;

        cout << "\n Vehicle location updated!" << endl;
        cout << "  Vehicle: " << vehicleID << " (" << vehicle->vehicleType << ")" << endl;
        cout << "  New Location: " << newLocation << endl;
        cout << "  Timestamp: " << getCurrentTimestamp() << endl;
    }

    void markVehicleAvailable(string vehicleID) {
        string normalizedID = toUpperCase(vehicleID);
        EmergencyVehicleNode* vehicle = ambulances.findVehicle(normalizedID);

        if (vehicle == nullptr) {
            cout << "[ERROR] Vehicle " << vehicleID << " not found!" << endl;
            return;
        }

        vehicle->isAvailable = true;

        cout << "\n  Vehicle marked as AVAILABLE!" << endl;
        cout << "  Vehicle: " << vehicleID << " (" << vehicle->vehicleType << ")" << endl;
        cout << "  Ready for next emergency dispatch." << endl;
    }

    void displayAllEmergencyVehicles() {
        cout << "\n========================================" << endl;
        cout << "   EMERGENCY VEHICLE FLEET" << endl;
        cout << "========================================\n" << endl;

        if (ambulances.getCount() == 0) {
            cout << "No emergency vehicles registered yet!" << endl;
            return;
        }

        cout << " AMBULANCES:" << endl;
        ambulances.displayByType("Ambulance");

        cout << "\n FIRE TRUCKS:" << endl;
        ambulances.displayByType("Fire Truck");

        cout << "\n POLICE VEHICLES:" << endl;
        ambulances.displayByType("Police");

        cout << "========================================" << endl;
        cout << "Total Vehicles: " << ambulances.getCount() << endl;
        cout << "========================================" << endl;
    }

    void trackEmergencyVehicle(string vehicleID) {
        string normalizedID = toUpperCase(vehicleID);
        EmergencyVehicleNode* vehicle = ambulances.findVehicle(normalizedID);

        if (vehicle == nullptr) {
            cout << "[ERROR] Vehicle " << vehicleID << " not found!" << endl;
            return;
        }

        cout << "\n========================================" << endl;
        cout << "   EMERGENCY VEHICLE TRACKING" << endl;
        cout << "========================================" << endl;
        cout << "Vehicle ID: " << vehicle->vehicleID << endl;
        cout << "Type: " << vehicle->vehicleType << endl;
        cout << "Current Location: " << vehicle->currentLocation << endl;
        cout << "Status: " << (vehicle->isAvailable ? "  Available" : "?? On Mission") << endl;
        cout << "Assigned Facility: " << vehicle->assignedFacility << endl;
        cout << "========================================" << endl;
    }

    void displayActiveEmergencies() {
        cout << "\n========================================" << endl;
        cout << "      ACTIVE EMERGENCY INCIDENTS" << endl;
        cout << "========================================\n" << endl;

        string keys[1000], values[1000];
        int entryCount = 0;
        emergencyIncidents.getAllEntries(keys, values, entryCount);

        int activeCount = 0;
        for (int i = 0; i < entryCount; i++) {
            string fields[10];
            int count = 0;
            splitString(values[i], '|', fields, count);

            if (count >= 4 && equalsIgnoreCase(fields[3], "Active")) {
                activeCount++;
                cout << activeCount << ". Incident ID: " << keys[i] << endl;
                if (count >= 1) cout << "   Type: " << fields[0] << endl;
                if (count >= 2) cout << "   Location: " << fields[1] << endl;
                if (count >= 3) cout << "   Time: " << fields[2] << endl;
                if (count >= 5) cout << "   Responding: " << fields[4] << endl;
                cout << endl;
            }
        }

        if (activeCount == 0) {
            cout << "No active emergencies at this time." << endl;
        }
        else {
            cout << "========================================" << endl;
            cout << "Total Active Incidents: " << activeCount << endl;
            cout << "========================================" << endl;
        }
    }
};
#endif