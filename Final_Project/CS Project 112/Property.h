//Property.h: Abstract base class of all property types
#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include "utils.h"

using namespace std;

//main property class

class Property {
protected:

    // Common property attributes
    int id, area, age, ownerId;

    // Sector name and property type
    string sector, type;

    // Pricing and condition information
    double basePrice, currentPrice, conditionRating;

    // Availability status
    bool isAvailable;

public:

    //constructor to set values
    Property(int id, string sec, double price,
             int area, int age, double cond, bool avail,
             int ownerId, string type)
        : id(id), sector(sec), basePrice(price),
          currentPrice(price), area(area), age(age),
          conditionRating(cond), isAvailable(avail),
          ownerId(ownerId), type(type) {}

    //Pure Virtual class

    // Forces derived classes to implement display()
    virtual void display() = 0;

    // Getter for property ID
    int getId() const { return id; }

    // Getter for property type
    string getType() const { return type; }

    // Getter for sector name
    string getSector() const { return sector; }

    // Getter for base price
    double getBasePrice() const { return basePrice; }

    // Getter for current price
    double getCurrentPrice() const { return currentPrice; }

    // Getter for area
    int getArea() const { return area; }

    // Getter for owner ID
    int getOwnerId() const { return ownerId; }

    //Sector Checker

    // Verifies whether a sector exists in sectors.csv
    bool sectorExists(const string& secName, double& demandLevel, double& devIndex, double& safetyIndex) {

        // Open sector database
        ifstream file("database/sectors.csv");

        // File validation
        if (!file.is_open()) {
            cout << "Error: Could not open sectors.csv!" << endl;
            return false;
        }

        // Variables for sector fields
        string sname, scount, sval, sdmd, sdev, ssafe;

        // Changed delimiter to ','

        // Read sector records
        while (getline(file, sname, ',') && getline(file, sdmd, ',') && getline(file, ssafe, ',')
               && getline(file, sdev, ',') && getline(file, scount, ',') &&
               getline(file, sval)) {

            // Match requested sector name
            if (trim(sname) == trim(secName)) {

                // Extract sector statistics
                demandLevel = stod(trim(sdmd));
                devIndex = stod(trim(sdev));
                safetyIndex = stod(trim(ssafe));

                file.close();

                return true;
            }
        }

        // Close sector file
        file.close();

        return false;
    }

    //updateSector

    // Updates sector statistics after adding a property
    void updateSector(const string& secName, double propBasePrice, const string& propType) {

        // Open original sector file
        ifstream file("database/sectors.csv");

        // Open temporary file for updated records
        ofstream temp("temp/temp.csv");

        // File validation
        if (!file.is_open() || !temp.is_open()) {
            cout << "Error: Could not open sector files for update!" << endl;
            return;
        }

        bool found = false;

        // Variables for sector fields
        string sname, scount, sval, sdmd, sdev, ssafe;

        // Changed delimiter to ','

        // Read sector records
        while (getline(file, sname, ',') && getline(file, sdmd, ',') && getline(file, ssafe, ',')
               && getline(file, sdev, ',') && getline(file, scount, ',') && getline(file, sval)) {

            // Match sector name
            if (trim(sname) == trim(secName)) {

                found = true;

                // Increase total property count
                int newCount = stoi(trim(scount)) + 1;

                // Increase total sector valuation
                double newVal = stod(trim(sval)) + propBasePrice;

                // Existing sector metrics
                double newDemand = stod(trim(sdmd));
                double newDev = stod(trim(sdev));
                double newSafety = stod(trim(ssafe));

                // Update sector metrics based on property type
                if (propType == "House") {
                    newDemand += 0.010; newDev += 0.013; newSafety += 0.011;
                }
                else if (propType == "Apartment") {
                    newDemand += 0.013; newDev += 0.020; newSafety += 0.015;
                }
                else if (propType == "Commercial") {
                    newDemand += 0.010; newDev += 0.013; newSafety += 0.011;
                }

                // Updated to write with ','
                temp << fixed << setprecision(3) << trim(sname) << "," << newDemand << "," << newSafety << "," << newDev << "," << newCount << "," << newVal << "\n";
            }

            else {

                // Copy unchanged sector records
                temp << trim(sname) << "," << fixed << setprecision(3) << sdmd << "," << ssafe << "," << sdev << "," << scount << "," << sval << "\n";
            }
        }

        // Close files
        file.close();
        temp.close();

        // Remove temp file if sector was not found
        if (!found) {
            remove("temp/temp.csv");
            return;
        }

        // Replace original sector file with updated version
        remove("database/sectors.csv");
        rename("temp/temp.csv", "database/sectors.csv");
    }

    // Function declaration for adding property
    void addProperty(Property* p);

    //removeProperty

    // Removes a property from database files
    void removeProperty(int prop_id) {

        // Open property database
        ifstream check("database/properties.csv");

        // File validation
        if (!check.is_open()) {
            cout << "Error: Could not open properties.csv!" << endl;
            return;
        }

        bool exists = false;

        // Stores property type
        string ptype;

        // Variables for property fields
        string id, type, sec, bp, cp, ar, ag, cr, av, oid;

        // Search for matching property ID
        while (getline(check, id, ',') && getline(check, type, ',') && getline(check, sec, ',') && getline(check, bp, ',') && getline(check, cp, ',') &&
               getline(check, ar, ',') && getline(check, ag, ',') && getline(check, cr, ',') &&
               getline(check, av, ',') && getline(check, oid)) {

            if (stoi(trim(id)) == prop_id) {

                exists = true;

                // Store property type for secondary file deletion
                ptype = trim(type);

                break;
            }
        }

        // Close validation file
        check.close();

        // Handle invalid property ID
        if (!exists) {
            cout << "Error: Property ID " << prop_id << " not found in database!" << endl;
            return;
        }

        // Open original property file
        ifstream file("database/properties.csv");

        // Open temporary file
        ofstream temp("temp/temp.csv");

        // File validation
        if (!file.is_open() || !temp.is_open()) {
            cout << "Error: Could not open files for removal!" << endl;
            return;
        }

        // Rewrite all records except removed property
        while (getline(file, id, ',') && getline(file, type, ',') && getline(file, sec, ',') && getline(file, bp, ',') && getline(file, cp, ',') &&
               getline(file, ar, ',') && getline(file, ag, ',') && getline(file, cr, ',') &&
               getline(file, av, ',') && getline(file, oid)) {

            if (stoi(trim(id)) != prop_id) {

                temp << trim(id) << "," << trim(type) << "," << trim(sec) << "," << trim(bp) << "," << trim(cp) << ","
                     << trim(ar) << "," << trim(ag) << "," << trim(cr) << "," << trim(av) << "," << trim(oid) << "\n";
            }
        }

        // Close files
        file.close();
        temp.close();

        // Replace original property file
        remove("database/properties.csv");
        rename("temp/temp.csv", "database/properties.csv");

        // Determine secondary file based on property type
        string secFile = "";

        if (ptype == "House") secFile = "database/houses.csv";
        else if (ptype == "Apartment") secFile = "database/apartments.csv";
        else if (ptype == "Commercial") secFile = "database/commercial.csv";

        // Remove property from secondary file
        if (!secFile.empty()) {

            ifstream file2(secFile);

            ofstream temp2("temp/temp.csv");

            if (file2.is_open() && temp2.is_open()) {

                string line;

                while (getline(file2, line)) {

                    if (trim(line).empty()) continue;

                    // Updated substring search to find ','
                    string firstField = trim(line.substr(0, line.find(',')));

                    // Keep all records except matching property ID
                    if (!firstField.empty() && stoi(firstField) != prop_id)

                        temp2 << line << "\n";
                }

                file2.close();
                temp2.close();

                remove(secFile.c_str());
                rename("temp/temp.csv", secFile.c_str());
            }
        }

        // Success message
        cout << "Property ID " << prop_id << " removed successfully." << endl;
    }

    //viewPropertyDetails

    // Displays full details of a property
    void viewPropertyDetails(int prop_id) {

        // Open property database
        ifstream file("database/properties.csv");

        // File validation
        if (!file.is_open()) {
            cout << "Error: Could not open properties.csv!" << endl;
            return;
        }

        bool found = false;

        // Variables for property fields
        string id, type, sec, bp, cp, ar, ag, cr, av, oid;

        // Search for requested property ID
        while (getline(file, id, ',') && getline(file, type, ',') && getline(file, sec, ',') && getline(file, bp, ',') && getline(file, cp, ',') &&
               getline(file, ar, ',') && getline(file, ag, ',') && getline(file, cr, ',') &&
               getline(file, av, ',') && getline(file, oid)) {

            if (stoi(trim(id)) == prop_id) {

                found = true;

                // Display property information
                cout << "==================================" << endl;
                cout << "PROPERTY DETAILS              " << endl;
                cout << "==================================" << endl;
                cout << "ID : " << trim(id) << endl;
                cout << "Type : " << trim(type) << endl;
                cout << "Sector : " << trim(sec) << endl;
                cout << "Base Price : PKR " << fixed << setprecision(2) << stod(trim(bp)) << endl;
                cout << "Current Price: PKR " << fixed << setprecision(2) << stod(trim(cp)) << endl;
                cout << "Area : " << trim(ar) << "sq ft" << endl;
                cout << "Age : " << trim(ag) << "years" << endl;
                cout << "Condition : " << conditionLabel(stod(trim(cr))) << endl;
                cout << "Available : " << (trim(av) == "1" ? "Yes" : "No") << endl;
                cout << "Owner ID : " << trim(oid) << endl;
                cout << "==================================" << endl;

                break;
            }
        }

        // Close file
        file.close();

        // Handle invalid property ID
        if (!found)
            cout << "Error: Property ID " << prop_id << " not found!" << endl;
    }

    //renovate

    // Renovates property and updates value/condition
    void renovate(int prop_id, double investment) {

        // Open original property file
        ifstream file("database/properties.csv");

        // Open temp file for updated records
        ofstream temp("temp/temp.csv");

        // File validation
        if (!file.is_open() || !temp.is_open()) {
            cout << "Error: Could not open files for renovation!" << endl;
            return;
        }

        bool found = false;

        // Variables for property fields
        string id, type, sec, bp, cp, ar, ag, cr, av, oid;

        // Read all property records
        while (getline(file, id, ',') && getline(file, type, ',') && getline(file, sec, ',') && getline(file, bp, ',') && getline(file, cp, ',') &&
               getline(file, ar, ',') && getline(file, ag, ',') && getline(file, cr, ',') &&
               getline(file, av, ',') && getline(file, oid)) {

            // Match requested property ID
            if (stoi(trim(id)) == prop_id) {

                found = true;

                // Current property value and condition
                double oldPrice = stod(trim(cp));
                double oldCond = stod(trim(cr));

                // Updated property value after investment
                double newPrice = oldPrice + investment;

                // Default condition remains unchanged
                double newCond = oldCond;

                // Upgrade condition if investment exceeds 5%
                if (investment > 0.05 * oldPrice) {

                    if (oldCond >= 1.00)

                        cout << "Property is already in Excellent condition!" << endl;

                    else {

                        // Upgrade condition level
                        newCond = upgradeCondition(oldCond);

                        cout << "Condition upgraded: " << conditionLabel(oldCond) << " to " << conditionLabel(newCond) << endl;
                    }
                }

                else {

                    cout << "Note: Investment < 5% of property value." << endl;
                    cout << "Price updated but condition unchanged." << endl;
                }

                // Write updated property record
                temp << fixed << setprecision(2) << trim(id) << "," << trim(type) << "," << trim(sec) << ","
                     << trim(bp) << "," << newPrice << "," << trim(ar) << "," << trim(ag) << "," << fixed << setprecision(2) << newCond << ","
                     << trim(av) << "," << trim(oid) << "\n";

                cout << "Renovation complete. New value: PKR " << fixed << setprecision(2) << newPrice << endl;
            }

            else {

                // Copy unchanged records
                temp << trim(id) << "," << trim(type) << "," << trim(sec) << "," << trim(bp) << "," << trim(cp) << ","
                     << trim(ar) << "," << trim(ag) << "," << trim(cr) << "," << trim(av) << "," << trim(oid) << "\n";
            }
        }

        // Close files
        file.close();
        temp.close();

        // Handle invalid property ID
        if (!found) {

            cout << "Error: Property ID " << prop_id << " not found!" << endl;

            remove("temp/temp.csv");

            return;
        }

        // Replace original file with updated file
        remove("database/properties.csv");
        rename("temp/temp.csv", "database/properties.csv");
    }

    //pricePerSqFt
    
    // Calculates property price per square foot
    double pricePerSqFt(int prop_id) {

        // Open property database
        ifstream file("database/properties.csv");

        // File validation
        if (!file.is_open()) {
            cout << "Error: Could not open properties.csv!" << endl;
            return -1.0;
        }

        // Variables for property fields
        string id, type, sec, bp, cp, ar, ag, cr, av, oid;

        // Search matching property ID
        while (getline(file, id, ',') && getline(file, type, ',') && getline(file, sec, ',') && getline(file, bp, ',') && getline(file, cp, ',') &&
               getline(file, ar, ',') && getline(file, ag, ',') && getline(file, cr, ',') &&
               getline(file, av, ',') && getline(file, oid)) {

            if (stoi(trim(id)) == prop_id) {

                file.close();

                // Convert area and price into numeric values
                int sqft = stoi(trim(ar));
                double price = stod(trim(cp));

                // Prevent division by zero
                if (sqft <= 0) {

                    cout << "Error: Area must be greater than zero!" << endl;

                    return -1.0;
                }

                // Calculate price per square foot
                double result = price / sqft;

                cout << "Price per Sq.Ft for Property ID " << prop_id << ": PKR " << fixed << setprecision(2) << result << endl;

                return result;
            }
        }

        // Close file
        file.close();

        // Handle invalid property ID
        cout << "Error: Property ID " << prop_id << " not found!" << endl;

        return -1.0;
    }

    //calculatePrice

    // Calculates market-adjusted property price
    double calculatePrice(int prop_id) {

        // Open property database
        ifstream pfile("database/properties.csv");

        // File validation
        if (!pfile.is_open()) {
            cout << "Error: Could not open properties.csv!" << endl;
            return -1.0;
        }

        bool found = false;

        // Property information variables
        double propValue = 0.0;

        string propSec, propType;

        string id, ptype, sec, bp, cp, ar, ag, cr, av, oid;

        // Search property record
        while (getline(pfile, id, ',') && getline(pfile, ptype, ',') && getline(pfile, sec, ',') && getline(pfile, bp, ',') && getline(pfile, cp, ',') &&
               getline(pfile, ar, ',') && getline(pfile, ag, ',') && getline(pfile, cr, ',') &&
               getline(pfile, av, ',') && getline(pfile, oid)) {

            if (stoi(trim(id)) == prop_id) {

                found = true;

                // Store required property information
                propValue = stod(trim(cp));
                propSec = trim(sec);
                propType = trim(ptype);

                break;
            }
        }

        // Close property file
        pfile.close();

        // Handle invalid property ID
        if (!found) {

            cout << "Error: Property ID " << prop_id << " not found!" << endl;

            return -1.0;
        }

        // Open sector database
        ifstream file("database/sectors.csv");

        // File validation
        if (!file.is_open()) {
            cout << "Error: Could not open sectors.csv!" << endl;
            return -1.0;
        }

        // Default sector factor values
        double demand = 1.0, devIdx = 1.0, safeIdx = 1.0;

        bool sFound = false;

        // Variables for sector fields
        string sname, scount, sval, sdmd, sdev, ssafe;

        // Search matching sector
        while (getline(file, sname, ',') && getline(file, sdmd, ',') && getline(file, ssafe, ',')
               && getline(file, sdev, ',') && getline(file, scount, ',') && getline(file, sval)) {

            if (trim(sname) == propSec) {

                // Extract sector factors
                demand = stod(trim(sdmd));
                devIdx = stod(trim(sdev));
                safeIdx = stod(trim(ssafe));

                sFound = true;

                break;
            }
        }

        // Close sector file
        file.close();

        // Warning if sector does not exist
        if (!sFound) cout << "Warning: Sector not found. Using default factor =1.0" << endl;

        // Default property type multiplier
        double typeFactor = 1.0;

        // Assign multiplier according to property type
        if (propType == "House") typeFactor = 0.85;
        else if (propType == "Apartment") typeFactor = 1.05;
        else if (propType == "Commercial") typeFactor = 1.25;

        // Final market price formula
        double marketPrice = propValue * typeFactor * ((devIdx + safeIdx + demand) / 3.0);

        // Display market price details
        cout << "MARKET PRICE CALCULATION (ID: " << prop_id << ")" << endl;
        cout << "==================================" << endl;
        cout << "Current Value : PKR " << fixed << setprecision(2) << propValue << endl;
        cout << "Type : " << propType << "[Factor: " << typeFactor << "]" << endl;
        cout << "Sector : " << propSec << endl;
        cout << "Demand Level : " << demand << endl;
        cout << "Dev. Index : " << devIdx << endl;
        cout << "Safety Index : " << safeIdx << endl;
        cout << "----------------------------------" << endl;
        cout << "Market Price : PKR " << fixed << setprecision(2) << marketPrice << endl;
        cout << "==================================" << endl;

        return marketPrice;
    }

    // Virtual destructor for proper cleanup in derived classes
    virtual ~Property() {}
};