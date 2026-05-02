#pragma once
#include "Property.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;

//House class with private data members
class House : public Property {
private:

    // Number of bedrooms in the house
    int bedrooms;

    // Number of bathrooms in the house
    int bathrooms;

    // Indicates whether the house has a garden
    bool hasGarden;

    // Indicates whether the house has a garage
    bool hasGarage;

    // Total number of floors
    int floors;

public:

    // Constructor initializes both Property and House-specific attributes
    House(int id, string sec, double price,
          int area, int age, double cond, bool avail, int ownerId,
          int bedrooms, int bathrooms, bool garden, bool garage, int floors) : Property(id, sec, price, area, age, cond, avail, ownerId, "House"),
          bedrooms(bedrooms), bathrooms(bathrooms), hasGarden(garden), hasGarage(garage), floors(floors) {}

    // Getter for bedrooms
    int getBedrooms() const { return bedrooms; }

    // Getter for bathrooms
    int getBathrooms() const { return bathrooms; }

    // Getter for garden availability
    bool getHasGarden() const { return hasGarden; }

    // Getter for garage availability
    bool getHasGarage() const { return hasGarage; }

    // Getter for number of floors
    int getFloors() const { return floors; }

    // Displays complete house information
    void display() override {

        // Open common property database
        ifstream pfile("database/properties.csv");

        // File validation
        if (!pfile.is_open()) {
            cout << "Error: Could not open properties.csv!" << endl;
            return;
        }

        bool found = false;

        // Variables for common property fields
        string pid, ptype, sec, bp, cp, ar, ag, cr, av, oid;

        // Read property records line-by-line
        while (getline(pfile, pid, ',') && getline(pfile, ptype, ',') && getline(pfile, sec, ',') && 
               getline(pfile, bp, ',') && getline(pfile, cp, ',') && getline(pfile, ar, ',') && 
               getline(pfile, ag, ',') && getline(pfile, cr, ',') && getline(pfile, av, ',') && 
               getline(pfile, oid)) {

            int tempId;

            // Skip invalid IDs safely
            if (!toIntSafe(pid, tempId)) continue;

            // Match current object ID
            if (tempId == id) {
                found = true;
                break;
            }
        }

        // Close property file
        pfile.close();

        // Handle invalid property ID
        if (!found) {
            cout << "Error: Property ID " << id << " not found in properties.csv!" << endl;
            return;
        }

        // Open house-specific database
        ifstream hfile("database/houses.csv");

        // File validation
        if (!hfile.is_open()) {
            cout << "Error: Could not open houses.csv!" << endl;
            return;
        }

        // Variables for house-specific fields
        string hid, hbed, hbath, hgard, hgar, hflr;

        bool hfound = false;

        // Read house-specific records
        while (getline(hfile, hid, ',') && getline(hfile, hbed, ',') && getline(hfile, hbath, ',') &&
               getline(hfile, hgard, ',') && getline(hfile, hgar, ',') && getline(hfile, hflr)) {

            int tempId;

            // Skip invalid IDs safely
            if (!toIntSafe(hid, tempId)) continue;

            // Match house ID
            if (tempId == id) {
                hfound = true;
                break;
            }
        }

        // Close house-specific file
        hfile.close();

        // Print common property details
        cout << " HOUSE DETAILS                  " << endl;
        cout << "==================================" << endl;
        cout << "ID : " << trim(pid) << endl;
        cout << "Type : " << trim(ptype) << endl;
        cout << "Sector : " << trim(sec) << endl;

        // Variables for numeric conversion
        double basePr, currPr, condVal;

        // Safe conversions from string to double
        toDoubleSafe(bp, basePr);
        toDoubleSafe(cp, currPr);
        toDoubleSafe(cr, condVal);

        cout << "Base Price : PKR " << fixed << setprecision(2) << basePr << endl;
        cout << "Current Price: PKR " << fixed << setprecision(2) << currPr << endl;
        cout << "Area : " << trim(ar) << "sq ft" << endl;
        cout << "Age : " << trim(ag) << "years" << endl;
        cout << "Condition : " << conditionLabel(condVal) << endl;
        cout << "Available : " << (trim(av) == "1" ? "Yes" : "No") << endl;
        cout << "Owner ID : " << trim(oid) << endl;

        // Print house-specific information if found
        if (hfound) {

            cout << "----------------------------------" << endl;
            cout << "[House-Specific Info]" << endl;
            cout << "Bedrooms : " << trim(hbed) << endl;
            cout << "Bathrooms : " << trim(hbath) << endl;
            cout << "Garden : " << (trim(hgard) == "1" ? "Yes" : "No") << endl;
            cout << "Garage : " << (trim(hgar) == "1" ? "Yes" : "No") << endl;
            cout << "Floors : " << trim(hflr) << endl;
        }

        cout << "==================================" << endl;
    }

    // Displays only house-specific information
    void House_Details(int houseID) {

        //reads the file
        ifstream file("database/houses.csv");

        // File validation
        if (!file.is_open()) {
            cout << "Error: Could not open houses.csv!" << endl;
            return;
        }

        bool found = false;

        // Variables for house-specific fields
        string hid, hbed, hbath, hgard, hgar, hflr;

        // Read house records
        while (getline(file, hid, ',') && getline(file, hbed, ',') && getline(file, hbath, ',') &&
               getline(file, hgard, ',') && getline(file, hgar, ',') && getline(file, hflr)) {

            int tempId;

            // Skip invalid IDs safely
            if (!toIntSafe(hid, tempId)) continue;

            //checks if the given id matches with one in database
            if (tempId == houseID) {

                found = true;

                // Display house-specific details
                cout << "HOUSE-SPECIFIC DETAILS (ID: " << houseID << ")" << endl;
                cout << "Bedrooms : " << trim(hbed) << endl;
                cout << "Bathrooms : " << trim(hbath) << endl;
                cout << "Garden : " << (trim(hgard) == "1" ? "Yes" : "No") << endl;
                cout << "Garage : " << (trim(hgar) == "1" ? "Yes" : "No") << endl;
                cout << "Floors : " << trim(hflr) << endl;

                break;
            }
        }

        // Close house file
        file.close();

        // Handle invalid house ID
        if (!found)
            cout << "Error: House ID " << houseID << " not found in houses.csv!" << endl;
    }

    //Upgarde room

    // Upgrades house value and condition after investment
    void upgradeRoom(int prop_id, double amount) {

        // Open property database
        ifstream check("database/properties.csv");

        // File validation
        if (!check.is_open()) {
            cout << "Error: Could not open properties.csv!" << endl;
            return;
        }

        bool found = false;

        // Stores current property price and condition
        double propVal = 0.0;
        double propCond = 0.0;

        // Variables for common property fields
        string id, type, sec, bp, cp, ar, ag, cr, av, oid;

        // Search for matching property ID
        while (getline(check, id, ',') && getline(check, type, ',') && getline(check, sec, ',') && 
               getline(check, bp, ',') && getline(check, cp, ',') && getline(check, ar, ',') && 
               getline(check, ag, ',') && getline(check, cr, ',') && getline(check, av, ',') && 
               getline(check, oid)) {

            int tempId;

            // Skip invalid IDs safely
            if (!toIntSafe(id, tempId)) continue;

            // Match requested property ID
            if (tempId == prop_id) {

                found = true;

                // Store current price and condition
                toDoubleSafe(cp, propVal);
                toDoubleSafe(cr, propCond);

                break;
            }
        }

        // Close validation file
        check.close();

        // Handle invalid property ID
        if (!found) {
            cout << "Error: Property ID " << prop_id << " not found!" << endl;
            return;
        }

        // Ensure property type is House
        if (trim(type) != "House") {
            cout << "Error: Property " << prop_id << " is not a House!" << endl;
            return;
        }

        // Investment must exceed 5% of current property value
        if (amount <= 0.05 * propVal) {

            cout << "Error: Upgrade amount must exceed 5% of property value." << endl;
            cout << "Minimum required: PKR " << fixed << setprecision(2) << (0.05 * propVal) << endl;

            return;
        }

        // Prevent upgrading beyond Excellent condition
        if (propCond >= 1.00) {
            cout << "House is already in Excellent condition!" << endl;
            return;
        }

        // Open original property file
        ifstream file("database/properties.csv");

        // Open temporary file for updated records
        ofstream temp("temp/temp.csv");

        // File validation
        if (!file.is_open() || !temp.is_open()) {
            cout << "Error: Could not open files for room upgrade!" << endl;
            return;
        }

        // Upgrade property condition level
        double newCond = upgradeCondition(propCond);

        // Add investment amount into property value
        double newPrice = propVal + amount;

        // Rewrite all property records
        while (getline(file, id, ',') && getline(file, type, ',') && getline(file, sec, ',') && 
               getline(file, bp, ',') && getline(file, cp, ',') && getline(file, ar, ',') && 
               getline(file, ag, ',') && getline(file, cr, ',') && getline(file, av, ',') && 
               getline(file, oid)) {

            int tempId;

            // Skip invalid IDs safely
            if (!toIntSafe(id, tempId)) continue;

            // Update only matching property record
            if (tempId == prop_id) {

                temp << fixed << setprecision(2) << trim(id) << "," << trim(type) << "," << trim(sec) << ","
                     << trim(bp) << "," << newPrice << "," << trim(ar) << "," << trim(ag) << "," << newCond << "," << trim(av) << ","
                     << trim(oid) << "\n";

            } else {

                // Copy unchanged records
                temp << trim(id) << "," << trim(type) << "," << trim(sec) << "," << trim(bp) << "," << trim(cp) << ","
                     << trim(ar) << "," << trim(ag) << "," << trim(cr) << "," << trim(av) << "," << trim(oid) << "\n";
            }
        }

        // Close both files
        file.close();
        temp.close();

        // Replace original file with updated temp file
        remove("database/properties.csv");
        rename("temp/temp.csv", "database/properties.csv");

        // Success output
        cout << "Room upgrade successful for House ID " << prop_id << "!" << endl;
        cout << "Condition : " << conditionLabel(propCond) << " to " << conditionLabel(newCond) << endl;
        cout << "New Value : PKR " << fixed << setprecision(2) << newPrice << endl;
    }
};