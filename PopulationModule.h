
#ifndef POPULATON_MODULE_H
#define POPULATION_MODULE_H
#pragma once
#include<iostream>
#include"NaryTree.h"
#include"FamilyTree.h"
#include"HashTable.h"
#include"PassengerQueue.h"
#include"HelperFunctions.h"
#include<fstream>
using namespace std;
class PopulationModule {
private:
    NaryTree sectorHierarchy;
    FamilyTree* familyTrees[50];
    int familyCount;
    HashTable citizenRegistry;
    PassengerQueue surveyQueue;
   

    int countAllHouses() {
        NaryTreeNode* root = sectorHierarchy.getRoot();
        if (!root) return 0;

        int houseCount = 0;

        //traversal: Islamabad -> Sectors -> Streets -> Houses
        NaryTreeNode* sector = root->firstChild;
        while (sector) {
            NaryTreeNode* street = sector->firstChild;
            while (street) {
                NaryTreeNode* house = street->firstChild;
                while (house) {
                    houseCount++;
                    house = house->nextSibling;
                }
                street = street->nextSibling;
            }
            sector = sector->nextSibling;
        }

        return houseCount;
    }

public:
    PopulationModule() : familyCount(0) {
        for (int i = 0; i < 50; i++) {
            familyTrees[i] = nullptr;
        }
    }

    ~PopulationModule() {
        for (int i = 0; i < familyCount; i++) {
            delete familyTrees[i];
        }
    }

    void createSectorTree(string sectorName) {
        sectorHierarchy.setRoot(sectorName);
    }

    void addStreetToSector(string parentName, string streetName) {
        if (sectorHierarchy.addChild(parentName, streetName)) {
            cout << " Street added: " << streetName << "\n";
        }
        else {
            cout << " Parent sector not found!\n";
        }
    }


    void createFamilyTree(string headName, int age, string cnic) {
        cout << "\n========================================" << endl;
        cout << "     CREATE FAMILY TREE" << endl;
        cout << "========================================" << endl;

        if (familyCount >= 50) {
            cout << " ERROR: Maximum family limit reached (50 families)!" << endl;
            cout << "   Cannot create more family trees." << endl;
            return;
        }

        //validating CNIC format
        if (!isValidCNIC(cnic)) {
            cout << " ERROR: Invalid CNIC format!" << endl;
            cout << "   Required format: 12345-1234567-1" << endl;
            cout << "   Your input: " << cnic << endl;
            return;
        }
        string normalizedCNIC = "";
        for (int i = 0; i < cnic.length(); i++) {
            if (cnic[i] != ' ' && cnic[i] != '-') {
                normalizedCNIC += cnic[i];
            }
        }

        //checking if citizen is registered
        string citizenData = citizenRegistry.search(normalizedCNIC);

        if (citizenData == "") {
            cout << " ERROR: Citizen not registered!" << endl;
            cout << "   CNIC: " << cnic << " is not in the citizen registry." << endl;
            cout << endl;
            cout << "    TIP: Register the citizen first using option 3 or 4." << endl;
            return;
        }

        //edg case validating name matches registered citizen
        string fields[10];
        int fieldCount = 0;
        splitString(citizenData, '|', fields, fieldCount);

        if (fieldCount >= 1) {
            string registeredName = fields[0];
            //case insesnsitive
            if (!equalsIgnoreCase(trim(headName), trim(registeredName))) {
                cout << "  WARNING: Name mismatch!" << endl;
                cout << "   Input name: " << headName << endl;
                cout << "   Registered name: " << registeredName << endl;
                cout << endl;
                cout << "   Do you want to continue with registered name? (y/n): ";

                char choice;
                cin >> choice;
                cin.ignore();

                if (choice == 'y' || choice == 'Y') {
                    headName = registeredName; 
                }
                else {
                    cout << "   Operation cancelled." << endl;
                    return;
                }
            }
        }

       
        //age validation validation
        if (age < 18) {
            cout << " WARNING: Head of family is under 18 years old!" << endl;
            cout << "   Age: " << age << " years" << endl;
            cout << "   Do you want to continue? (y/n): ";

            char choice;
            cin >> choice;
            cin.ignore();

            if (choice != 'y' && choice != 'Y') {
                cout << "   Operation cancelled." << endl;
                return;
            }
        }
        familyTrees[familyCount] = new FamilyTree();
        familyTrees[familyCount]->setRoot(headName, age, cnic, "Head of Family");

        cout << "\n Family tree created successfully!" << endl;
        cout << "   Family ID: " << (familyCount + 1) << endl;
        cout << "   Head: " << headName << " (Age: " << age << ")" << endl;
        cout << "   CNIC: " << cnic << endl;

        familyCount++;
        cout << "========================================" << endl;
    }


    void displayFamilyTree(int familyIdx) {
        cout << "\n========================================" << endl;
        cout << "     DISPLAY FAMILY TREE" << endl;
        cout << "========================================" << endl;

        //edge case cheking if any families exist
        if (familyCount == 0) {
            cout << "  No family trees created yet!" << endl;
            cout << "   Use option 5 to create a family tree first." << endl;
            cout << "========================================" << endl;
            return;
        }

        //edg case validating family index
        if (familyIdx < 0 || familyIdx >= familyCount) {
            cout << " ERROR: Invalid family index!" << endl;
            cout << "   Valid range: 0 to " << (familyCount - 1) << endl;
            cout << "   Your input: " << familyIdx << endl;
            cout << endl;

            
            cout << "Available families:" << endl;
            for (int i = 0; i < familyCount; i++) {
                PersonNode* head = familyTrees[i]->getRoot();
                if (head) {
                    cout << "   " << i << ". Family of " << head->name
                        << " (CNIC: " << head->cnic << ")" << endl;
                }
            }
            cout << "========================================" << endl;
            return;
        }

        //edg case checking if family tree is empty
        if (!familyTrees[familyIdx]->getRoot()) {
            cout << "  Family tree #" << familyIdx << " is empty!" << endl;
            cout << "========================================" << endl;
            return;
        }
        cout << "\nFamily Tree #" << familyIdx << ":" << endl;
        familyTrees[familyIdx]->display();

        cout << "========================================" << endl;
    }

    bool isValidCNIC(string cnic) {
        //format of cnic: 61101-1234567-1
        if (cnic.length() != 15) return false;
        if (cnic[5] != '-' || cnic[13] != '-') return false;

        //checking all other characters are digits
        for (int i = 0; i < cnic.length(); i++) {
            if (i == 5 || i == 13) continue;
            if (cnic[i] < '0' || cnic[i] > '9') return false;
        }
        return true;
    }

    void registerCitizen(string cnic, string name, int age, string occupation,
        string sector, string gender, string houseNo = "") {

        //edge cases: CNIC format validation
        if (!isValidCNIC(cnic)) {
            cout << "   ERROR: Invalid CNIC format!" << endl;
            cout << "   Required format: 12345-1234567-1" << endl;
            cout << "   Your input: " << cnic << endl;
            return;
        }

        //edge case: name validation
        name = trim(name);
        if (name.empty() || name.length() < 2) {
            cout << "  ERROR: Invalid name (too short)" << endl;
            return;
        }

        //age validation edge case
        if (age < 0) {
            cout << "   ERROR: Invalid age (" << age << ")" << endl;
            cout << "   Age must be greater than 0" << endl;
            return;
        }
        if (gender != "M" && gender != "F" && gender != "m" && gender != "f" &&
            gender != "U" && gender != "u") {
            cout << " ERROR: Gender must be 'M', 'F', or 'U' (Unknown)" << endl;
            return;
        }
        gender = toUpperCase(gender);

        //edge case: Check for duplicate CNIC
        if (citizenRegistry.search(cnic) != "") {
            cout << " ERROR: Citizen with CNIC " << cnic << " already registered!" << endl;
            return;
        }
        string normalizedCNIC = "";
        for (int i = 0; i < cnic.length(); i++) {
            if (cnic[i] != ' ' && cnic[i] != '-') {
                normalizedCNIC += cnic[i];
            }
        }
        string data = name + "|" + intToString(age) + "|" + occupation + "|" +sector + "|" + gender + "|" + houseNo; 
       
        citizenRegistry.insert(normalizedCNIC, data);
        if (!houseNo.empty()) {
            cout << " Citizen registered: " << name
                << " (House: " << houseNo << ", Sector: " << sector << ")" << endl;
        }
        else {
            cout << " Citizen registered: " << name
                << " (CNIC: " << normalizedCNIC << ")" << endl;
        }
    }


    void searchCitizen(string cnic) {
        cout << "\n=== Citizen Search (Hash Lookup by CNIC) ===" << endl;
        string normalizedCNIC = "";
        for (int i = 0; i < cnic.length(); i++) {
            if (cnic[i] != ' ' && cnic[i] != '-') {
                normalizedCNIC += cnic[i];
            }
        }

        string result = citizenRegistry.search(normalizedCNIC);

        if (result != "") {
            string fields[10];
            int count = 0;
            splitString(result, '|', fields, count);

            cout << "Citizen found!" << endl;
            cout << "  CNIC: " << normalizedCNIC << endl;
            if (count >= 1) cout << "  Name: " << fields[0] << endl;
            if (count >= 2) cout << "  Age: " << fields[1] << endl;
            if (count >= 3) cout << "  Occupation: " << fields[2] << endl;
            if (count >= 4) cout << "  Sector: " << fields[3] << endl;
            if (count >= 5) cout << "  Gender: " << fields[4] << endl;
            if (count >= 6 && !fields[5].empty()) { 
                cout << "  House: " << fields[5] << endl;
            }
        }
        else {
            cout << " Citizen not found!" << endl;
        }
    }


    void addToSurveyQueue(string citizenName, string surveyType) {
        surveyQueue.enqueue(citizenName, surveyType);
        cout << " Added to survey queue: " << citizenName << "\n";
    }

    void processSurvey() {
        string name, surveyType;
        if (surveyQueue.dequeue(name, surveyType)) {
            cout << " Processing survey for: " << name << " (Type: " << surveyType << ")\n";
        }
        else {
            cout << " Survey queue is empty!\n";
        }
    }

    void loadFromCSV(string filename) {
        ifstream file(filename.c_str());
        if (!file.is_open()) {
            cout << " Could not open file: " << filename << endl;
            return;
        }

        // creating Islamabad root if doesn't exist
        if (!sectorHierarchy.getRoot()) {
            cout << "Creating Islamabad root node..." << endl;
            sectorHierarchy.setRoot("Islamabad");
        }

        string line;
        getline(file, line); 

        cout << "\nAnalyzing CSV data..." << endl;
        struct LocationData {
            string sector;
            string street;    
            string houseNo;
        };

        LocationData locations[1000];
        int locationCount = 0;

        string uniqueSectors[100];
        int sectorCount = 0;

        int citizenCount = 0;
        //processing csv
        while (getline(file, line)) {
            string fields[10];
            int fieldCount = 0;
            splitString(line, ',', fields, fieldCount);

            //CNIC, Name, Age, Sector, Street, HouseNo, Occupation
            if (fieldCount >= 7) {
                string cnic = trim(fields[0]);
                string name = trim(fields[1]);
                int age = stringToInt(fields[2]);
                string sector = trim(fields[3]);
                string streetNum = trim(fields[4]);     
                string houseNo = trim(fields[5]);          
                string occupation = trim(fields[6]);

                string streetName = "Street " + streetNum;
                bool sectorExists = false;
                for (int i = 0; i < sectorCount; i++) {
                    if (equalsIgnoreCase(uniqueSectors[i], sector)) {
                        sectorExists = true;
                        break;
                    }
                }

                if (!sectorExists && sectorCount < 100) {
                    uniqueSectors[sectorCount] = sector;
                    sectorCount++;
                }
                if (locationCount < 1000) {
                    locations[locationCount].sector = sector;
                    locations[locationCount].street = streetName;
                    locations[locationCount].houseNo = "House " + houseNo;
                    locationCount++;
                }
                registerCitizen(cnic, name, age, occupation, sector, "U");
                citizenCount++;
            }
        }

        file.close();
        cout << "\nBuilding sector hierarchy..." << endl;
        for (int i = 0; i < sectorCount; i++) {
            if (sectorHierarchy.addChild("Islamabad", uniqueSectors[i])) {
                cout << "  Added sector: " << uniqueSectors[i] << endl;
            }
        }
        cout << "\nAdding streets to sectors..." << endl;

        for (int i = 0; i < locationCount; i++) {
            //checking if this street already added
            bool streetExists = false;
            for (int j = 0; j < i; j++) {
                if (equalsIgnoreCase(locations[j].sector, locations[i].sector) &&
                    equalsIgnoreCase(locations[j].street, locations[i].street)) {
                    streetExists = true;
                    break;
                }
            }

            if (!streetExists) {
                if (sectorHierarchy.addChild(locations[i].sector, locations[i].street)) {
                    cout << "   Added " << locations[i].street
                        << " to " << locations[i].sector << endl;
                }
            }
        }
        cout << "\nAdding houses to streets..." << endl;

        for (int i = 0; i < locationCount; i++) {
            //checking if this house already added
            bool houseExists = false;
            for (int j = 0; j < i; j++) {
                if (equalsIgnoreCase(locations[j].sector, locations[i].sector) &&
                    equalsIgnoreCase(locations[j].street, locations[i].street) &&
                    equalsIgnoreCase(locations[j].houseNo, locations[i].houseNo)) {
                    houseExists = true;
                    break;
                }
            }

            if (!houseExists) {
                if (sectorHierarchy.addChild(locations[i].street, locations[i].houseNo)) {
                    cout << "   Added " << locations[i].houseNo
                        << " to " << locations[i].street << endl;
                }
            }
        }
        cout << "\n========================================" << endl;
        cout << "CSV IMPORT COMPLETE" << endl;
        cout << "========================================" << endl;
        cout << "Sectors: " << sectorCount << endl;
        //counting unique sectors
        int uniqueStreetCount = 0;
        for (int i = 0; i < locationCount; i++) {
            bool isDuplicate = false;
            for (int j = 0; j < i; j++) {
                if (equalsIgnoreCase(locations[j].sector, locations[i].sector) &&
                    equalsIgnoreCase(locations[j].street, locations[i].street)) {
                    isDuplicate = true;
                    break;
                }
            }
            if (!isDuplicate) uniqueStreetCount++;
        }

        cout << "Streets: " << uniqueStreetCount << endl;
        cout << "Houses: " << locationCount << endl;
        cout << "Citizens: " << citizenCount << endl;
        cout << "========================================\n" << endl;
    }
    void generateAgeDistribution() {
        cout << "\n==========================================\n";
        cout << "     AGE DISTRIBUTION REPORT\n";
        cout << "==========================================\n\n";
        int ageGroups[7] = { 0 };
        int totalCitizens = 0;
        string keys[1000];
        string values[1000];
        int count = 0;
        citizenRegistry.getAllEntries(keys, values, count);

        //process all citizens
        for (int i = 0; i < count; i++) {
            string fields[10];
            int fieldCount = 0;
            splitString(values[i], '|', fields, fieldCount);

            if (fieldCount >= 2) {
                int age = stringToInt(fields[1]);
                totalCitizens++;

                //categorizing by age group
                if (age <= 10) ageGroups[0]++;
                else if (age <= 20) ageGroups[1]++;
                else if (age <= 30) ageGroups[2]++;
                else if (age <= 40) ageGroups[3]++;
                else if (age <= 50) ageGroups[4]++;
                else if (age <= 60) ageGroups[5]++;
                else ageGroups[6]++;
            }
        }
        cout << "Age Group    Count    Percentage\n";
        cout << "------------------------------------\n";

        string groupNames[7] = { "0-10 years", "11-20 years", "21-30 years",
                                "31-40 years", "41-50 years", "51-60 years", "61+ years" };

        for (int i = 0; i < 7; i++) {
            cout << groupNames[i];
            for (int j = groupNames[i].length(); j < 13; j++) cout << " ";

            cout << ageGroups[i];
            string countStr = intToString(ageGroups[i]);
            for (int j = countStr.length(); j < 9; j++) cout << " ";
            if (totalCitizens > 0) {
                double percentage = (ageGroups[i] * 100.0) / totalCitizens;
                cout << fixed << setprecision(2) << percentage << "%";
            }
            else {
                cout << "0.00%";
            }

            cout << "\n";
        }

        cout << "\n------------------------------------\n";
        cout << "Total Citizens Analyzed: " << totalCitizens << "\n";

    }
void generateOccupationSummary() {
    cout << "\n==========================================\n";
    cout << "     OCCUPATION SUMMARY REPORT\n";
    cout << "==========================================\n\n";

    struct OccupationData {
        string name;
        int count;
    };

    OccupationData occupations[100];
    int occupationCount = 0;

    string keys[1000];
    string values[1000];
    int citizenCount = 0;
    citizenRegistry.getAllEntries(keys, values, citizenCount);

    for (int i = 0; i < citizenCount; i++) {
        string fields[10];
        int fieldCount = 0;
        splitString(values[i], '|', fields, fieldCount);

        if (fieldCount >= 3) {
            string occupation = trim(fields[2]);
            //handling empty or unknown population
            if (occupation == "" || occupation == " " || occupation == "N/A") {
                occupation = "Unemployed/Not Specified";
            }
            bool found = false;
            for (int j = 0; j < occupationCount; j++) {
                if (equalsIgnoreCase(occupations[j].name, occupation)) {
                    occupations[j].count++;
                    found = true;
                    break;
                }
            }

            if (!found && occupationCount < 100) {
                occupations[occupationCount].name = occupation;
                occupations[occupationCount].count = 1;
                occupationCount++;
            }
        }
    }

    int totalWorking = citizenCount;

    //sorting by count using bubble sorting /highest first
    for (int i = 0; i < occupationCount - 1; i++) {
        for (int j = 0; j < occupationCount - i - 1; j++) {
            if (occupations[j].count < occupations[j + 1].count) {
                OccupationData temp = occupations[j];
                occupations[j] = occupations[j + 1];
                occupations[j + 1] = temp;
            }
        }
    }
    cout << "Rank  Occupation               Count    Percentage\n";
    cout << "---------------------------------------------------\n";

    for (int i = 0; i < occupationCount; i++) {
       
        cout << (i + 1);
        if (i + 1 < 10) cout << ".    ";
        else cout << ".   ";

        //occupation name
        cout << occupations[i].name;
        int nameLength = occupations[i].name.length();
        if (nameLength < 20) {
            for (int j = nameLength; j < 20; j++) cout << " ";
        }
        else {
            cout << " ";
        }
        cout << occupations[i].count;

        string countStr = intToString(occupations[i].count);
        for (int j = countStr.length(); j < 9; j++) cout << " ";

        if (totalWorking > 0) {
            double percentage = (occupations[i].count * 100.0) / totalWorking;
            cout << fixed << setprecision(2) << percentage << "%";
        }
        else {
            cout << "0.00%";
        }

        cout << "\n";
    }

    cout << "\n---------------------------------------------------\n";
    cout << "Total Population Analyzed: " << totalWorking << "\n";
    cout << "Unique Occupations Found: " << occupationCount << "\n";

    if (occupationCount > 0) {
        cout << "\n=== INSIGHTS ===\n";

        double topPercentage = (occupations[0].count * 100.0) / totalWorking;
        cout << "Most Common: " << occupations[0].name
            << " (" << occupations[0].count << " people, "
            << fixed << setprecision(2) << topPercentage << "%)\n";

        if (occupationCount > 1) {
            double leastPercentage = (occupations[occupationCount - 1].count * 100.0) / totalWorking;
            cout << "Least Common: " << occupations[occupationCount - 1].name
                << " (" << occupations[occupationCount - 1].count << " people, "
                << fixed << setprecision(2) << leastPercentage << "%)\n";
        }
        if (occupationCount >= 3) {
            cout << "\nTop 3 Occupations:\n";
            for (int i = 0; i < 3 && i < occupationCount; i++) {
                double percentage = (occupations[i].count * 100.0) / totalWorking;
                cout << "  " << (i + 1) << ". " << occupations[i].name
                    << " - " << fixed << setprecision(2) << percentage
                    << "% of population\n";
            }
        }
    }

    cout << "==========================================\n";
}


    void generatePopulationDensity() {
        cout << "\n==========================================\n";
        cout << "     POPULATION DENSITY REPORT\n";
        cout << "==========================================\n\n";

        struct SectorData {
            string name;
            int population;
            double area; 
        };

        SectorData sectors[50];
        int sectorCount = 0;

        //getiing all citizens and count by sector
        string keys[1000];
        string values[1000];
        int citizenCount = 0;
        citizenRegistry.getAllEntries(keys, values, citizenCount);

        //processing each citizen
        for (int i = 0; i < citizenCount; i++) {
            string fields[10];
            int fieldCount = 0;
            splitString(values[i], '|', fields, fieldCount);

            if (fieldCount >= 4) {
                string sector = fields[3];  

                bool found = false;
                for (int j = 0; j < sectorCount; j++) {
                    if (sectors[j].name == sector) {
                        sectors[j].population++;
                        found = true;
                        break;
                    }
                }

                if (!found && sectorCount < 50) {
                    sectors[sectorCount].name = sector;
                    sectors[sectorCount].population = 1;

                    sectors[sectorCount].area = 4.0;  //default 4 sq km

                    sectorCount++;
                }
            }
        }

        int totalPopulation = citizenCount;
        double totalArea = 0;

        for (int i = 0; i < sectorCount; i++) {
            totalArea += sectors[i].area;
        }

        //sorting by density
        for (int i = 0; i < sectorCount - 1; i++) {
            for (int j = 0; j < sectorCount - i - 1; j++) {
                double density1 = sectors[j].population / sectors[j].area;
                double density2 = sectors[j + 1].population / sectors[j + 1].area;
                if (density1 < density2) {
                    SectorData temp = sectors[j];
                    sectors[j] = sectors[j + 1];
                    sectors[j + 1] = temp;
                }
            }
        }

        cout << "Sector      Population  Area(sqkm)  Density(per sqkm)\n";
        cout << "----------------------------------------------------\n";

        for (int i = 0; i < sectorCount; i++) {
            cout << sectors[i].name;
            for (int j = sectors[i].name.length(); j < 12; j++) cout << " ";

            cout << sectors[i].population;
            for (int j = intToString(sectors[i].population).length(); j < 11; j++)
                cout << " ";

            cout << fixed << setprecision(1) << sectors[i].area;
            for (int j = 0; j < 9; j++) cout << " "; 

            double density = sectors[i].population / sectors[i].area;
            cout << fixed << setprecision(2) << density << "\n";
        }

        cout << "\n----------------------------------------------------\n";
        cout << "Total Population: " << totalPopulation << "\n";
        cout << "Total Area: " << fixed << setprecision(1) << totalArea << " kmsq\n";

        double averageDensity = (totalArea > 0) ? (totalPopulation / totalArea) : 0.0;
        cout << "Average Density: " << fixed << setprecision(2) << averageDensity << " people/kmsq\n";
        
        int totalHouses = countAllHouses();
        if (totalHouses > 0) {
            cout << "\n Infrastructure Statistics:" << endl;
            cout << "   Total Houses: " << totalHouses << endl;
            cout << "   Avg Occupancy: " << fixed << setprecision(2)
                << (double)totalPopulation / totalHouses << " people/house" << endl;
        }

        cout << "==========================================\n";
    }
    void generateGenderRatio() {
        cout << "\n==========================================\n";
        cout << "       GENDER RATIO REPORT\n";
        cout << "==========================================\n\n";

        int maleCount = 0;
        int femaleCount = 0;
        int unknownCount = 0;

        string keys[1000];
        string values[1000];
        int citizenCount = 0;
        citizenRegistry.getAllEntries(keys, values, citizenCount);

        for (int i = 0; i < citizenCount; i++) {
            string fields[10];
            int fieldCount = 0;
            splitString(values[i], '|', fields, fieldCount);

            if (fieldCount >= 5) {
                string gender = fields[4];

                if (gender == "M" || gender == "m" || gender == "Male") {
                    maleCount++;
                }
                else if (gender == "F" || gender == "f" || gender == "Female") {
                    femaleCount++;
                }
                else {
                    unknownCount++;
                }
            }
        }

        int totalCitizens = maleCount + femaleCount + unknownCount;

        cout << "Gender Distribution:\n";
        cout << "------------------------------------\n";

        cout << "Male:       " << maleCount << " (";
        if (totalCitizens > 0) {
            double malePercent = (maleCount * 100.0) / totalCitizens;
            cout << fixed << setprecision(2) << malePercent;
        }
        else {
            cout << "0.00";
        }
        cout << "%)\n";

        cout << "Female:     " << femaleCount << " (";
        if (totalCitizens > 0) {
            double femalePercent = (femaleCount * 100.0) / totalCitizens;
            cout << fixed << setprecision(2) << femalePercent;
        }
        else {
            cout << "0.00";
        }
        cout << "%)\n";

        if (unknownCount > 0) {
            cout << "Unknown:    " << unknownCount << " (";
            double unknownPercent = (unknownCount * 100.0) / totalCitizens;
            cout << fixed << setprecision(2) << unknownPercent << "%)\n";
        }

        cout << "\n------------------------------------\n";
        cout << "Total Citizens: " << totalCitizens << "\n";

        if (maleCount > 0 && femaleCount > 0) {
            cout << "\nMale:Female Ratio = ";

            //calculating GCD for simplification
            int gcd_val = 1;
            int a = maleCount, b = femaleCount;
            while (b != 0) {
                int temp = b;
                b = a % b;
                a = temp;
            }
            gcd_val = a;

            cout << (maleCount / gcd_val) << ":" << (femaleCount / gcd_val);

        }
        else if (unknownCount == totalCitizens) {
            cout << "\n Note: All citizens have unspecified gender\n";
            cout << "   Consider adding gender data for better analysis\n";
        }

        cout << "==========================================\n";
    }


    void generateCompletePopulationReport() {
        cout << "\n******************************************\n";
        cout << "*   COMPLETE POPULATION ANALYSIS REPORT  *\n";
        cout << "******************************************\n";

        generateAgeDistribution();
        cout << "\n";
        generateOccupationSummary();
        cout << "\n";
        generatePopulationDensity();
        cout << "\n";
        generateGenderRatio();

        cout << "\n******************************************\n";
        cout << "*        REPORT GENERATION COMPLETE      *\n";
        cout << "******************************************\n";
    }

    double calculateSectorDensity(string sectorName) {
        string keys[10000], values[10000];
        int entryCount = 0;
        citizenRegistry.getAllEntries(keys, values, entryCount);

        int sectorPopulation = 0;
        for (int i = 0; i < entryCount; i++) {
            string fields[10];
            int count = 0;
            splitString(values[i], '|', fields, count);

            if (count >= 4 && equalsIgnoreCase(fields[3], sectorName)) {
                sectorPopulation++;
            }
        }

        double sectorArea = 2.0;
        double density = sectorPopulation / sectorArea;

        return density;
    }

    void generatePopulationHeatmap() {
        cout << endl;
        cout << "========================================" << endl;
        cout << "     POPULATION DENSITY HEATMAP" << endl;
        cout << "========================================\n" << endl;

        string keys[10000], values[10000];
        int entryCount = 0;
        citizenRegistry.getAllEntries(keys, values, entryCount);

        struct SectorDensity {
            string sectorName;
            int population;
            double density;
        };

        SectorDensity sectors[100];
        int sectorCount = 0;
        for (int i = 0; i < entryCount; i++) {
            string fields[10];
            int count = 0;
            splitString(values[i], '|', fields, count);

            if (count >= 4) {
                string sector = fields[3];

                //checking if sector already exists
                bool found = false;
                for (int j = 0; j < sectorCount; j++) {
                    if (equalsIgnoreCase(sectors[j].sectorName, sector)) {
                        sectors[j].population++;
                        found = true;
                        break;
                    }
                }

                if (!found && sectorCount < 100) {
                    sectors[sectorCount].sectorName = sector;
                    sectors[sectorCount].population = 1;
                    sectors[sectorCount].density = 0.0;
                    sectorCount++;
                }
            }
        }

        for (int i = 0; i < sectorCount; i++) {
            sectors[i].density = sectors[i].population / 2.0;
        }

        //sort by density using bubble sort
        for (int i = 0; i < sectorCount - 1; i++) {
            for (int j = 0; j < sectorCount - i - 1; j++) {
                if (sectors[j].density < sectors[j + 1].density) {
                    SectorDensity temp = sectors[j];
                    sectors[j] = sectors[j + 1];
                    sectors[j + 1] = temp;
                }
            }
        }
        cout << ">> HIGH DENSITY AREAS (>500 people/kmsq):" << endl;
        bool foundHigh = false;
        for (int i = 0; i < sectorCount; i++) {
            if (sectors[i].density > 500) {
                foundHigh = true;
                cout << "   * " << sectors[i].sectorName << ": "
                    << sectors[i].population << " people | ";

                cout << fixed << setprecision(2) << sectors[i].density << " people/kmsq" << endl;

                cout << "      [";
                int barLength = (int)(sectors[i].density / 20);
                if (barLength > 50) barLength = 50;
                for (int j = 0; j < barLength; j++) cout << "#";
                cout << "]" << endl;
            }
        }
        if (!foundHigh) cout << "   None" << endl;

        cout << "\n>> MEDIUM DENSITY AREAS (200-500 people/kmsq):" << endl;
        bool foundMedium = false;
        for (int i = 0; i < sectorCount; i++) {
            if (sectors[i].density >= 200 && sectors[i].density <= 500) {
                foundMedium = true;
                cout << "   * " << sectors[i].sectorName << ": "
                    << sectors[i].population << " people | ";

                cout << fixed << setprecision(2) << sectors[i].density << " people/kmsq" << endl;

                cout << "      [";
                int barLength = (int)(sectors[i].density / 20);
                for (int j = 0; j < barLength; j++) cout << "#";
                cout << "]" << endl;
            }
        }
        if (!foundMedium) cout << "   None" << endl;

        cout << "\n>> LOW DENSITY AREAS (<200 people/kmsq):" << endl;
        bool foundLow = false;
        for (int i = 0; i < sectorCount; i++) {
            if (sectors[i].density < 200) {
                foundLow = true;
                cout << "   * " << sectors[i].sectorName << ": "
                    << sectors[i].population << " people | ";
                cout << fixed << setprecision(2) << sectors[i].density << " people/kmsq" << endl;

                cout << "      [";
                int barLength = (int)(sectors[i].density / 10);  
                if (barLength < 1 && sectors[i].density > 0) barLength = 1; 
                for (int j = 0; j < barLength; j++) cout << "#";
                cout << "]" << endl;
            }
        }
        if (!foundLow) cout << "   None" << endl;

        cout << "\n========================================" << endl;
        cout << ">> RECOMMENDATIONS:" << endl;
        cout << "========================================" << endl;

        if (foundHigh) {
            cout << "! High density areas detected!" << endl;
            cout << "   - Consider additional transport routes" << endl;
            cout << "   - Increase hospital capacity" << endl;
            cout << "   - Add more public facilities" << endl;
        }

        if (foundLow) {
            cout << "! Low density areas available for development" << endl;
            cout << "   - Suitable for new residential projects" << endl;
            cout << "   - Good for industrial zones" << endl;
        }

        cout << "\n========================================" << endl;
        cout << "Total Sectors Analyzed: " << sectorCount << endl;
        cout << "Total Population: " << entryCount << " citizens" << endl;
        cout << "========================================" << endl;
    }
    void findMostCrowdedSector() {
        cout << endl;
        cout << "========================================" << endl;
        cout << "      MOST CROWDED SECTOR ANALYSIS" << endl;
        cout << "========================================\n" << endl;

        string keys[10000], values[10000];
        int entryCount = 0;
        citizenRegistry.getAllEntries(keys, values, entryCount);

        struct SectorCount {
            string name;
            int count;
        };

        SectorCount sectors[100];
        int sectorCount = 0;

        for (int i = 0; i < entryCount; i++) {
            string fields[10];
            int count = 0;
            splitString(values[i], '|', fields, count);

            if (count >= 4) {
                bool found = false;
                for (int j = 0; j < sectorCount; j++) {
                    if (equalsIgnoreCase(sectors[j].name, fields[3])) {
                        sectors[j].count++;
                        found = true;
                        break;
                    }
                }

                if (!found && sectorCount < 100) {
                    sectors[sectorCount].name = fields[3];
                    sectors[sectorCount].count = 1;
                    sectorCount++;
                }
            }
        }
        //fidning maximum population
        int maxCount = 0;
        for (int i = 0; i < sectorCount; i++) {
            if (sectors[i].count > maxCount) {
                maxCount = sectors[i].count;
            }
        }
        bool allEqual = true;
        if (sectorCount > 1) {
            for (int i = 1; i < sectorCount; i++) {
                if (sectors[i].count != sectors[0].count) {
                    allEqual = false;
                    break;
                }
            }
        }

        if (allEqual && sectorCount > 1) {
            cout << ">> ALL SECTORS HAVE EQUAL POPULATION" << endl;
            cout << "\nPopulation distribution is balanced:" << endl;
            for (int i = 0; i < sectorCount; i++) {
                double density = sectors[i].count / 2.0;
                cout << "   - " << sectors[i].name << ": "
                    << sectors[i].count << " citizens ("
                    << fixed << setprecision(2) << density << " people/kmsq)" << endl;
            }

            cout << "\n>> RECOMMENDATION:" << endl;
            cout << "   Population is evenly distributed across all sectors." << endl;
            cout << "   No immediate action required." << endl;
        }
        else if (maxCount > 0) {
            string maxSector = "";
            for (int i = 0; i < sectorCount; i++) {
                if (sectors[i].count == maxCount) {
                    maxSector = sectors[i].name;
                    break;
                }
            }

            double density = maxCount / 2.0;

            cout << ">> MOST CROWDED SECTOR: " << maxSector << endl;
            cout << "   Population: " << maxCount << " citizens" << endl;
            cout << "   Density: " << fixed << setprecision(2)
                << density << " people/kmsq" << endl;

            cout << "\n>> ALERTS:" << endl;
            if (maxCount > 1000) {
                cout << "   ! CRITICAL: Very high population density!" << endl;
                cout << "   - Immediate infrastructure expansion needed" << endl;
            }
            else if (maxCount > 500) {
                cout << "   ! WARNING: High population density" << endl;
                cout << "   - Monitor resource allocation" << endl;
            }
            else {
                cout << "   - NORMAL: Density within acceptable range" << endl;
            }
        }
        else {
            cout << "No population data available." << endl;
        }

        cout << "\n========================================" << endl;
    }

    void suggestFacilityLocations(string facilityType) {

        cout << "\n========================================" << endl;
        cout << "   OPTIMAL " << facilityType << " LOCATION SUGGESTIONS" << endl;
        cout << "========================================" << endl;

        struct SectorAnalysis {
            string sectorName;
            int population;
            double area;
            double density;
            int facilityCount;
        };

        SectorAnalysis sectors[100];
        int sectorCount = 0;

        string keys[1000];
        string values[1000];
        int entryCount = 0;
        citizenRegistry.getAllEntries(keys, values, entryCount);

        if (entryCount == 0) {
            cout << "\n No population data available!" << endl;
            cout << "Please register citizens first." << endl;
            return;
        }
        for (int i = 0; i < entryCount; i++) {
            string fields[20];
            int count = 0;
            splitString(values[i], '|', fields, count);

            if (count >= 4) {
                string sectorName = trim(fields[3]);

                if (sectorName.empty()) continue;

                int idx = -1;
                for (int j = 0; j < sectorCount; j++) {
                    if (equalsIgnoreCase(sectors[j].sectorName, sectorName)) {
                        idx = j;
                        break;
                    }
                }

                if (idx == -1 && sectorCount < 100) {
                    sectors[sectorCount].sectorName = sectorName;
                    sectors[sectorCount].population = 1;
                    sectors[sectorCount].area = 4.0;
                    sectors[sectorCount].facilityCount = 0;
                    sectorCount++;
                }
                else if (idx != -1) {
                    sectors[idx].population++;
                }
            }
        }

        if (sectorCount == 0) {
            cout << "\n No sectors found in population data!" << endl;
            return;
        }

        //calculating densities
        for (int i = 0; i < sectorCount; i++) {
            sectors[i].density = (double)sectors[i].population / sectors[i].area;
        }
        struct Priority {
            string sector;
            double score;
            int population;
            double density;
            int facilityCount;
        };

        Priority priorities[100];
        int priorityCount = 0;

        for (int i = 0; i < sectorCount; i++) {
            priorities[i].sector = sectors[i].sectorName;
            priorities[i].population = sectors[i].population;
            priorities[i].density = sectors[i].density;
            priorities[i].facilityCount = sectors[i].facilityCount;
            priorities[i].score = (sectors[i].density * sectors[i].population) /
                (double)(sectors[i].facilityCount + 1);
            priorityCount++;
        }
        for (int i = 0; i < priorityCount - 1; i++) {
            for (int j = 0; j < priorityCount - i - 1; j++) {
                if (priorities[j].score < priorities[j + 1].score) {
                    Priority temp = priorities[j];
                    priorities[j] = priorities[j + 1];
                    priorities[j + 1] = temp;
                }
            }
        }
        //displaying recommendations
        cout << "\nBased on population density analysis:\n" << endl;

        cout << ">> HIGHEST PRIORITY LOCATIONS:\n" << endl;
        int displayCount = (priorityCount < 3) ? priorityCount : 3;

        for (int i = 0; i < displayCount; i++) {
            cout << (i + 1) << ". " << priorities[i].sector << endl;
            cout << "   Population: " << priorities[i].population << " people" << endl;
            cout << "   Density: " << fixed << setprecision(2)
                << priorities[i].density << " people/kmsq" << endl;
            cout << "   Existing " << facilityType << "s: "
                << priorities[i].facilityCount << endl;
            cout << "   Priority Score: " << fixed << setprecision(1)
                << priorities[i].score << endl;

            if (priorities[i].facilityCount == 0) {
                cout << "   * RECOMMENDED: No existing facility, needs coverage" << endl;
            }
            else {
                cout << "   * RECOMMENDED: Additional capacity needed" << endl;
            }
            cout << endl;
        }

        cout << ">> SPECIFIC RECOMMENDATIONS:\n" << endl;
        cout << " Build new " << facilityType << " in "
            << priorities[0].sector << " (HIGHEST PRIORITY)" << endl;
        cout << "  Serves " << priorities[0].population << " people directly" << endl;

        if (displayCount > 1) {
            cout << "\n- Consider secondary " << facilityType << " in "
                << priorities[1].sector << endl;
            cout << "  Serves " << priorities[1].population << " people" << endl;
        }

        cout << "\n========================================" << endl;
    }
 
    void addFamilyMember(int familyIdx, string parentName, string memberName,
        int age, string cnic, string relation) {

        cout << "\n========================================" << endl;
        cout << "     ADD FAMILY MEMBER" << endl;
        cout << "========================================" << endl;

        if (familyIdx < 0 || familyIdx >= familyCount) {
            cout << " ERROR: Invalid family index!" << endl;
            cout << "   Valid range: 0 to " << (familyCount - 1) << endl;
            cout << "   Your input: " << familyIdx << endl;
            return;
        }

        //ensure correct cnic format
        if (!isValidCNIC(cnic)) {
            cout << "   ERROR: Invalid CNIC format!" << endl;
            cout << "   Required format: 12345-1234567-1" << endl;
            cout << "   Your input: " << cnic << endl;
            return;
        }
        string normalizedCNIC = "";
        for (int i = 0; i < cnic.length(); i++) {
            if (cnic[i] != ' ' && cnic[i] != '-') {
                normalizedCNIC += cnic[i];
            }
        }

        ////checking if citizen is registered 
        string citizenData = citizenRegistry.search(normalizedCNIC);

        if (citizenData == "") {
            cout << " ERROR: Citizen not registered!" << endl;
            cout << "   CNIC: " << cnic << " is not in the citizen registry." << endl;
            cout << endl;
            cout << "   TIP: Register the citizen first using option 3 or 4." << endl;
            return;
        }

        //edge case 5: validating name matches registered citizen
        string fields[10];
        int fieldCount = 0;
        splitString(citizenData, '|', fields, fieldCount);

        if (fieldCount >= 1) {
            string registeredName = fields[0];

            if (!equalsIgnoreCase(trim(memberName), trim(registeredName))) {
                cout << "  WARNING: Name mismatch!" << endl;
                cout << "   Input name: " << memberName << endl;
                cout << "   Registered name: " << registeredName << endl;
                cout << endl;
                cout << "   Do you want to continue with registered name? (y/n): ";

                char choice;
                cin >> choice;
                cin.ignore();

                if (choice == 'y' || choice == 'Y') {
                    memberName = registeredName;
                }
                else {
                    cout << "   Operation cancelled." << endl;
                    return;
                }
            }
        }
        //edge case 7: checking if member is head of another family
        for (int i = 0; i < familyCount; i++) {
            PersonNode* head = familyTrees[i]->getRoot();
            if (head && head->cnic == cnic) {
                cout << "  WARNING: This person is head of family #" << (i + 1) << "!" << endl;
                cout << "   Do you still want to add them as a member? (y/n): ";

                char choice;
                cin >> choice;
                cin.ignore();

                if (choice != 'y' && choice != 'Y') {
                    cout << "   Operation cancelled." << endl;
                    return;
                }
                break;
            }
        }

        //edge case8: Validate relation
        relation = trim(relation);
        if (relation.empty()) {
            cout << " ERROR: Relation cannot be empty!" << endl;
            cout << "   Examples: Son, Daughter, Spouse, Father, Mother" << endl;
            return;
        }
        if (familyTrees[familyIdx]->addChild(parentName, memberName, age, cnic, relation)) {
            cout << "\n Family member added successfully!" << endl;
            cout << "   Name: " << memberName << endl;
            cout << "   Age: " << age << " years" << endl;
            cout << "   Relation: " << relation << endl;
            cout << "   Parent: " << parentName << endl;
            cout << "   CNIC: " << cnic << endl;
        }
        else {
            cout << " ERROR: Failed to add family member!" << endl;
            cout << "   Parent '" << parentName << "' not found in family tree." << endl;
        }

        cout << "========================================" << endl;
    }


    void listAllFamilies() {
        cout << "\n=== REGISTERED FAMILIES ===" << endl;
        if (familyCount == 0) {
            cout << "No families registered yet." << endl;
            return;
        }

        for (int i = 0; i < familyCount; i++) {
            cout << i << ". Family " << (i + 1);
            if (familyTrees[i] && familyTrees[i]->getRoot()) {
                PersonNode* head = familyTrees[i]->getRoot();
                cout << " (Head: " << head->name << ")";
            }
            cout << endl;
        }
    }

    void generateDensityReport() {
        cout << endl;
        cout << "========================================" << endl;
        cout << "   COMPLETE POPULATION DENSITY REPORT" << endl;
        cout << "========================================\n" << endl;

        generatePopulationHeatmap();
        cout << "\n";
        findMostCrowdedSector();
    }

    void displayAllSectorsUnderIslamabad() {
        cout << "\n========================================" << endl;
        cout << "   COMPLETE ISLAMABAD TREE" << endl;
        cout << "==========================================" << endl;
        cout << endl;

        NaryTreeNode* root = sectorHierarchy.getRoot();

        if (!root) {
            cout << "  Tree is empty!" << endl;
            return;
        }

        //displaying Islamabad root
        cout << root->name << " (Capital City)" << endl;

        NaryTreeNode* sector = root->firstChild;

        if (!sector) {
            cout << "   -> (No sectors added)" << endl;
        }
        else {
            while (sector) {
                bool isLastSector = (sector->nextSibling == nullptr);

                int streetCount = 0;
                NaryTreeNode* temp = sector->firstChild;
                while (temp) {
                    streetCount++;
                    temp = temp->nextSibling;
                }

                if (isLastSector) {
                    cout << "-> ";
                }
                else {
                    cout << "-> ";
                }

                cout << sector->name;
                if (streetCount > 0) {
                    cout << " (" << streetCount << " streets)";
                }
                cout << endl;

                //dispalyig streets under the section
                NaryTreeNode* street = sector->firstChild;
                while (street) {
                    bool isLastStreet = (street->nextSibling == nullptr);

                    if (isLastSector) {
                        cout << "    ";
                    }
                    else {
                        cout << "|   ";
                    }

                    if (isLastStreet) {
                        cout << "-> ";
                    }
                    else {
                        cout << "-> ";
                    }

                    cout   << street->name << endl;

                    //displaying houses
                    NaryTreeNode* house = street->firstChild;
                    while (house) {
                        bool isLastHouse = (house->nextSibling == nullptr);

                        if (isLastSector) {
                            cout << "    ";
                        }
                        else {
                            cout << "|   ";
                        }

                        if (isLastStreet) {
                            cout << "    ";
                        }
                        else {
                            cout << "|   ";
                        }

                        if (isLastHouse) {
                            cout << "-> ";
                        }
                        else {
                            cout << "-> ";
                        }

                        cout << "-> " << house->name << endl;
                        house = house->nextSibling;
                    }

                    street = street->nextSibling;
                }

                sector = sector->nextSibling;
            }
        }

    }
    void displaySpecificSector(string sectorName) {
        cout << "\n========================================" << endl;
        cout << "   VIEWING SECTOR: " << sectorName << endl;
        cout << "==========================================" << endl;
        cout << endl;

        NaryTreeNode* root = sectorHierarchy.getRoot();

        if (!root) {
            cout << " Tree is empty!" << endl;
            return;
        }

        NaryTreeNode* sector = root->firstChild;
        NaryTreeNode* targetSector = nullptr;

        while (sector) {
            if (equalsIgnoreCase(sector->name, sectorName)) {
                targetSector = sector;
                break;
            }
            sector = sector->nextSibling;
        }

        if (!targetSector) {
            cout << "Sector '" << sectorName << "' not found!" << endl;
            cout << endl;
            cout << "Available sectors:" << endl;

            sector = root->firstChild;
            int i = 1;
            while (sector) {
                cout << "  " << i << ". " << sector->name << endl;
                sector = sector->nextSibling;
                i++;
            }
            return;
        }
        cout << targetSector->name << endl;

        NaryTreeNode* street = targetSector->firstChild;

        if (!street) {
            cout << "->(No streets in this sector)" << endl;
        }
        else {
            //counting streets
            int streetCount = 0;
            NaryTreeNode* temp = street;
            while (temp) {
                streetCount++;
                temp = temp->nextSibling;
            }

            cout << "   -> Contains " << streetCount << " street(s):" << endl;
            cout << endl;

            while (street) {
                bool isLastStreet = (street->nextSibling == nullptr);

                if (isLastStreet) {
                    cout << "      ->";
                }
                else {
                    cout << "      -> ";
                }

                cout << street->name << endl;

                
                NaryTreeNode* house = street->firstChild;
                if (house) {
                    while (house) {
                        bool isLastHouse = (house->nextSibling == nullptr);

                        if (isLastStreet) {
                            cout << "          ";
                        }
                        else {
                            cout << "      |   ";
                        }

                        if (isLastHouse) {
                            cout << "-> ";
                        }
                        else {
                            cout << "-> ";
                        }

                        cout << "->" << house->name << endl;
                        house = house->nextSibling;
                    }
                }

                street = street->nextSibling;
            }
        }

        cout << endl;
    }
    void addHouseToStreet(string sectorName, string streetName, string houseNo) {
        cout << "\n=========================================" << endl;
        cout << "        ADD HOUSE TO SECTOR AND STREET" << endl;
        cout << "===========================================" << endl;
        cout << endl;
        //validating inputs
        sectorName = trim(sectorName);
        streetName = trim(streetName);
        houseNo = trim(houseNo);

        if (sectorName.empty() || streetName.empty() || houseNo.empty()) {
            cout << " ERROR: Sector, street, and house number are required!" << endl;
            return;
        }

        NaryTreeNode* root = sectorHierarchy.getRoot();

        if (!root) {
            cout << " ERROR: Tree is empty!" << endl;
            cout << "   Use option 14 to load CSV first." << endl;
            return;
        }
        NaryTreeNode* sector = root->firstChild;
        NaryTreeNode* targetSector = nullptr;

        while (sector) {
            if (equalsIgnoreCase(sector->name, sectorName)) {
                targetSector = sector;
                break;
            }
            sector = sector->nextSibling;
        }

        if (!targetSector) {
            cout << " ERROR: Sector '" << sectorName << "' not found!" << endl;
            cout << endl;
            cout << "Available sectors:" << endl;

            sector = root->firstChild;
            int i = 1;
            while (sector) {
                cout << "  " << i << ". " << sector->name << endl;
                sector = sector->nextSibling;
                i++;
            }
            return;
        }
        //finding street within sector
        NaryTreeNode* street = targetSector->firstChild;
        NaryTreeNode* targetStreet = nullptr;

        while (street) {
            if (equalsIgnoreCase(street->name, streetName)) {
                targetStreet = street;
                break;
            }
            street = street->nextSibling;
        }

        if (!targetStreet) {
            cout << " ERROR: Street '" << streetName << "' not found in "
                << sectorName << "!" << endl;
            cout << endl;
            cout << "Available streets in " << sectorName << ":" << endl;

            street = targetSector->firstChild;
            if (!street) {
                cout << "  (No streets in this sector)" << endl;
                cout << "   Use option 2 to add streets first." << endl;
            }
            else {
                int i = 1;
                while (street) {
                    cout << "  " << i << ". " << street->name << endl;
                    street = street->nextSibling;
                    i++;
                }
            }
            return;
        }

        string houseName = houseNo;
        if (houseName.find("House") == string::npos &&
            houseName.find("house") == string::npos) {
            houseName = "House " + houseNo;
        }
        //checking for duplicate houses
        NaryTreeNode* house = targetStreet->firstChild;
        while (house) {
            if (equalsIgnoreCase(house->name, houseName)) {
                cout << "  WARNING: " << houseName << " already exists in "
                    << streetName << "!" << endl;
                cout << "   Do you want to add it anyway? (y/n): ";
                char choice;
                cin >> choice;
                cin.ignore();

                if (choice != 'y' && choice != 'Y') {
                    cout << "Operation cancelled." << endl;
                    return;
                }
                break;
            }
            house = house->nextSibling;
        }
        //adding house to street
        if (sectorHierarchy.addChild(streetName, houseName)) {
            cout <<houseName << " added successfully!" << endl;
            cout << "   Location: " << sectorName << " -> " << streetName
                << " -> " << houseName << endl;
        }
        else {
            cout << " ERROR: Failed to add house!" << endl;
            cout << "   This is likely a technical issue." << endl;
        }

    }
};

#endif
