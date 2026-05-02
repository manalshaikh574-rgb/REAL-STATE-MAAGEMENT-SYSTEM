//Apartment.h: Derived class for apartment properties
#pragma once
#include "Property.h"
using namespace std;

//Apartment class 
class Apartment : public Property{
private:
    int floor;
    double maintenanceCost; //1.5% of basePrice

public:

    // Constructor initializes both Property and Apartment-specific fields
    Apartment(int id, string sec, double price,
              int area, int age, double cond, bool avail, int ownerId,
              int floor, double maintenanceCost) : Property(id, sec, price, area, age, cond, avail, ownerId, "Apartment"),
          floor(floor), maintenanceCost(maintenanceCost){}

    // Getter for apartment floor number
    int getFloor() const{ return floor; }

    // Getter for annual maintenance cost
    double getMaintenanceCost() const{ return maintenanceCost; }
    
    //yearlyMaintenance 1.5% of annual cost
    double yearlyMaintenance(int prop_id){

        // Open common property database
        ifstream file("database/properties.csv");

        // File open validation
        if(!file.is_open()){
            cout<<"Error: Could not open properties.txt!"<<endl;
            return -1.0; }
            
        // Variables for reading CSV fields
        string id, type, sec, bp, cp, ar, ag, cr, av, oid;

        // Read every property record line-by-line
        while(getline(file, id, ',') && getline(file, type, ',') && getline(file, sec, ',') && getline(file, bp, ',') && getline(file, cp, ',') && 
        	  getline(file, ar, ',') && getline(file, ag, ',') && getline(file, cr, ',') && 
        	  getline(file, av, ',') && getline(file, oid)){

            // Match property ID with requested apartment ID
            if(stoi(trim(id)) ==prop_id){

                file.close();

                // Convert base price string into double
                double basePr =stod(trim(bp));

                // Apartment maintenance is fixed at 1.5% of base price
                double yearly =0.015 * basePr;

                // Display maintenance details
                cout<<"Yearly Maintenance (Apartment ID: "<<prop_id<<")"<<endl;
                cout<<"Base Price : PKR "<<fixed<<setprecision(2)<<basePr<<endl;
                cout<<"Annual Maintenance: PKR "<<fixed<<setprecision(2)<<yearly<<"(1.5%)"<<endl;

                return yearly;
            }
        }

        // Close file after reading completes
        file.close();

        // Property not found case
        cout<<"Error: Property ID "<<prop_id<<" not found!"<<endl;
        return -1.0;
    }

    //display data from properties.csv and apartments.csv

    void display() override{

        // Open main property file
        ifstream pfile("database/properties.csv");

        // Validate file opening
        if(!pfile.is_open()){
            cout<<"Error: Could not open properties.txt!"<<endl;
            return;
        } 

        bool found =false;

        // Variables for common property fields
        string pid, ptype, sec, bp, cp, ar, ag, cr, av, oid;

        // Search for matching apartment ID in properties.csv
        while(getline(pfile, pid, ',') && getline(pfile, ptype, ',') && getline(pfile, sec, ',') && getline(pfile, bp, ',') && getline(pfile, cp, ',') &&
			  getline(pfile, ar, ',') && getline(pfile, ag, ',') && getline(pfile, cr, ',') && 
			  getline(pfile, av, ',') && getline(pfile, oid)){

            // Stop when correct property record is found
            if(stoi(trim(pid)) ==id){
                found =true;
                break; }
        }

        // Close common property file
        pfile.close();

        // Handle invalid apartment ID
        if(!found){
            cout<<"Error: Apartment ID "<<id<<" not found!"<<endl;
            return;
        }

        //apartment fields 

        // Open apartment-specific database
        ifstream afile("database/apartments.csv");

        // File validation
        if(!afile.is_open()){
            cout<<"Error: Could not open apartments.txt!"<<endl;
            return; }

        // Variables for apartment-specific fields
        string aid, afloor, amaint;
        bool afound =false;

        // Search apartment-specific record
        while(getline(afile, aid, ',') && getline(afile, afloor, ',') && getline(afile, amaint)){

            // Match apartment ID
            if(stoi(trim(aid)) ==id){
                afound =true;
                break; }
        }

        // Close apartment file
        afile.close();

        //Printing combined output
        
        cout<<"	APARTMENT DETAILS                "<<endl;
        cout<<"=================================="<<endl;

        // Display common property information
        cout<<"ID : "<<trim(pid)<<endl;
        cout<<"Type : "<<trim(ptype)<<endl;
        cout<<"Sector : "<<trim(sec)<<endl;
        cout<<"Base Price : PKR "<<fixed<<setprecision(2)<<stod(trim(bp))<<endl;
        cout<<"Current Price: PKR "<<fixed<<setprecision(2)<<stod(trim(cp))<<endl;
        cout<<"Area : "<<trim(ar)<<"sq ft"<<endl;
        cout<<"Age : "<<trim(ag)<<"years"<<endl;
        cout<<"Condition : "<<conditionLabel(stod(trim(cr)))<<endl;
        cout<<"Available : "<<(trim(av) =="1"? "Yes": "No")<<endl;
        cout<<"Owner ID : "<<trim(oid)<<endl;

        // Display apartment-specific information only if found
        if(afound){
            cout<<"----------------------------------"<<endl;
            cout<<"[Apartment-Specific Info]"<<endl;
            cout<<"Floor Number : "<<trim(afloor)<<endl;
            cout<<"Annual Maint.: PKR "<<fixed<<setprecision(2)<<stod(trim(amaint))<<endl; }

        cout<<"=================================="<<endl;
    }
};