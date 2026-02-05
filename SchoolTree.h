#ifndef  SCHOOL_TREE_H
#define SCHOOL_TREE_H
#pragma once
#include"SchoolNode.h"
#include<iostream>
using namespace std;
#include"DepartmentNode.h"
#include"ClassNode.h"
#include"FacultyNode.h"
#include"StudentNode.h"
class SchoolTree {
private:
    SchoolNode* root;

    SchoolNode* findSchool(string schoolName) {
        SchoolNode* curr = root;
        while (curr) {
            if (curr->schoolName == schoolName) return curr;
            curr = curr->nextSchool;
        }
        return nullptr;
    }

    DepartmentNode* findDepartment(SchoolNode* school, string deptName) {
        if (!school) return nullptr;
        DepartmentNode* curr = school->departments;
        while (curr) {
            if (curr->deptName == deptName) return curr;
            curr = curr->nextDept;
        }
        return nullptr;
    }

    ClassNode* findClass(DepartmentNode* dept, string className) {
        if (!dept) return nullptr;
        ClassNode* curr = dept->classes;
        while (curr) {
            if (curr->className == className) return curr;
            curr = curr->nextClass;
        }
        return nullptr;
    }

public:
    SchoolTree() : root(nullptr) {}

    ~SchoolTree() {
        SchoolNode* curr = root;
        while (curr) {
            SchoolNode* temp = curr;
            curr = curr->nextSchool;
            delete temp;
        }
    }

    void addSchool(string name, string sector, double rating, double lat = 0.0, double lon = 0.0) {
        SchoolNode* newSchool = new SchoolNode(name, sector, rating, lat, lon);

        if (!root) {
            root = newSchool;
        }
        else {
            SchoolNode* curr = root;
            while (curr->nextSchool) {
                curr = curr->nextSchool;
            }
            curr->nextSchool = newSchool;
        }

        cout << " School added to tree: " << name << "\n";
    }

    void addDepartment(string schoolName, string deptName) {
        SchoolNode* school = findSchool(schoolName);
        if (!school) {
            cout << " School not found!\n";
            return;
        }

        DepartmentNode* newDept = new DepartmentNode(deptName);

        if (!school->departments) {
            school->departments = newDept;
        }
        else {
            DepartmentNode* curr = school->departments;
            while (curr->nextDept) {
                curr = curr->nextDept;
            }
            curr->nextDept = newDept;
        }

        cout << " Department added: " << deptName << " to " << schoolName << "\n";
    }

    void addClass(string schoolName, string deptName, string className) {
        SchoolNode* school = findSchool(schoolName);
        DepartmentNode* dept = findDepartment(school, deptName);

        if (!dept) {
            cout << " Department not found!\n";
            return;
        }

        ClassNode* newClass = new ClassNode(className);

        if (!dept->classes) {
            dept->classes = newClass;
        }
        else {
            ClassNode* curr = dept->classes;
            while (curr->nextClass) {
                curr = curr->nextClass;
            }
            curr->nextClass = newClass;
        }

        cout << " Class added: " << className << "\n";
    }
    void addStudent(string schoolName, string deptName, string className, string studentName, string rollNo) {
        //edge case
        if (schoolName.empty() || studentName.empty() || rollNo.empty()) {
            cout << "ERROR: School name, student name, and roll number are required!" << endl;
            return;
        }

        SchoolNode* school = findSchool(schoolName);
        if (!school) {
            cout << "ERROR: School not found!" << endl;
            return;
        }
        DepartmentNode* dept = findDepartment(school, deptName);

        if (!dept) {
            cout << "ERROR: Department not found!" << endl;
            cout << "Available departments in " << schoolName << ":" << endl;
            //listing available departments
            return;
        }
        ClassNode* cls = findClass(dept, className);
        if (!cls) {
            cout << "Class not found!\n";
            return;
        }

        StudentNode* temp = cls->students;
        //checking for duplicate roll numbers
        while (temp) {
            if (temp->rollNo == rollNo) {
                cout << "ERROR: Roll number " << rollNo << " already exists!" << endl;
                return;
            }
            temp = temp->next;
        }

        StudentNode* newStudent = new StudentNode(studentName, rollNo);

        if (!cls->students) {
            cls->students = newStudent;
        }
        else {
            StudentNode* curr = cls->students;
            while (curr->next) {
                curr = curr->next;
            }
            curr->next = newStudent;
        }

        cls->studentCount++;
        cout << "Student registered: " << studentName << " (Roll: " << rollNo << ")\n";
    }
    void addFaculty(string schoolName, string deptName, string facultyName,
        string subject, string empID) {
        SchoolNode* school = findSchool(schoolName);
        DepartmentNode* dept = findDepartment(school, deptName);

        if (!dept) {
            cout << "? Department not found!\n";
            return;
        }

        FacultyNode* newFaculty = new FacultyNode(facultyName, subject, empID);

        if (!dept->faculty) {
            dept->faculty = newFaculty;
        }
        else {
            FacultyNode* curr = dept->faculty;
            while (curr->next) {
                curr = curr->next;
            }
            curr->next = newFaculty;
        }

        dept->facultyCount++;
        cout << "? Faculty registered: " << facultyName << " (Subject: " << subject << ")\n";
    }
    void addSubject(string schoolName, string subject) {
        SchoolNode* school = findSchool(schoolName);
        if (!school) {
            SchoolNode* curr = root;
            while (curr) {
                if (equalsIgnoreCase(curr->schoolName, schoolName)) {
                    school = curr;
                    break;
                }
                curr = curr->nextSchool;
            }
        }

        if (!school) {
            cout << "   ? School not found: '" << schoolName << "'" << endl;
            cout << "\n   ?? Tip: You need to create a school tree entry first!" << endl;
            cout << "      Use option 2 (Create School Tree) or it should happen" << endl;
            cout << "      automatically when registering a school." << endl;
            cout << "\n   Available schools in tree:" << endl;

            SchoolNode* temp = root;
            if (!temp) {
                cout << "      (No schools in tree yet - use option 1 or 2)" << endl;
            }
            while (temp) {
                cout << "      • " << temp->schoolName << endl;
                temp = temp->nextSchool;
            }
            return;
        }

        if (school->subjectCount >= 20) {
            cout << "    Maximum subject limit (20) reached!" << endl;
            return;
        }

        //checking for duplicates
        for (int i = 0; i < school->subjectCount; i++) {
            if (equalsIgnoreCase(school->subjects[i], subject)) {
                cout << "   Subject '" << subject << "' already exists for this school!" << endl;
                return;
            }
        }

        school->subjects[school->subjectCount] = subject;
        school->subjectCount++;
        cout << "   ? Subject added: " << subject << endl;
    }
    bool getSchoolCoordinates(string schoolName, double& lat, double& lon) {
        SchoolNode* school = findSchool(schoolName);
        if (!school) return false;
        lat = school->latitude;
        lon = school->longitude;
        return true;
    }
    void searchBySubject(string subject) {
        cout << "\n=== Schools Offering: " << subject << " ===" << endl;
        SchoolNode* current = root;
        int count = 0;

        while (current != nullptr) { 
            for (int i = 0; i < current->subjectCount; i++) {
                if (equalsIgnoreCase(current->subjects[i], subject)) {
                    count++;
                    cout << count << ". " << current->schoolName << endl;
                    cout << "   Sector: " << current->sector << endl;
                    cout << "   Rating: " << current->rating << "/5.0" << endl;
                    cout << endl;
                    break;  
                }
            }
            current = current->nextSchool;  
        }

        if (count == 0) {
            cout << "No schools found offering " << subject << endl;
        }
        else {
            cout << "Total: " << count << " school(s)" << endl;
        }
    }

    void display() {
        if (!root) {
            cout << "No schools in tree!" << endl;
            return;
        }

        cout << "\n=== COMPLETE SCHOOL TREE STRUCTURE ===" << endl;
        SchoolNode* school = root;

        while (school != nullptr) {  // Iterate ALL schools
            cout << "\nSCHOOL: " << school->schoolName << endl;
            cout << "  Sector: " << school->sector << " | Rating: " << school->rating << endl;

            //printing subjects
            if (school->subjectCount > 0) {
                cout << "  Subjects: ";
                for (int i = 0; i < school->subjectCount; i++) {
                    cout << school->subjects[i];
                    if (i < school->subjectCount - 1) cout << ", ";
                }
                cout << endl;
            }

            // Iterate through ALL departments
            DepartmentNode* dept = school->departments;
            while (dept != nullptr) {
                cout << "    DEPARTMENT: " << dept->deptName << endl;
                FacultyNode* faculty = dept->faculty;
                while (faculty != nullptr) {
                    cout << "        Faculty: " << faculty->name
                        << " (Subject: " << faculty->subject << ")" << endl;
                    faculty = faculty->next; 
                }

                //itrating all classes
                ClassNode* cls = dept->classes;
                while (cls != nullptr) {
                    cout << "        CLASS: " << cls->className << endl;

                    //printing all students
                    StudentNode* student = cls->students;
                    while (student != nullptr) {
                        cout << "            Student: " << student->name
                            << " (Roll: " << student->rollNo << ")" << endl;
                        student = student->next;  
                    }
                    cls = cls->nextClass;  
                }
                dept = dept->nextDept;  
            }
            school = school->nextSchool; 
        }
    }

    SchoolNode* getRoot() { return root; }
};
#endif