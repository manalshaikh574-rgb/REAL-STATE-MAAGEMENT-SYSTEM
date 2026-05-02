#include "cli_engine.h"
#include "user.h"

//Directory creation
#ifdef _WIN32
    #include <direct.h>
    #define MKDIR(path) _mkdir(path)
#else
    #include <sys/stat.h>
    #include <sys/types.h>
    #define MKDIR(path) mkdir(path, 0777)
#endif


#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>
#include <stdexcept>

//important headers
#include "utils.h"
#include "Property.h"
#include "House.h"
#include "Apartment.h"
#include "Commercial.h"

using namespace std;

//Status changing condition

// Converts condition string into numerical rating
double conditionToDouble(const string& cond){

    // Create lowercase copy for case-insensitive comparison
    string c = cond;

    transform(c.begin(), c.end(), c.begin(), ::tolower);

    // Map condition labels to decimal values
    if(c == "bad") return 0.25;
    if(c == "good") return 0.50;
    if(c == "fair") return 0.75;
    if(c == "excellent") return 1.00;

    // Default fallback if invalid condition is entered
    cout<<"Warning: Unknown condition '"<<cond<<"'. Defaulting to Bad (0.25)."<<endl;
    return 0.25;
}

//HELPER getPropertyType

// Returns property type using property ID
string getPropertyType(int prop_id){

    // Open property database
    ifstream file("database/properties.csv");

    // Return empty string if file cannot open
    if(!file.is_open()) return "";

    bool found=true;

    string my_type;

    // Variables for reading CSV fields
    string id, type, sector, bp, cp, ar, ag, cr, av, oid;

    // Read records line-by-line
    while (getline(file, id, ',') &&
           getline(file, type, ',') &&
           getline(file, sector, ',') &&
           getline(file, bp, ',') &&
           getline(file, cp, ',') &&
           getline(file, ar, ',') &&
           getline(file, ag, ',') &&
           getline(file, cr, ',') &&
           getline(file, av, ',') &&
           getline(file, oid)) {

        // Match entered property ID
        if(stoi(trim(id)) == prop_id){

            found=true;

            // Store matching property type
            my_type=trim(type);

            break;
        }
    }

    // Close file after reading
    file.close();

    // Property not found case
    if(!found){
        return "could_not Find";
    }

    // Return matched property type
    return my_type;

}

// Validates whether a given owner ID belongs to a seller
bool isValidSeller(int ownerId) {

    // Open user database
    ifstream userFile("database/users.csv");

    // File validation
    if (!userFile.is_open()) {
        cout << "Error: Could not open users.csv for verification!" << endl;
        return false;
    }

    // Variables for CSV reading
    string uid, role, name, email, balance;

    bool found = false;

    // Read every user record
    while (getline(userFile, uid, ',') && 
           getline(userFile, role, ',') && 
           getline(userFile, name, ',') && 
           getline(userFile, email, ',') && 
           getline(userFile, balance)) {
        
        // Use trim to handle potential whitespace issues
        if (stoi(trim(uid)) == ownerId) {

            // Check if matched user has seller role
            if (normalize(trim(role)) == "seller") {

                found = true;
                break;

            } else {

                // User exists but is not registered as seller
                cout << "Error: User ID " << ownerId << " is not registered as a Seller!" << endl;

                userFile.close();

                return false;
            }
        }
    }

    // Close file after reading
    userFile.close();

    // Handle invalid owner ID
    if (!found) {
        cout << "Error: Owner ID " << ownerId << " does not exist in the database!" << endl;
    }

    return found;
}

//add Property

void Property::addProperty(Property* p){

    // 1. Sector validation

    // Stores sector statistics values
    double demandLevel, devIndex, safetyIndex;

    // Verify sector exists before property insertion

    if(!p->sectorExists(p->sector, demandLevel, devIndex, safetyIndex)){
        cout<<"\nError: Sector '"<<p->sector<<"' does not exist in sectors.csv!"<<endl;
        return; 
    }

    // 2. Duplicate ID checking

    // Open property database for duplicate validation
    ifstream check("database/properties.csv");

    if(check.is_open()){

        string line;

        // Read each property record
        while (getline(check, line)){

            // Skip empty lines
            if(trim(line).empty()) continue;

            // Find first comma separator
            size_t pipe = line.find(',');

            if(pipe != string::npos){

                // Extract property ID from line
                string existingId = trim(line.substr(0, pipe));

                // Compare existing ID with new property ID
                if(!existingId.empty() && stoi(existingId) == p->id){

                    cout<<"\nError: Property ID "<<p->id<<" already exists!"<<endl;

                    check.close();

                    return; 
                }
            }
        }

        // Close duplicate-check file
        check.close();
    }

    // --- NEW: USER VALIDATION BLOCK ---
    // Checks if ownerId exists and is a "seller" in users.csv
    
    // Open user database
    ifstream uFile("database/users.csv");

    if(!uFile.is_open()){
        cout << "Error: Could not verify owner. users.csv missing!" << endl;
        return;
    }

    bool sellerValid = false;

    // Variables for user record reading
    string uid, urole, uname, uemail, ubal;

    // Format: 2001,seller,Ahmed,ahmed@gmail.com,8.44239e+006

    while(getline(uFile, uid, ',') && getline(uFile, urole, ',') && 
          getline(uFile, uname, ',') && getline(uFile, uemail, ',') && 
          getline(uFile, ubal)){
        
        // Match entered owner ID
        if(stoi(trim(uid)) == p->ownerId){

            // Verify role is seller
            if(normalize(trim(urole)) == "seller"){

                sellerValid = true;

                break;
            }
        }
    }

    // Close user file
    uFile.close();

    // Reject invalid seller IDs
    if(!sellerValid){
        cout << "Error: Owner ID " << p->ownerId << " is not a valid Seller in the system!" << endl;
        return;
    }
    // ----------------------------------

    // 3. Appends common record to properties.csv

    // Open property database in append mode
    ofstream pfile("database/properties.csv", ios::app);

    if(!pfile.is_open()){
        cout<<"Error: Could not open properties.csv for writing!"<<endl;
        return; 
    }

    // Write common property fields
    pfile<<fixed<<setprecision(2)<<p->id<<","<<p->type<<","
         <<p->sector<<","<<p->basePrice<<","<<p->currentPrice<<","<<p->area<<","
         <<p->age<<","<<p->conditionRating<<","<<(p->isAvailable ? 1 : 0)<<","<<p->ownerId <<"\n";

    // Close property file
    pfile.close();

    // 4. Dynamic casting (Specific File Updates)

    // Try converting Property pointer into House pointer
    House* h = dynamic_cast<House*>(p);

    // Try converting Property pointer into Apartment pointer
    Apartment* a = dynamic_cast<Apartment*>(p);

    // Try converting Property pointer into Commercial pointer
    Commercial* c = dynamic_cast<Commercial*>(p);

    // House-specific file update
    if(h != nullptr){

        ofstream hfile("database/houses.csv", ios::app);

        if(hfile.is_open()){

            hfile<<h->getId()<<","<<h->getBedrooms()<<","<<h->getBathrooms()<<","
                 <<(h->getHasGarden() ? 1 : 0)<<","<<(h->getHasGarage() ? 1 : 0)<<","<<h->getFloors() <<"\n";

            hfile.close();
        }
    }

    // Apartment-specific file update
    else if(a != nullptr){

        ofstream afile("database/apartments.csv", ios::app);

        if(afile.is_open()){

            // Apartment maintenance cost = 1.5% of base price
            double maint = 0.015 * a->getBasePrice();

            afile<<a->getId()<<","<<a->getFloor()<<","<<fixed<<setprecision(2)<<maint<<"\n";

            afile.close();
        }
    } 

    // Commercial-specific file update
    else if(c != nullptr){

        ofstream cfile("database/commercial.csv", ios::app);

        if(cfile.is_open()){

            cfile<<c->getId()<<","<<c->getFloors()<<"\n";

            cfile.close();
        }
    }

    // 5. Update sector record

    // Refresh sector statistics after adding property
    p->updateSector(p->sector, p->basePrice, p->type); 
    
    // Success message
    cout<<"\nProperty Added Successfully!"<<endl;
    cout<<"=================================="<<endl;
    cout<<"Assigned ID : "<<p->id<<endl;
    cout<<"Owner ID    : "<<p->ownerId<<" (Verified)"<<endl;
    cout<<"Type        : "<<p->type <<endl;
    cout<<"Sector      : "<<p->sector <<endl;
    cout<<"Base Price  : PKR "<<fixed<<setprecision(2)<<p->basePrice<<endl;
    cout<<"=================================="<<endl;
}

//creating directories

// Creates required folders and files for the system
void setupDirectories(){

    // Create database directory
    MKDIR("database");

    // Create temp directory
    MKDIR("temp");

    // List of required CSV files
    const char* files[] = {
        "database/properties.csv",
        "database/houses.csv",
        "database/apartments.csv",
        "database/commercial.csv",
        "database/sectors.csv",
        "database/users.csv",
        "database/agents.csv",
        "database/listings.csv",
        "database/market.csv" 
    };

    // Create files if they do not exist
    for(const char* f : files){

        ofstream touch(f, ios::app);

        touch.close(); }
}

//tokenize input

// Splits user command into tokens
vector<string> tokenize(const string& input){

    vector<string> tokens;

    // Stream used for parsing input
    istringstream iss(input);

    string token;

    while (iss >> ws){                     //skip leading whitespace

        // Handle quoted strings as single token
        if(iss.peek() == '"'){

            iss.get();                      //consume opening "

            getline(iss, token, '"');       //read until closing "
        } 
    
    else

        // Read normal token
        iss >> token;

        // Store token if not empty
        if(!token.empty())

            tokens.push_back(token);

            token.clear();
    }

    // Return tokenized command
    return tokens;
}