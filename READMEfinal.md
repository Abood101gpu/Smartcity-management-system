
# Smart City Management System

## Project Overview

The Smart City Management System is a comprehensive C++ application designed to simulate and manage the complex infrastructure of a modern city. This project integrates multiple administrative domains Transportation, Education, Healthcare, Commercial, Public Facilities, and Population management into a single, cohesive interface.

The system leverages advanced data structures (Graphs, Hash Tables, Trees, Heaps, and Linked Lists) to optimize operations such as route planning, emergency dispatching, record searching, and hierarchical data management. It features a realistic map of Islamabad with GPS coordinate support, allowing for distance calculations and location-based services.

## Core Modules and Features

The application is divided into six primary modules, each handling a specific sector of city management:

### 1. Transport Module (Graph-Based)
This is the backbone of the system, managing the city's transit network.
*   **Network Management:** Models the city as a weighted graph where vertices are bus stops and edges are roads with distances.
*   **Routing Algorithms:** Implements Dijkstra's Algorithm to find the shortest path between any two locations.
*   **Real-Time Simulation:** detailed simulation of bus movement, including tracking current locations, estimating arrival times based on average speeds (30 km/h), and managing passenger queues.
*   **Inter-modal Transport:** Supports multi-modal routing, connecting bus networks with metro lines and airport shuttles.
*   **Optimization:** Uses Priority Queues to find the nearest bus stops and Hash Tables for O(1) retrieval of bus and company records.

### 2. Education Module (Tree-Based)
Manages the academic hierarchy of the city using N-ary Trees.
*   **Hierarchical Structure:** data is organized as a tree: School -> Departments -> Classes -> Students.
*   **Geospatial Search:** Allows users to find the nearest schools based on their GPS location.
*   **Record Management:** Handles registration for schools, faculty, and students, including generating unique IDs (e.g., Roll Numbers).
*   **School Bus Tracking:** A specific subsystem for tracking school buses and managing student pickup/drop-off points.

### 3. Medical Module (Priority-Based)
Focuses on healthcare management and emergency response.
*   **Emergency Response:** Uses Max-Heaps to prioritize emergency vehicles and manage bed availability in hospitals.
*   **Resource Management:** Registries for doctors, patients, and medicines.
*   **Pharmacy System:** Includes a search feature for medicines by name or chemical formula.
*   **Location Services:** Finds the nearest hospital or emergency center using the Haversine formula for distance calculation.

### 4. Commercial Module
Handles the city's economic zones and retail management.
*   **Mall Management:** Registers malls and shops with geolocation data.
*   **Inventory System:** Allows for product registration and categorization within specific malls.
*   **Search Functionality:** Users can search for products or stores across the commercial network.

### 5. Public Facilities Module
Manages essential community services.
*   **Facility Tracking:** Registers parks, mosques, water filtration plants, and libraries.
*   **Maintenance:** Tracks the operational status of facilities.
*   **Proximity Search:** Helps citizens find the nearest specific facility type (e.g., the nearest library).

### 6. Population Module (Data-Intensive)
Serves as the central registry for the city's inhabitants.
*   **Citizen Registry:** Uses Hash Tables and Binary Search Trees (BST) for efficient storage and retrieval of citizen data by CNIC.
*   **Family Structures:** Implements family trees to track relationships and genealogy.
*   **Demographics:** Generates reports on age distribution, gender ratios, and population density per sector.

## Technical Architecture

The project demonstrates proficiency in standard Template Library (STL) usage and custom data structure implementation.

### Data Structures Used
*   **Graphs (Adjacency Lists):** Used in the Transport module for the city map and route connections.
*   **Hash Tables:** Used extensively across all modules for O(1) fast lookups (e.g., searching for a bus by license plate, or a citizen by CNIC).
*   **N-ary Trees:** Used in the Education module to represent the School-Department-Class hierarchy.
*   **Priority Queues (Min-Heaps):** Used for finding nearest neighbors (nearest hospital/bus stop) efficiently.
*   **Linked Lists:** Used to represent dynamic bus routes sequences.
*   **Stacks:** Used to track user travel history (LIFO).
*   **Queues:** Used for managing passenger waiting lines (FIFO).

### Key Algorithms
*   **Dijkstra’s Algorithm:** For shortest path finding in the transport network.
*   **Haversine Formula:** For calculating real-world distances between GPS coordinates.
*   **Graph Traversal (BFS/DFS):** For route analysis and network connectivity checks.
*   **Polynomial Rolling Hash:** For generating unique hash keys for string-based IDs.

## File Structure

The project is organized into modular header files to ensure separation of concerns:

*   **Core:** `Source.cpp` (Main entry point and menu logic).
*   **Graph Logic:** `CityGraph.h`, `GraphVertex.h`, `EdgeNode.h`.
*   **Transport:** `TransportModule.h`, `BusRouteList.h`, `BusStopNode.h`, `RailLine.h`.
*   **Education:** `EducationModule.h`, `SchoolNode.h`, `StudentNode.h`, `NaryTree.h`.
*   **Medical:** `MedicalModule.h`, `EmergencyVehicleList.h`.
*   **Commercial:** `CommercialModule.h`, `MallNode.h`.
*   **Population:** `PopulationModule.h`, `FamilyTree.h`.
*   **Utilities:** `Utilities.h` (String manipulation, distance calculations), `HashTable.h`, `MinHeap.h`.

## Setup and Installation

### Prerequisites
*   A C++ Compiler (GCC, Clang, or MSVC).
*   An IDE (Visual Studio, VS Code, or CLion) is recommended but not required.

### Compilation
1.  Ensure all header files (`.h`) and the main source file (`Source.cpp`) are in the same directory.
2.  If using Visual Studio, open the `.sln` file or create a new Empty Project and add the existing files.
3.  If using the command line (g++):
    ```bash
    g++ Source.cpp -o SmartCitySystem
    ```

### Running the Application
1.  Run the executable (`SmartCitySystem.exe` on Windows or `./SmartCitySystem` on Linux/Mac).
2.  Upon launch, you will see a main menu with options for each module.
3.  **Note:** It is recommended to use the "Load Sample Data" option (usually Option 7 in the main menu) first. This populates the system with predefined locations in Islamabad (e.g., G-10 Markaz, Blue Area, PIMS Hospital) to facilitate immediate testing.

## Usage Guide

The system uses a console-based menu system. Navigate by entering the integer number corresponding to your desired action.

*   **Navigation:** Enter the number next to the menu item.
*   **Input:** Follow on-screen prompts. For GPS coordinates, enter Latitude first, then Longitude.
*   **Data Loading:** The system supports loading bulk data via CSV files for Buses, Stops, Schools, and Hospitals. Ensure CSV files are in the project directory before initiating a load.

## Future Scope

*   **GUI Implementation:** Integration with a graphics library like SFML or Qt to visualize the graph networks and maps dynamically.
*   **Database Integration:** Connecting to a SQL database for persistent storage beyond CSV files.
*   **Web Interface:** Porting the logic to a backend framework to support a web-based dashboard.

## Authors

Developed as a Semester Project for Data Structures and Algorithms.
ABDUL AHAD
FAARIA FAISAL
MUHAMMAD ABDULLAH 
FAST-NUCES
