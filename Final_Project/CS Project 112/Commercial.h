//Commercial.h
#pragma once
#include "Property.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;

//commercial class
class Commercial : public Property {
private:
    
    // Stores number of floors in commercial property
    int floors;

public:

    // Constructor initializes Property and Commercial-specific fields
    Commercial(int id, string sec, double price,
               int area, int age, double cond, bool avail,
               int ownerId, int floors) : Property(id, sec, price, area, age, cond, avail, ownerId, "Commercial"),
               floors(floors) {}

    // Getter for number of floors
    int getFloors() const { return floors; }

    //yearlyMaintenance 1.5% of annual cost

    // Calculates yearly maintenance using base price
    double yearlyMaintenance(int prop_id) {

        // Open common property database
        ifstream file("database/properties.csv"); // Path changed to .csv

        // File validation
        if (!file.is_open()) {
            cout << "Error: Could not open properties.csv!" << endl;
            return -1.0;
        }

        // Variables for CSV field reading
        string id, type, sec, bp, cp, ar, ag, cr, av, oid;

        // Read all property records
        while (getline(file, id, ',') && getline(file, type, ',') && getline(file, sec, ',') && 
               getline(file, bp, ',') && getline(file, cp, ',') && getline(file, ar, ',') && 
               getline(file, ag, ',') && getline(file, cr, ',') && getline(file, av, ',') && 
               getline(file, oid)) {

            // Match requested property ID
            if (stoi(trim(id)) == prop_id) {

                // Close file after successful match
                file.close();

                // Convert base price into numeric value
                double basePr = stod(trim(bp));

                // Maintenance = 1.5% of base price
                double yearly = 0.015 * basePr;

                // Display maintenance details
                cout << "Yearly Maintenance (Commercial ID: " << prop_id << ")" << endl;
                cout << "Base Price : PKR " << fixed << setprecision(2) << basePr << endl;
                cout << "Annual Maintenance: PKR " << fixed << setprecision(2) << yearly << "(1.5%)" << endl;

                return yearly;
            }
        }

        // Close file after reading completes
        file.close();

        // Property ID not found case
        cout << "Error: Property ID " << prop_id << " not found!" << endl;

        return -1.0;
    }

    //display data from properties.csv and commercial.csv

    // Displays complete commercial property information
    void display() override {

        // Open common property database
        ifstream pfile("database/properties.csv"); // Path changed to .csv

        // Validate file opening
        if (!pfile.is_open()) {
            cout << "Error: Could not open properties.csv!" << endl;
            return;
        }

        bool found = false;

        // Variables for common property fields
        string pid, ptype, sec, bp, cp, ar, ag, cr, av, oid;

        // Delimiter changed from '|' to ','

        // Search matching property ID in properties.csv
        while (getline(pfile, pid, ',') && getline(pfile, ptype, ',') &&
               getline(pfile, sec, ',') && getline(pfile, bp, ',') && getline(pfile, cp, ',') &&
               getline(pfile, ar, ',') && getline(pfile, ag, ',') && getline(pfile, cr, ',') &&
               getline(pfile, av, ',') && getline(pfile, oid)) {

            // Match current object ID
            if (stoi(trim(pid)) == id) {

                found = true;

                break;
            }
        }

        // Close common property file
        pfile.close();

        // Handle invalid property ID
        if (!found) {
            cout << "Error: Commercial ID " << id << " not found!" << endl;
            return;
        }

        //commercial fields 

        // Open commercial-specific database
        ifstream cfile("database/commercial.csv");

        // File validation
        if (!cfile.is_open()) {
            cout << "Error: Could not open commercial.csv!" << endl;
            return;
        }

        // Variables for commercial-specific data
        string cid, cfloors;

        bool cfound = false;

        // Delimiter changed from '|' to ','

        // Search commercial-specific record
        while (getline(cfile, cid, ',') && getline(cfile, cfloors)) {

            // Match commercial property ID
            if (stoi(trim(cid)) == id) {

                cfound = true;

                break;
            }
        }

        // Close commercial-specific file
        cfile.close();

        //Printing combined output
        
        cout << " COMMERCIAL PROPERTY DETAILS           " << endl;
        cout << "==================================" << endl;

        // Display common property information
        cout << "ID : " << trim(pid) << endl;
        cout << "Type : " << trim(ptype) << endl;
        cout << "Sector : " << trim(sec) << endl;
        cout << "Base Price : PKR " << fixed << setprecision(2) << stod(trim(bp)) << endl;
        cout << "Current Price: PKR " << fixed << setprecision(2) << stod(trim(cp)) << endl;
        cout << "Area : " << trim(ar) << "sq ft" << endl;
        cout << "Age : " << trim(ag) << "years" << endl;
        cout << "Condition : " << conditionLabel(stod(trim(cr))) << endl;
        cout << "Available : " << (trim(av) == "1" ? "Yes" : "No") << endl;
        cout << "Owner ID : " << trim(oid) << endl;

        // Display commercial-specific information if found
        if (cfound) {

            cout << "----------------------------------" << endl;
            cout << "[Commercial-Specific Info]                " << endl;
            cout << "Floors : " << trim(cfloors) << endl;
        }

        cout << "==================================" << endl;
    }
};