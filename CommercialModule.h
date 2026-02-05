#ifndef COMMERCIAL_MODULE_H
#define COMMERCIAL_MODULE_H
#pragma once
#include"HashTable.h"
#include"CityGraph.h"
#include"CityManager.h"
#include<iostream>
#include<fstream>
#include"HelperFunctions.h"
using namespace std;

class CommercialModule {
private:
    HashTable mallRegistry;          // Mall ID -> Mall data
    HashTable productRegistry;       // Product ID -> Product data
    HashTable categoryIndex;         // Category -> Product IDs (comma-separated)
    CityGraph* cityGraph;              // For nearest mall with GPS

public:
    CommercialModule() {
        cityGraph = CityManager::getCityGraph();
    }
    void loadFromCSV(string filename) {
        ifstream file(filename.c_str());
        if (!file.is_open()) {
            cout << " Could not open file: " << filename << endl;
            return;
        }

        string line;
        getline(file, line); 

        int mallCount = 0;
        int productCount = 0;

        cout << "\n=== LOADING COMMERCIAL DATA FROM CSV ===" << endl;

        while (getline(file, line)) {
            if (trim(line) == "") continue;

            string fields[10];
            int fieldCount = 0;
            splitString(line, ',', fields, fieldCount);

            //Format:Type,ID,Name,Sector/Category,Price/Lat,Lon/MallID
            if (fieldCount >= 2) {
                string type = trim(fields[0]);

                if (type == "MALL" && fieldCount >= 5) {
                    string mallID = trim(fields[1]);
                    string name = trim(fields[2]);
                    string sector = trim(fields[3]);
                    double lat = parseDouble(fields[4]);
                    double lon = parseDouble(fields[5]);

                    registerMall(mallID, name, sector, lat, lon);
                    mallCount++;
                }
                else if (type == "PRODUCT" && fieldCount >= 6) {
                    string productID = trim(fields[1]);
                    string name = trim(fields[2]);
                    string category = trim(fields[3]);
                    int price = stringToInt(fields[4]);
                    string mallID = trim(fields[5]);

                    addProduct(productID, name, category, price, mallID);
                    productCount++;
                }
            }
        }

        file.close();

        cout << "\n  Commercial data loaded successfully!" << endl;
        cout << "  Malls: " << mallCount << endl;
        cout << "  Products: " << productCount << endl;
    }


    // register malls by gps and coordinates
    void registerMall(string mallID, string name, string sector,
        double lat = 0.0, double lon = 0.0) {
        string normalizedID = toUpperCase(mallID);

        string data = name + "|" + sector + "|" +
            doubleToString(lat) + "|" + doubleToString(lon);
        mallRegistry.insert(normalizedID, data);
        string metadata = "ID:" + normalizedID + ",Sector:" + sector;
        cityGraph->addVertex(name, lat, lon, "MALL", metadata);


        cout << "\n? Mall registered: " << name << "\n";
        cout << "  ID: " << normalizedID << " (normalized)\n";  
        cout << "  Name: " << name << "\n";
        cout << "  Sector: " << sector << "\n";
        cout << "  GPS: (" << lat << ", " << lon << ")\n";
    }

    void addProduct(string productID, string name, string category, int price, string mallID) {
        string normalizedProductID = toUpperCase(productID);
        string normalizedMallID = toUpperCase(mallID);
        string normalizedCategory = toUpperCase(category);  

        //edge case: check if the mall exist 
        string mallData = mallRegistry.search(normalizedMallID);
        if (mallData.empty()) {
            cout << "   [WARNING] Mall ID '" << mallID << "' not found!" << endl;
            cout << "             Product will be added but won't be linked to a mall." << endl;
        }

        
        string data = name + "," + normalizedCategory + "," + intToString(price) + "," + normalizedMallID;
        productRegistry.insert(normalizedProductID, data);

        
        string existingProducts = categoryIndex.search(normalizedCategory);
        if (existingProducts.empty()) {
            categoryIndex.insert(normalizedCategory, normalizedProductID);
        }
        else {
            categoryIndex.insert(normalizedCategory, existingProducts + "," + normalizedProductID);
        }

        cout << "     Product added: " << name << endl;
        cout << "     Category: " << normalizedCategory << endl;  
        cout << "     Price: Rs." << price << endl;
        cout << "     Mall ID: " << mallID << endl;
    }

    //search products by category
    void searchProductsByCategory(string category) {
        cout << "\n===========================================" << endl;
        cout << "   PRODUCTS IN CATEGORY: " << category << endl;
        cout << "===========================================" << endl;

        //case insensitivity
        string normalizedCategory = toUpperCase(category);

        cout << "DEBUG: Searching for category: \"" << normalizedCategory << "\"" << endl;

        string productIDs = categoryIndex.search(normalizedCategory);

        if (productIDs.empty()) {
            cout << "     No products found in this category!" << endl;
            cout << "\n   Available categories (check your spelling):" << endl;

            //show available categories
            string keys[1000], values[1000];
            int count = 0;
            categoryIndex.getAllEntries(keys, values, count);

            for (int i = 0; i < count; i++) {
                cout << "      • " << keys[i] << endl;
            }
            return;
        }

        //splitting product ID's
        string ids[50];
        int count = 0;
        splitString(productIDs, ',', ids, count);

        cout << "\n   Found " << count << " product(s):\n" << endl;

        for (int i = 0; i < count; i++) {
            string productData = productRegistry.search(trim(ids[i]));
            if (!productData.empty()) {
                string fields[10];
                int fieldCount = 0;
                splitString(productData, ',', fields, fieldCount);

                cout << "   " << (i + 1) << ". " << fields[0] << endl;
                cout << "      ID: " << trim(ids[i]) << endl;
                if (fieldCount >= 3) cout << "      Price: Rs. " << fields[2] << endl;
                if (fieldCount >= 4) {
                    
                    string mallData = mallRegistry.search(fields[3]);
                    if (!mallData.empty()) {
                        string mallFields[10];
                        int mallCount = 0;
                        splitString(mallData, ',', mallFields, mallCount);
                        if (mallCount >= 1) {
                            cout << "      Available at: " << mallFields[0] << endl;
                        }
                    }
                }
                cout << endl;
            }
        }
    }
    //fidning nearest mall using user cordinates
    void findNearestMall(double customerLat, double customerLon) {
        cout << "\n==========================================\n";
        cout << "   NEAREST MALL FINDER\n";
        cout << "==========================================\n";
        cout << "Your Location: (" << doubleToString(customerLat)
            << ", " << doubleToString(customerLon) << ")\n";

        string nearest = cityGraph->findNearestByType(customerLat, customerLon, "MALL");        if (nearest != "") {
            cout << "\n Nearest Mall: " << nearest << "\n";
            cout << "  Perfect for your shopping needs!\n";
        }
        else {
            cout << "\n No malls found in network!\n";
        }
        cout << "==========================================\n";
    }

    //connecting malls for graph
    void connectMalls(string mall1, string mall2, int distance) {
        cityGraph->addEdge(mall1, mall2, distance, true);
        cout << " Malls connected: " << mall1 << " <-> " << mall2
            << " (" << distance << " km)\n";
    }

    //search product by ID
    void searchProduct(string productID) {
        cout << "\n=== Product Search (Hash Lookup) ===\n";

        string normalizedID = toUpperCase(productID);
        string result = productRegistry.search(normalizedID);

        if (result != "") {
            string fields[10];
            int count = 0;
            splitString(result, '|', fields, count);

            cout << "Product found!\n";
            cout << "  ID: " << productID << "\n";
            if (count >= 1) cout << "  Name: " << fields[0] << "\n";
            if (count >= 2) cout << "  Category: " << fields[1] << "\n";
            if (count >= 3) cout << "  Price: Rs." << fields[2] << "\n";
            if (count >= 4) {
                string mallData = mallRegistry.search(fields[3]);
                if (mallData != "") {
                    string mallFields[10];
                    int mallCount = 0;
                    splitString(mallData, '|', mallFields, mallCount);
                    if (mallCount >= 1) {
                        cout << "  Available at: " << mallFields[0];
                        if (mallCount >= 2) cout << " (" << mallFields[1] << ")";
                        cout << "\n";
                    }
                }
            }
        }
        else {
            cout << "Product not found!\n";
        }
    }
    void searchProductCaseInsensitive(string productID) {
        string normalized = toUpperCase(productID);
        searchProduct(normalized);
    }

    // to search mall by ID
    void searchMall(string mallID) {
        cout << "\n=== Mall Search (Hash Lookup) ===\n";
        string normalizedID = toUpperCase(mallID); /// normalization done to ensure case insensitivity 
        cout << "[DEBUG] Searching for: '" << normalizedID << "'\n";

        string result = mallRegistry.search(normalizedID);

        if (result != "") {
            string fields[10];
            int count = 0;
            splitString(result, '|', fields, count);

            cout << "? Mall found!\n";
            cout << "  ID: " << mallID << "\n";
            if (count >= 1) cout << "  Name: " << fields[0] << "\n";
            if (count >= 2) cout << "  Sector: " << fields[1] << "\n";
            if (count >= 3) cout << "  Latitude: " << fields[2] << "?\n";
            if (count >= 4) cout << "  Longitude: " << fields[3] << "?\n";
        }
        else {
            cout << " Mall not found!\n";
        }
    }

    //displaying all network
    void displayMallNetwork() {
        cout << "\n=== Shopping Mall Network (Graph) ===\n";
        cityGraph->displayByType("MALL");
        cout << "\nTotal malls in network: " << cityGraph->getVertexCount() << "\n";
    }


};


#endif
