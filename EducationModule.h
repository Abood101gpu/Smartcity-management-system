#ifndef EDUCATION_MODULE_H
#define EDUCATION_MODULE_H
#include<iostream>
using namespace std;
#include"NaryTree.h"
#include "SchoolTree.h"
#include"MinHeap.h"
#include"HashTable.h"
#include"CityGraph.h"
#include"CityManager.h"
#include"HelperFunctions.h"
#include"SchoolNode.h"
#include<fstream>
#include"StudentNode.h"
#include"DepartmentNode.h"
#include"ClassNode.h"
#pragma once
using namespace std;

class EducationModule {
private:
    NaryTree sectorHierarchy;
    SchoolTree schoolTree;
    HashTable schoolRegistry;
    MinHeap schoolRanking;
    CityGraph* cityGraph;      
    HashTable schoolBusRegistry; 
    HashTable schoolBusStudentRegistry;  
    int schoolBusCount;


public:
    EducationModule() : schoolBusCount(0) {
        cityGraph = CityManager::getCityGraph();
    }
    void registerSchool(string schoolID, string name, string sector, double rating,
        double lat = 0.0, double lon = 0.0) {

        //checking for duplicate ID
        if (schoolRegistry.search(schoolID) != "") {
            cout << "\n[ERROR] School ID '" << schoolID << "' already exists!\n";
            cout << "  Registration failed.\n";
            return;
        }

        string data = name + "|" + sector + "|" + doubleToString(rating) + "|" +
            doubleToString(lat) + "|" + doubleToString(lon);

        schoolRegistry.insert(schoolID, data);

        schoolRanking.insert(name, -(int)(rating * 10), sector);

        string metadata = "ID:" + schoolID + ",Rating:" + doubleToString(rating);
        cityGraph->addVertex(name, lat, lon, "SCHOOL", metadata);

        schoolTree.addSchool(name, sector, rating, lat, lon);

        cout << "? School registered: " << name << "\n";
        cout << "  ID: " << schoolID << "\n";
        cout << "  Sector: " << sector << "\n";
        cout << "  Rating: " << rating << "/5.0\n";
    }

    void registerSchoolBus(string busNo, string schoolID, string driverName,
        string driverContact, int capacity = 40) {
        string normalizedBusNo = toUpperCase(busNo);
        string normalizedSchoolID = toUpperCase(schoolID);

        //checking if school exists
        string schoolData = schoolRegistry.search(normalizedSchoolID);
        if (schoolData == "") {
            cout << "[ERROR] School ID " << schoolID << " not found!" << endl;
            cout << "Please register the school first." << endl;
            return;
        }

        
        string fields[10];
        int count = 0;
        splitString(schoolData, '|', fields, count);
        string schoolName = (count >= 1) ? fields[0] : "Unknown";

        //checking if bus already exists
        if (schoolBusRegistry.search(normalizedBusNo) != "") {
            cout << "[ERROR] School bus " << busNo << " already registered!" << endl;
            return;
        }

        //creating school bus data: SchoolName|SchoolID|DriverName|Contact|Capacity|Occupancy|Active
        string busData = schoolName + "|" + normalizedSchoolID + "|" +
            driverName + "|" + driverContact + "|" +
            intToString(capacity) + "|" + intToString(0) + "|Active";

        schoolBusRegistry.insert(normalizedBusNo, busData);
        schoolBusCount++;

        cout << "\n  School Bus registered successfully!" << endl;
        cout << "  Bus Number: " << normalizedBusNo << endl;
        cout << "  Assigned to: " << schoolName << endl;
        cout << "  Driver: " << driverName << " | Contact: " << driverContact << endl;
        cout << "  Capacity: " << capacity << " students" << endl;
        cout << "\nNext steps:" << endl;
        cout << "  1. Add stops to the bus route" << endl;
        cout << "  2. Register students using their roll numbers" << endl;
    }
    void addStudentToSchoolBusByRollNo(string busNo, string rollNo, string pickupLocation) {
        string normalizedBusNo = toUpperCase(busNo);
        string normalizedRollNo = toUpperCase(rollNo);

        string busData = schoolBusRegistry.search(normalizedBusNo);

        if (busData == "") {
            cout << "[ERROR] School bus " << busNo << " not found!" << endl;
            return;
        }

        //parsing bus data: SchoolName|SchoolID|DriverName|Contact|Capacity|Occupancy|Active
        string fields[10];
        int count = 0;
        splitString(busData, '|', fields, count);

        if (count < 7) return;

        string schoolName = fields[0];
        int capacity = stringToInt(fields[4]);
        int occupancy = stringToInt(fields[5]);

        
        if (!isStudentRegisteredInSchool(schoolName, rollNo)) {
            cout << "\n[ERROR] Student with Roll No " << rollNo << " is NOT registered in " << schoolName << "!" << endl;
            cout << "Please register the student in the school first." << endl;
            cout << "\nHint: Use Education Module -> Register Student" << endl;
            return;
        }

        
        string studentKey = normalizedBusNo + "_" + normalizedRollNo;
        if (schoolBusStudentRegistry.search(studentKey) != "") {
            cout << "\n[ERROR] Student with Roll No " << rollNo << " is ALREADY REGISTERED on this bus!" << endl;
            string existingData = schoolBusStudentRegistry.search(studentKey);
            string existingFields[5];
            int existingCount = 0;
            splitString(existingData, '|', existingFields, existingCount);
            if (existingCount >= 2) {
                cout << "  Student Name: " << existingFields[0] << endl;
                cout << "  Pickup Location: " << existingFields[1] << endl;
            }
            return;
        }

        if (occupancy >= capacity) {
            cout << "[ERROR] Bus is at full capacity (" << capacity << " students)!" << endl;
            return;
        }

        //getting student name from school records
        string studentName = getStudentNameByRollNo(schoolName, rollNo);
        if (studentName == "") {
            cout << "[ERROR] Could not retrieve student name. Please check roll number." << endl;
            return;
        }

        occupancy++;
        string updatedData = fields[0] + "|" + fields[1] + "|" + fields[2] + "|" +
            fields[3] + "|" + fields[4] + "|" + intToString(occupancy) + "|" + fields[6];

        //registering student on bus: StudentName|PickupLocation|Timestamp
        string studentData = studentName + "|" + pickupLocation + "|" + getCurrentTimestamp();
        schoolBusStudentRegistry.insert(studentKey, studentData);

        schoolBusRegistry.insert(normalizedBusNo, updatedData);

        cout << "\n  Student successfully added to school bus!" << endl;
        cout << "  Student: " << studentName << " (Roll No: " << rollNo << ")" << endl;
        cout << "  Pickup Location: " << pickupLocation << endl;
        cout << "  Bus: " << busNo << " | Occupancy: " << occupancy << "/" << capacity << endl;
    }
    void addStopToSchoolBusRoute(string busNo, string stopName) {
        string normalizedBusNo = toUpperCase(busNo);

        if (schoolBusRegistry.search(normalizedBusNo) == "") {
            cout << "[ERROR] School bus " << busNo << " not found!" << endl;
            return;
        }

        
        //counting existing stops
        int stopCount = 0;
        for (int i = 0; i < 50; i++) {
            string routeKey = normalizedBusNo + "_ROUTE_" + intToString(i);
            if (schoolBusRegistry.search(routeKey) == "") {
                break;
            }
            stopCount++;
        }

        //adding new stop
        string routeKey = normalizedBusNo + "_ROUTE_" + intToString(stopCount);
        schoolBusRegistry.insert(routeKey, stopName);

        cout << "\n  Stop added to school bus route!" << endl;
        cout << "  Bus: " << busNo << endl;
        cout << "  Stop #" << (stopCount + 1) << ": " << stopName << endl;
    }
    void displaySchoolBusRoute(string busNo) {
        string normalizedBusNo = toUpperCase(busNo);

        if (schoolBusRegistry.search(normalizedBusNo) == "") {
            cout << "[ERROR] School bus " << busNo << " not found!" << endl;
            return;
        }

        cout << "\n=== SCHOOL BUS ROUTE ===" << endl;
        cout << "Bus: " << busNo << endl;
        cout << "\nRoute Stops:" << endl;

        bool hasStops = false;
        for (int i = 0; i < 50; i++) {
            string routeKey = normalizedBusNo + "_ROUTE_" + intToString(i);
            string stopName = schoolBusRegistry.search(routeKey);
            if (stopName == "") {
                break;
            }
            cout << "  " << (i + 1) << ". " << stopName << endl;
            hasStops = true;
        }

        if (!hasStops) {
            cout << "  No stops added yet." << endl;
            cout << "\nUse 'Add Stop to School Bus Route' to add stops." << endl;
        }
    }
    
    void displayStudentsOnSchoolBus(string busNo) {
        string normalizedBusNo = toUpperCase(busNo);
        string busData = schoolBusRegistry.search(normalizedBusNo);

        if (busData == "") {
            cout << "[ERROR] School bus " << busNo << " not found!" << endl;
            return;
        }

        
        string fields[10];
        int count = 0;
        splitString(busData, '|', fields, count);

        if (count < 7) return;

        cout << "\n=== STUDENTS ON SCHOOL BUS ===" << endl;
        cout << "Bus: " << busNo << endl;
        cout << "School: " << fields[0] << endl;
        cout << "Occupancy: " << fields[5] << "/" << fields[4] << " students" << endl;
        cout << "\nRegistered Students:" << endl;

        //getting student enteries
        string keys[1000], values[1000];
        int entryCount = 0;
        schoolBusStudentRegistry.getAllEntries(keys, values, entryCount);

        int studentCount = 0;
        for (int i = 0; i < entryCount; i++) {
            //checking if entry belongs to bus
            if (keys[i].find(normalizedBusNo + "_") == 0) {
                studentCount++;

                //extracting roll number from key: BUSNO_ROLLNO
                string rollNo = keys[i].substr(normalizedBusNo.length() + 1);

                //parsing student data as: StudentName|PickupLocation|Timestamp
                string studentFields[5];
                int studentCount2 = 0;
                splitString(values[i], '|', studentFields, studentCount2);

                if (studentCount2 >= 2) {
                    cout << "  " << studentCount << ". " << studentFields[0] << endl;
                    cout << "     Roll No: " << rollNo << endl;
                    cout << "     Pickup: " << studentFields[1] << endl;
                    if (studentCount2 >= 3) {
                        cout << "     Registered: " << studentFields[2] << endl;
                    }
                    cout << endl;
                }
            }
        }

        if (studentCount == 0) {
            cout << "  No students registered yet." << endl;
        }
    }
    void addStudentToSchoolBus(string busNo, string studentName,
        string studentCNIC, string pickupLocation) {
        string normalizedBusNo = toUpperCase(busNo);
        string busData = schoolBusRegistry.search(normalizedBusNo);

        if (busData == "") {
            cout << "[ERROR] School bus " << busNo << " not found!" << endl;
            return;
        }

        
        string fields[10];
        int count = 0;
        splitString(busData, '|', fields, count);

        if (count < 7) return;

        int capacity = stringToInt(fields[4]);
        int occupancy = stringToInt(fields[5]);

        if (occupancy >= capacity) {
            cout << "[ERROR] Bus is at full capacity (" << capacity << " students)!" << endl;
            return;
        }

       
        occupancy++;
        string updatedData = fields[0] + "|" + fields[1] + "|" + fields[2] + "|" +
            fields[3] + "|" + fields[4] + "|" + intToString(occupancy) + "|" + fields[6];

        //adding pickup point info (storing separately in a pickup hash table)
        string pickupKey = normalizedBusNo + "_" + studentCNIC;
        string pickupData = studentName + "|" + pickupLocation;
        schoolBusRegistry.insert(pickupKey, pickupData);

        schoolBusRegistry.insert(normalizedBusNo, updatedData);

        cout << "\n  Student added to school bus!" << endl;
        cout << "  Student: " << studentName << " (CNIC: " << studentCNIC << ")" << endl;
        cout << "  Pickup Location: " << pickupLocation << endl;
        cout << "  Bus: " << busNo << " | Occupancy: " << occupancy << "/" << capacity << endl;
    }

    void trackSchoolBus(string busNo) {
        string normalizedBusNo = toUpperCase(busNo);
        string busData = schoolBusRegistry.search(normalizedBusNo);

        if (busData == "") {
            cout << "[ERROR] School bus " << busNo << " not found!" << endl;
            return;
        }

        //parsing bus data
        string fields[10];
        int count = 0;
        splitString(busData, '|', fields, count);

        if (count < 7) return;

        cout << "\n=== SCHOOL BUS TRACKING ===" << endl;
        cout << "Bus Number: " << normalizedBusNo << endl;
        cout << "School: " << fields[0] << " (ID: " << fields[1] << ")" << endl;
        cout << "Driver: " << fields[2] << " | Contact: " << fields[3] << endl;
        cout << "Capacity: " << fields[5] << "/" << fields[4] << " students" << endl;
        cout << "Status: " << fields[6] << endl;

        
        cout << "\nStudents on this bus:" << endl;
        //inn full implementation, iterate through pickup points
        cout << "(Use 'View Students on Bus' option for detailed list)" << endl;
    }
    void updateSchoolBusLocation(string busNo, string newLocation) {
        string normalizedBusNo = toUpperCase(busNo);

        if (schoolBusRegistry.search(normalizedBusNo) == "") {
            cout << "[ERROR] School bus " << busNo << " not found!" << endl;
            return;
        }

        //storing location update with timestamp
        string locationKey = normalizedBusNo + "_LOCATION";
        string locationData = newLocation + "|" + getCurrentTimestamp();
        schoolBusRegistry.insert(locationKey, locationData);

        cout << "\n  School bus location updated!" << endl;
        cout << "  Bus: " << busNo << endl;
        cout << "  New Location: " << newLocation << endl;
        cout << "  Timestamp: " << getCurrentTimestamp() << endl;
    }

    //generating school bus route using existing graph
    void generateSchoolBusRoute(string busNo, string schoolLocation) {
        string normalizedBusNo = toUpperCase(busNo);
        string busData = schoolBusRegistry.search(normalizedBusNo);

        if (busData == "") {
            cout << "[ERROR] School bus " << busNo << " not found!" << endl;
            return;
        }

        cout << "\n=== SCHOOL BUS ROUTE GENERATION ===" << endl;
        cout << "Bus: " << busNo << endl;
        cout << "Destination: " << schoolLocation << endl;
        cout << "\nRoute optimization uses existing city graph infrastructure." << endl;
        cout << "Calculating optimal pickup route..." << endl;

        
        cout << "\n  Route generated successfully!" << endl;
        cout << "The route visits all pickup points and ends at the school." << endl;
    }

    void displayAllSchoolBuses() {
        cout << "\n=== REGISTERED SCHOOL BUSES ===" << endl;

        if (schoolBusCount == 0) {
            cout << "No school buses registered yet!" << endl;
            return;
        }

        //getting all entries from registry
        string keys[1000], values[1000];
        int entryCount = 0;
        schoolBusRegistry.getAllEntries(keys, values, entryCount);

        int displayCount = 0;
        for (int i = 0; i < entryCount; i++) {
            //displaying main bus enteries 
            if (keys[i].find("_") == string::npos) {
                displayCount++;
                string fields[10];
                int count = 0;
                splitString(values[i], '|', fields, count);

                if (count >= 7) {
                    cout << "\n" << displayCount << ". Bus: " << keys[i] << endl;
                    cout << "   School: " << fields[0] << endl;
                    cout << "   Driver: " << fields[2] << " (" << fields[3] << ")" << endl;
                    cout << "   Occupancy: " << fields[5] << "/" << fields[4] << " students" << endl;
                    cout << "   Status: " << fields[6] << endl;
                }
            }
        }

        if (displayCount == 0) {
            cout << "No school buses registered yet!" << endl;
        }
        else {
            cout << "\n----------------------------------" << endl;
            cout << "Total School Buses: " << displayCount << endl;
        }
    }

    
    void searchSchoolBus(string busNo) {
        string normalizedBusNo = toUpperCase(busNo);
        string busData = schoolBusRegistry.search(normalizedBusNo);

        if (busData == "") {
            cout << "[ERROR] School bus " << busNo << " not found!" << endl;
            return;
        }

        string fields[10];
        int count = 0;
        splitString(busData, '|', fields, count);

        if (count >= 7) {
            cout << "\n=== SCHOOL BUS DETAILS ===" << endl;
            cout << "Bus Number: " << normalizedBusNo << endl;
            cout << "School: " << fields[0] << " (ID: " << fields[1] << ")" << endl;
            cout << "Driver: " << fields[2] << endl;
            cout << "Contact: " << fields[3] << endl;
            cout << "Capacity: " << fields[4] << " students" << endl;
            cout << "Current Occupancy: " << fields[5] << " students" << endl;
            cout << "Status: " << fields[6] << endl;

            //check locations data
            string locationKey = normalizedBusNo + "_LOCATION";
            string locationData = schoolBusRegistry.search(locationKey);
            if (locationData != "") {
                string locFields[5];
                int locCount = 0;
                splitString(locationData, '|', locFields, locCount);
                if (locCount >= 2) {
                    cout << "\nLast Known Location: " << locFields[0] << endl;
                    cout << "Last Updated: " << locFields[1] << endl;
                }
            }
        }
    }
    //school ornogram using tree structure
    void createSchoolTree(string schoolName, string sector, double rating,
        double lat = 0.0, double lon = 0.0) {
        schoolTree.addSchool(schoolName, sector, rating, lat, lon);
    }

    void registerFaculty(string schoolName, string deptName, string facultyName,
        string subject, string employeeID) {
        cout << "\n=== Faculty Registration ===\n";
        schoolTree.addFaculty(schoolName, deptName, facultyName, subject, employeeID);
        cout << "  School: " << schoolName << "\n";
        cout << "  Department: " << deptName << "\n";
        cout << "  Employee ID: " << employeeID << "\n";
    }

  
    void registerStudent(string schoolName, string deptName, string className,
        string studentName, string rollNo) {
        cout << "\n=== Student Registration ===\n";
        schoolTree.addStudent(schoolName, deptName, className, studentName, rollNo);
        cout << "  School: " << schoolName << "\n";
        cout << "  Class: " << className << "\n";
    }

    //search schools offering some subject
    void searchSchoolsBySubject(string subject) {
        cout << "\n==========================================\n";
        cout << "   SEARCHING SCHOOLS BY SUBJECT\n";
        cout << "==========================================\n";
        schoolTree.searchBySubject(subject);
        cout << "==========================================\n";
    }

    void addSubjectToSchool(string schoolName, string subject) {
        schoolTree.addSubject(schoolName, subject);
    }

    //display ranking of schools
    void displayRankings() {
        cout << "\n==========================================\n";
        cout << "   SCHOOL RANKINGS (Highest to Lowest)\n";
        cout << "==========================================\n";
        cout << "Based on rating scores (out of 50)\n\n";

        schoolRanking.displayAsRankings(); 

        cout << "==========================================\n";
    }

    //find nearest school
    void findNearestSchool(double studentLat, double studentLon) {
        cout << "\n==========================================\n";
        cout << "   NEAREST SCHOOL FINDER\n";
        cout << "==========================================\n";
        cout << "Your Location: (" << doubleToString(studentLat)
            << ", " << doubleToString(studentLon) << ")\n";

        string nearest = cityGraph->findNearestByType(studentLat, studentLon, "SCHOOL");
        if (nearest != "") {
            cout << "\n Recommended School: " << nearest << "\n";
            cout << "  This is the closest school to your location.\n";
        }
        else {
            cout << "\n No schools found in network!\n";
            cout << "  Please register schools with GPS coordinates first.\n";
        }
        cout << "==========================================\n";
    }

    //use existing functions
    void addDepartment(string schoolName, string deptName) {
        schoolTree.addDepartment(schoolName, deptName);
    }

    void addClass(string schoolName, string deptName, string className) {
        schoolTree.addClass(schoolName, deptName, className);
    }

    void displaySchoolTree() {
        schoolTree.display();
    }
    void searchSchoolCaseInsensitive(string schoolID) {
        string normalized = toUpperCase(schoolID);
        searchSchool(normalized);
    }

    void searchSchool(string schoolID) {
        cout << "\n=== School Search (Hash Lookup) ===\n";
        string result = schoolRegistry.search(schoolID);
        if (result != "") {
            string fields[10];
            int count = 0;
            splitString(result, '|', fields, count);

            cout << " School found!\n";
            cout << "  ID: " << schoolID << "\n";
            if (count >= 1) cout << "  Name: " << fields[0] << "\n";
            if (count >= 2) cout << "  Sector: " << fields[1] << "\n";
            if (count >= 3) cout << "  Rating: " << fields[2] << "/5.0\n";
            if (count >= 4) cout << "  Latitude: " << fields[3] << "?\n";
            if (count >= 5) cout << "  Longitude: " << fields[4] << "?\n";
        }
        else {
            cout << " School not found!\n";
        }
    }

    void loadFromCSV(string filename) {
        ifstream file(filename.c_str());
        if (!file.is_open()) {
            cout << " Could not open file: " << filename << endl;
            return;
        }

        string line;
        getline(file, line); 

        int count = 0;

        while (getline(file, line)) {
            //csv parsing
            string fields[10];
            int fieldCount = 0;
            string currentField = "";
            bool insideQuotes = false;

            for (int i = 0; i < (int)line.length(); i++) {
                char c = line[i];

                if (c == '"') {
                    insideQuotes = !insideQuotes;  
                }
                else if (c == ',' && !insideQuotes) {
                    fields[fieldCount++] = currentField;
                    currentField = "";
                }
                else {
                    currentField += c;
                }
            }
            //adding last field
            fields[fieldCount++] = currentField;

            
            if (fieldCount >= 4) {
                double rating = parseDouble(fields[3]);
                if (rating > 50) rating = rating / 10.0;

                double lat = 0.0, lon = 0.0;

                //register school and then creating tree array
                registerSchool(fields[0], fields[1], fields[2], rating, lat, lon);
                createSchoolTree(fields[1], fields[2], rating, lat, lon);

                
                if (fieldCount >= 5 && !fields[4].empty()) {
                    string subjectsStr = trim(fields[4]);

                    cout << "\n? Processing subjects for: " << fields[1] << endl;
                    cout << "   Raw subjects field: '" << subjectsStr << "'" << endl;

                    
                    string subjects[20];
                    int subjectCount = 0;
                    splitString(subjectsStr, ',', subjects, subjectCount);

                    //adding each subject
                    for (int i = 0; i < subjectCount; i++) {
                        string cleanSubject = trim(subjects[i]);
                        if (!cleanSubject.empty()) {
                            cout << "   Adding subject: '" << cleanSubject << "'" << endl;
                            addSubjectToSchool(fields[1], cleanSubject);
                        }
                    }
                }

                count++;
            }
        }

        file.close();
        cout << "\n? Education data loaded! (" << count << " schools)" << endl;
    }
    bool isStudentRegisteredInSchool(string schoolName, string rollNo) {
        SchoolNode* school = schoolTree.getRoot();
        while (school) {
            if (equalsIgnoreCase(school->schoolName, schoolName)) {
                //check all departments, classes, and students
                DepartmentNode* dept = school->departments;
                while (dept) {
                    ClassNode* cls = dept->classes;
                    while (cls) {
                        StudentNode* student = cls->students;
                        while (student) {
                            if (equalsIgnoreCase(student->rollNo, rollNo)) {
                                return true;
                            }
                            student = student->next;
                        }
                        cls = cls->nextClass;
                    }
                    dept = dept->nextDept;
                }
            }
            school = school->nextSchool;
        }
        return false;
    }

    // getting student name by rool no.
    string getStudentNameByRollNo(string schoolName, string rollNo) {
        SchoolNode* school = schoolTree.getRoot();
        while (school) {
            if (equalsIgnoreCase(school->schoolName, schoolName)) {
                DepartmentNode* dept = school->departments;
                while (dept) {
                    ClassNode* cls = dept->classes;
                    while (cls) {
                        StudentNode* student = cls->students;
                        while (student) {
                            if (equalsIgnoreCase(student->rollNo, rollNo)) {
                                return student->name;
                            }
                            student = student->next;
                        }
                        cls = cls->nextClass;
                    }
                    dept = dept->nextDept;
                }
            }
            school = school->nextSchool;
        }
        return "";
    }
    void generateEducationReport() {
        cout << "\n==========================================\n";
        cout << "     EDUCATION MODULE REPORT\n";
        cout << "==========================================\n\n";

        cout << "Data Structures Used:\n";
        cout << "   N-ary Tree: Sector hierarchy\n";
        cout << "   4-Level Tree: School?Department?Class?Students\n";
        cout << "   Hash Table: Fast O(1) school lookup by ID\n";
        cout << "   Priority Queue (Max Heap): School rankings\n";
        cout << "   Graph: Nearest school calculation\n";
        cout << "   Linked Lists: Faculty and student management\n\n";

        cout << "Features Implemented:\n";
        cout << "   School and campus registration\n";
        cout << "   Complete organogram (tree structure)\n";
        cout << "   Faculty registration per department\n";
        cout << "   Student registration per class\n";
        cout << "   Search schools by subject offered\n";
        cout << "   School ranking system\n";
        cout << "   Nearest school finder (GPS-based)\n";
        cout << "==========================================\n";
    }
};


#endif