#include "user.h"
#include "command_handler.h"
#include "market_system.h"
#include "tcp_client.h"
#include "cli_engine.h"
#include "Property.h"
#include "House.h"
#include "Apartment.h"
#include "Commercial.h"
#include "utils.h"


#include <fstream>
#include <iostream>
#include <sstream>
#include <cstdlib>
#include <iomanip>
#include <algorithm>
#include <stdexcept>
#include <string>

Sector s;
Market m;

void handle(vector<string> cmd){ 


    ///////////////////////////////////////////////////////////////////////
    //Member 1: Functions

    if(cmd.empty()){
        return;
    }

    string action=normalize(cmd[0]);



    if(cmd[0] == "create_account") {
        createAccount(cmd[1],cmd[2],cmd[3]);
    }

    else if(action=="show") {
        showUser(stoi(cmd[1]));
    }

    else if(action=="update_profile") {
        updateProfile(stoi(cmd[1]),cmd[2],cmd[3]);
    }

    else if(action == "deposit"){

        if(cmd.size() < 3) {
            cout << "Usage: deposit id amount" << endl;
            return;
        }

        int uid = stoi(cmd[1]);
        double amount = stod(cmd[2]);

        // since deposit is inside User, we call via a temp object OR better: move it outside class
        
        User* user = loadUser(uid);

        if(user){
            user->deposit(cmd[1], amount);
            delete user;

        }

        else{
            cout << "User not found!" << endl;
        }
    }


    else if(action=="withdraw") {

        if(cmd.size()<3) {
            cout<<"Usage: withdraw id amount"<<endl;
            return;
        }

        int uid=stoi(cmd[1]);
        double amount=stod(cmd[2]);

        User* user=loadUser(uid);
    
        if(user){
            user->withdraw(cmd[1], amount);
            delete user;
        }
        
        else{
            cout<<"User not found!"<<endl;
        }
    }

    else if(action == "transfer") {

        if(cmd.size() < 4) {
            cout << "Usage: transfer sender_id receiver_id amount" << endl;
            return;
        }

        string sender = cmd[1];
        string receiver = cmd[2];
        double amount = stod(cmd[3]);

        User* user = loadUser(stoi(sender));

        if(user){
            user->transfer(sender, receiver, amount);
            delete user;
        }

        else{
            cout<<"Sender not found!"<<endl;
            
        }
    
    }

    else if(action == "view_agents"){

        if(cmd.size() != 1){
            cout << "Usage: view_agents" << endl;
            return;
        }

        view_agents();
    }

    else if(action == "transaction_history") {

        if(cmd.size() < 2) {
            cout << "Usage: history user_id" << endl;
            return;
        }

        string uid = cmd[1];

        User* user = loadUser(stoi(uid));

        if(user){
            user->show_transactions(uid);
            delete user;
        }
        else{
            cout << "User not found!" << endl;
        }
    }

    else if (action == "list_property") {

        if (cmd.size() < 4) {
            cout << "Usage: list_property <user_id> <agent_id> <property_id>" << endl;
            return;
        }

        int uid = stoi(cmd[1]);
        int aid = stoi(cmd[2]);
        int prop_id = stoi(cmd[3]);

        User* user = loadUser(uid);

        if(user) {

            Seller* seller = dynamic_cast<Seller*>(user);

            if (seller) {
                seller->listProperty(prop_id, aid);
            }
        
            else{
                cout << "Unauthorized: Only Sellers can list properties!" << endl;
            }

        
            delete user;
        }
        
        else{
            cout << "User not found!" << endl;
        }
    }

    else if(action=="remove_listing") {
    
        if(cmd.size() < 3) {
            cout << "Usage: remove_listing <user_id> <property_id>" << endl;
            return;
        }

        int uid = stoi(cmd[1]);
        int pid = stoi(cmd[2]);

        User* user = loadUser(uid);

        if(user){

            Seller* seller = dynamic_cast<Seller*>(user);

            if(seller) {
            seller->removeListing(pid);
            }
        
            else{
                cout<<"Unauthorized: Only Sellers can remove listings!"<<endl;
            }

            delete user;
        }

        else{
            cout << "User not found!" << endl;
        }

    }

    else if(action=="view_my_listings"){

        if(cmd.size() < 2) {
            cout << "Usage: view_my_listings <user_id>" << endl;
            return;
        }

        int uid = stoi(cmd[1]);

        User* user = loadUser(uid);

        if(user){

            Seller* seller = dynamic_cast<Seller*>(user);

            if(seller) {
                seller->view_myListings(cmd[1]);
            } 

            else{
                cout << "Unauthorized: Only Sellers can view their listings!" << endl;
            }

            delete user;
        } 
        
        else{
            cout << "User not found!" << endl;
        }
    }

    else if(action == "search_property_by_filter") {

        if(cmd.size() < 4) {
            cout << "Usage: search_property <user_id> <sector> <type>" << endl;
            return;
        }

        int uid = stoi(cmd[1]);
        string sector = cmd[2];
        string type = cmd[3];

        User* user = loadUser(uid);

        if(user){

            Buyer* buyer = dynamic_cast<Buyer*>(user);

            if(buyer){
                buyer->search_properties_by_filter(sector, type);
            }
            
            else{
                cout << "Unauthorized: Only Buyers can search properties!" << endl;
            }

            delete user;
        }

        else{
            cout << "User not found!" << endl;
        }
    }


    else if(action == "update_property_price") {

        if(cmd.size() < 4) {
            cout << "Usage: update_property_price <user_id> <property_id> <new_price>" << endl;
            return;
        }

        int uid = stoi(cmd[1]);
        int pid = stoi(cmd[2]);
        double newPrice = stod(cmd[3]);

        User* user = loadUser(uid);

        if(user){

            Seller* seller = dynamic_cast<Seller*>(user);

            if(seller) {
                seller->updatePropertyPrice(pid, newPrice);
            }
            else{   
                cout << "Unauthorized: Only Sellers can update property prices!" << endl;
            }

            delete user;

        }

        else{
            cout << "User not found!" << endl;
        }
    }

    else if(action == "buy_property") {

        if(cmd.size() < 3){
            cout<<"Usage: buy_property <user_id> <property_id>"<<endl;
            return;
        }

        int uid = stoi(cmd[1]);
        int pid = stoi(cmd[2]);

        User* user = loadUser(uid);

        if(user){

            Buyer* buyer = dynamic_cast<Buyer*>(user);

            if(buyer){
                buyer->buy_property(pid);
            }
        
            else{
                cout<<"Unauthorized: Only Buyers can buy properties!"<<endl;
            }

            delete user;
        }
        else{
            cout<<"User not found!"<<endl;
        }
    }

    ///////////////////////////////////////////////////////////////////////////////////////////////////////
    //  Member 2: Functions: //

    else if(action == "add_property") {

        if(cmd.size() < 8){
            cout << "\nUsage: add_property <Type> <Sector> <BasePrice> <Area> <Age> <Condition> <OwnerID>\n";
            cout << "Types : House | Apartment | Commercial\n";
            cout << "Conditions : Bad | Good | Fair | Excellent\n";
            return;
        }

        // SHIFTED ARGUMENTS (NO LOCATION)
        
        string propType = cmd[1];
        string sector    = cmd[2];
        double basePrice = stod(cmd[3]);
        int area         = stoi(cmd[4]);
        int age          = stoi(cmd[5]);
        double condRat   = conditionToDouble(cmd[6]);
        int ownerID      = stoi(cmd[7]);

        // Validation
        
        if(propType != "House" && propType != "Apartment" && propType != "Commercial"){
            cout << "\nError: Unknown type '" << propType << "'.\n";
            return;
        }

        if(basePrice <= 0 || area <= 0 || age < 0 || ownerID <= 0){
            cout << "\nError: Invalid numeric input!\n";
            return;
        }

        int newID = getPrevPropID() + 1;
        Property* p = nullptr;

        if(propType == "House"){

            cout << "\n---- House Details Required ----\n";
 
            int bedrooms, bathrooms, floors;
            char gardenIn, garageIn;

            cout << "Bedrooms : "; 
            cin >> bedrooms;
            cout << "Bathrooms : "; 
            cin >> bathrooms;
            cout << "Garden (y/n) : "; 
            cin >> gardenIn;
            cout << "Garage (y/n) : "; 
            cin >> garageIn;
            cout << "Floors : "; 
            cin >> floors;

           cin.ignore();

           bool garden = (gardenIn=='y'||gardenIn=='Y'||gardenIn=='1');
           bool garage = (garageIn=='y'||garageIn=='Y'||garageIn=='1');

            p = new House(newID, sector, basePrice, area, age, condRat,
                true, ownerID,
                bedrooms, bathrooms, garden, garage, floors);
        }

        else if(propType == "Apartment"){

            cout << "\n---- Apartment Details Required ----\n";

            int floorNum;
            cout << "Floor Number : ";
            cin >> floorNum;
            cin.ignore();

            double maint = 0.015 * basePrice;

            p = new Apartment(newID, sector, basePrice, area, age, condRat, true, ownerID, floorNum, maint);
    
        }

        else { // Commercial

            cout << "\n---- Commercial Details Required ----\n";

            int floors;
            cout << "Floors : ";
            cin >> floors;
            cin.ignore();

            p=new Commercial(newID, sector, basePrice, area, age, condRat,
                true, ownerID,
                floors);
        }

        p->addProperty(p);
        delete p;
    }

    else if (action == "display_property") {
 
        if(cmd.size() < 2){
            cout << "\nUsage: display_property <propID>\n" << endl;
            return; 
        }

        int pid = stoi(cmd[1]);

        ifstream file("database/properties.csv");
        
        if(!file.is_open()){
            cout << "\nError: Could not open properties.csv!\n" << endl;
            return;
        }

        string id, type, sector, bp, cp, area, age, cond, avail, owner;
        bool found = false;

        while(getline(file, id, ',') &&
           getline(file, type, ',') &&
           getline(file, sector, ',') &&
           getline(file, bp, ',') &&
           getline(file, cp, ',') &&
           getline(file, area, ',') &&
           getline(file, age, ',') &&
           getline(file, cond, ',') &&
           getline(file, avail, ',') &&
           getline(file, owner)) {

        
            if(trim(id).empty()) continue;

            if(stoi(trim(id)) == pid){

                found = true;

                cout << "\n=========== PROPERTY DETAILS ===========\n";

                cout << "ID            : " << trim(id) << endl;
                cout << "Type          : " << trim(type) << endl;
                cout << "Sector        : " << trim(sector) << endl;
                cout << "Base Price    : PKR " << trim(bp) << endl;
                cout << "Current Price : PKR " << trim(cp) << endl;
                cout << "Area          : " << trim(area) << " sqft\n";
                cout << "Age           : " << trim(age) << " years\n";
                cout << "Condition     : " << conditionLabel(stod(trim(cond))) << endl;
                cout << "Available     : " << (trim(avail) == "1" ? "Yes" : "No") << endl;
                cout << "Owner ID      : " << trim(owner) << endl;

                cout << "========================================\n\n";

                break;
            }
        }

        file.close();

        if(!found){
            cout << "\nError: Property ID " << pid << " not found in the database!\n" << endl;
        } 
    }

    else if (action == "house_details") {

        if(cmd.size() < 2){
            cout << "\nUsage: house_details <propID>\n" << endl;
            return; 
        }

        int pid = stoi(cmd[1]);

        string ptype = getPropertyType(pid);
        
        if(ptype.empty()){
            cout << "\nError: Property ID " << pid << " not found!\n" << endl;
            return; 
        }

        if(ptype != "House"){
            cout << "\nError: Property ID " << pid << " is a " << ptype << ", not a House!\n";
            return;
        }

        ifstream file("database/houses.csv");
        
        if(!file.is_open()){
            cout << "\nError: Could not open houses.csv!\n" << endl;
            return;
        }

        string id, beds, baths, garden, garage, floors;
        bool found = false;

        while(getline(file, id, ',') &&
          getline(file, beds, ',') &&
          getline(file, baths, ',') &&
          getline(file, garden, ',') &&
          getline(file, garage, ',') &&
          getline(file, floors)){

            if(trim(id).empty()) continue;

            if(stoi(trim(id)) == pid){

                found = true;

                cout << "\n======= HOUSE EXTRA DETAILS =======\n";
                cout << "Bedrooms  : " << trim(beds) << endl;
                cout << "Bathrooms : " << trim(baths) << endl;
                cout << "Garden    : " << (trim(garden) == "1" ? "Yes" : "No") << endl;
                cout << "Garage    : " << (trim(garage) == "1" ? "Yes" : "No") << endl;
                cout << "Floors    : " << trim(floors) << endl;
                cout << "===================================\n\n";

                break;
            }
        }

        file.close();

        if(!found){
            cout << "\nError: House details not found for Property ID " << pid << "!\n" << endl;
        }
    }

    else if (action == "renovate") {

        if(cmd.size() < 3){
            cout << "\nUsage: renovate <propID> <investment>\n" << endl;
            return; 
        }

        int pid = stoi(cmd[1]);
        double investment = stod(cmd[2]);

        if(pid <= 0 || investment <= 0){
            cout << "\nError: Invalid input!\n" << endl;
            return;
        }

        if(getPropertyType(pid) != "House"){
            cout << "\nError: Renovate only applies to House properties!\n" << endl;
            return;
        }

        // Update price in properties.csv
        
        fstream file("database/properties.csv", ios::in);
        vector<string> lines;
        string line;
        bool found = false;

        while(getline(file, line)){
            stringstream ss(line);
            vector<string> parts;
            string temp;

            while(getline(ss, temp, ',')){
                parts.push_back(trim(temp));
            }

            if(parts.size() < 10){
                lines.push_back(line);
                continue;
            }

            if(stoi(parts[0]) == pid){
                double cp = stod(parts[4]);
                cp += investment;
                parts[4] = to_string(cp);
                found = true;
            }

            string newLine = "";
            
            for(int i = 0; i < (int)parts.size(); i++){
                newLine += parts[i];
                if(i != (int)parts.size()-1) newLine += ",";
            }

            lines.push_back(newLine);
        }

        file.close();

        if(!found){
            cout << "\nError: Property not found!\n";
            return;
        }

        ofstream out("database/properties.csv");
        
        for(string &l : lines) out << l << endl;
        out.close();

        cout << "\nRenovation applied successfully!\n" << endl;
    }

    else if (action == "upgrade_room") {

        if(cmd.size() < 3){
            cout << "\nUsage: upgrade_room <propID> <amount>\n" << endl;
            return; 
        }

        int pid = stoi(cmd[1]);
        int extraRooms = stoi(cmd[2]);

        if(extraRooms <= 0){
            cout << "\nError: Invalid room count!\n";
            return;
        }

        if(getPropertyType(pid) != "House"){
            cout << "\nError: Only for House properties!\n";
            return;
        }

        fstream file("database/houses.csv");
        vector<string> lines;
        string line;
        bool found = false;

        while(getline(file, line)){
            stringstream ss(line);
            vector<string> parts;
            string temp;

            while(getline(ss, temp, ',')){
                parts.push_back(trim(temp));
            }

            if(parts.size() < 6){
                lines.push_back(line);
                continue;
            }

            if(stoi(parts[0]) == pid){
                int beds = stoi(parts[1]);
                beds += extraRooms;
                parts[1] = to_string(beds);
                found = true;
            }

            string newLine = "";
            for(int i = 0; i < (int)parts.size(); i++){
                newLine += parts[i];
                if(i != (int)parts.size()-1) newLine += ",";
            }

            lines.push_back(newLine);
        }

        file.close();

        if(!found){
            cout << "\nError: House not found!\n";
            return;
        }

        ofstream out("database/houses.csv");
        for(string &l : lines) out << l << endl;
        out.close();

        cout << "\nRoom upgraded successfully!\n" << endl;
    }

    else if (action == "price_per_sqft") {

        if(cmd.size() < 2){
            cout << "\nUsage: price_per_sqft <propID>\n" << endl;
            return; 
        }

        int pid = stoi(cmd[1]);

        if(pid <= 0){
            cout << "\nError: Property ID must be a positive integer!\n" << endl;
            return; 
        }

        ifstream file("database/properties.csv");
        
        if(!file.is_open()){
            cout << "\nError: Could not open properties.csv!\n" << endl;
            return;
        }

        string id, type, sector, bp, cp, area, age, cond, avail, owner;
        bool found = false;

        while(getline(file, id, ',') &&
           getline(file, type, ',') &&
           getline(file, sector, ',') &&
           getline(file, bp, ',') &&
           getline(file, cp, ',') &&
           getline(file, area, ',') &&
           getline(file, age, ',') &&
           getline(file, cond, ',') &&
           getline(file, avail, ',') &&
           getline(file, owner)) {

        
            if(trim(id).empty()) continue;

            if(stoi(trim(id)) == pid){
                double price = stod(trim(cp));
                double ar = stod(trim(area));

                cout << "\nPrice per sqft: PKR " << (price / ar) << "\n" << endl;

                found = true;
                break;
            }
        }

        file.close();

        if(!found){
            cout << "\nError: Property ID " << pid << " not found!\n" << endl;
        }
    }

    else if (action == "calculate_price") {

        if(cmd.size() < 2){
            cout << "\nUsage: calculate_price <propID>\n" << endl;
            return; 
        }

        int pid = stoi(cmd[1]);

        if(pid <= 0){
            cout << "\nError: Property ID must be a positive integer!\n" << endl;
            return; 
        }

        ifstream file("database/properties.csv");
        
        if(!file.is_open()){
            cout << "\nError: Could not open properties.csv!\n" << endl;
            return;
        }

        string id, type, sector, bp, cp, area, age, cond, avail, owner;
        bool found = false;

        while(getline(file, id, ',') &&
           getline(file, type, ',') &&
           getline(file, sector, ',') &&
           getline(file, bp, ',') &&
           getline(file, cp, ',') &&
           getline(file, area, ',') &&
           getline(file, age, ',') &&
           getline(file, cond, ',') &&
           getline(file, avail, ',') &&
           getline(file, owner)) {

        
            if(trim(id).empty()) continue;

            if(stoi(trim(id)) == pid){

                double basePrice = stod(trim(bp));
                double condition = stod(trim(cond));
                int propertyAge = stoi(trim(age));

                // simple formula (you can tweak)
                double finalPrice = basePrice * condition * (1 - (propertyAge * 0.01));

                cout << "\nCalculated Price: PKR " << fixed << setprecision(0) << finalPrice << "\n" << endl;

                found = true;
                break;
            }
        }

        file.close();

        if(!found){
            cout << "\nError: Property ID " << pid << " not found!\n" << endl;
        }
    }

    else if (action == "yearly_maintenance") {
 
        if(cmd.size() < 2){
            cout << "\nUsage: yearly_maintenance <propID>\n" << endl;
            return; 
        }

        int pid = stoi(cmd[1]);

        string ptype = getPropertyType(pid);
        
        if(ptype.empty()){
            cout << "\nError: Property ID " << pid << " not found!\n" << endl;
            return; 
        }

        ifstream file("database/properties.csv");
        if(!file.is_open()){
            cout << "\nError: Could not open properties.csv!\n" << endl;
            return;
        }

       string id, type, sector, bp, cp, area, age, cond, avail, owner;
       bool found = false;

        while(getline(file, id, ',') &&
           getline(file, type, ',') &&
           getline(file, sector, ',') &&
           getline(file, bp, ',') &&
           getline(file, cp, ',') &&
           getline(file, area, ',') &&
           getline(file, age, ',') &&
           getline(file, cond, ',') &&
           getline(file, avail, ',') &&
           getline(file, owner)) {

        
            if(stoi(trim(id)) == pid){

                double price = stod(trim(cp));
                double maintenance = 0;

                if(ptype == "Apartment")
                    maintenance = price * 0.015;

                else if(ptype == "Commercial")
                    maintenance = price * 0.02;

                else{
                    cout << "\nError: yearly_maintenance applies to Apartment or Commercial only.\n";
                    cout << "Property " << pid << " is a House.\n\n";
                    return;
                }

                cout << "\nYearly Maintenance: PKR " << fixed << setprecision(0) << maintenance << "\n" << endl;

                found = true;
                break;
            }
        }

        file.close();

        if(!found){
            cout << "\nError: Property ID " << pid << " not found!\n" << endl;
        }
    }

    else if (action == "list_properties") {
 
        ifstream file("database/properties.csv");

        if(!file.is_open()){
            cout << "\nError: Could not open properties.csv!\n" << endl;
            return; 
        }

        string id, type, sector, bp, cp, ar, ag, cr, av, oid;
        bool hasAny = false;

        cout << "\n" << string(80, '=') << endl;

        cout<< left
        << setw(6)  << "ID"
        << setw(12) << "Type"
        << setw(12) << "Sector"
        << setw(16) << "Price"
        << setw(12) << "Condition"
        << setw(10) << "Avail" 
        <<"Owner ID" << endl;

        cout << string(80, '-') << endl;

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

        
            if(trim(id).empty()) continue;

            hasAny = true;

            ostringstream priceStr;
            priceStr<< fixed << setprecision(0) << stod(trim(cp));

            cout<< left
            << setw(6)  << trim(id)
            << setw(12) << trim(type)
            << setw(12) << trim(sector)
            << setw(16) << priceStr.str()
            << setw(12) << conditionLabel(stod(trim(cr)))
            << setw(10) << (trim(av) == "1" ? "Yes" : "No")
            << trim(oid) << endl; // Added Owner ID Data
        }

        file.close();

        if(!hasAny)
            cout << "No properties found. Use add_property to add one." << endl;

        cout << string(80, '=') << "\n" << endl;
        
    }

    else if (action == "list_sectors") {
        
        ifstream file("database/sectors.csv");
        
        if(!file.is_open()) {
            cout<<"\nError: Could not open sectors.csv!\n" << endl;
            return;
        }

        string sname, scount, sval, sdmd, sdev, ssafe;
        bool hasAny = false;

        cout << "\n" << string(90, '=') << endl;
        cout << left
        << setw(18) << "Sector"
        << setw(12) << "Demand"
        << setw(12) << "DevIndex"
        << setw(10) << "Safety"
        << setw(10) << "Props"
        << setw(20) << "Valuation (PKR)" << endl;

        cout << string(90, '-') << endl;

        // File format stays SAME:
        // Name , Demand , Safety , DevIndex , Count , Value
        while (getline(file, sname, ',') &&
           getline(file, sdmd, ',') &&
           getline(file, ssafe, ',') &&
           getline(file, sdev, ',') &&
           getline(file, scount, ',') &&
           getline(file, sval)) {

            if (trim(sname).empty()) continue;

            hasAny = true;

            cout<< left
            << setw(18) << trim(sname)
            << setw(12) << trim(sdmd)   // Demand
            << setw(12) << trim(sdev)   // DevIndex
            << setw(10) << trim(ssafe)  // Safety
            << setw(10) << trim(scount) // Props
            << setw(20) <<setprecision(2) <<trim(sval)   // Value
            << endl;
        }

        file.close();

        if(!hasAny) {
            cout << "No sectors found. Populate sectors.csv first." << endl;
        }

        cout << string(90, '=') << "\n" << endl;

    }

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////
    //  Member 3: Functions //



    else if(action == "add_sector" && (int)cmd.size() > 1)
        s.addSector(cmd[1]);

    else if (action == "display_sectors")
        s.displayAll();

    else if (action == "simulate_market")
        m.simulateMarket();

    else if (action == "apply_shock")
        m.applyEconomicShock();

    else if (action == "show_market")
        m.showMarket();

    else if (action == "market_sectors")
        m.showMarketwithSectors();


    else if (action == "user_commands") {

        cout<<"\nUser & Account Commands:\n";
        cout<<"create_account <role> <name> <email>\n";
        cout<<"show <user_id>\n";
        cout<<"update_profile <user_id> <new_name> <new_email>\n";

        cout<<"\nWallet Commands:\n";
        cout<<"deposit <user_id> <amount>\n";
        cout<<"withdraw <user_id> <amount>\n";
        cout<<"transfer <sender_id> <receiver_id> <amount>\n";
        cout<<"transaction_history <user_id>\n";

        cout<<"\nProperty Buyer Commands:\n";
        cout<<"search_property_by_filter <user_id> <sector> <type>\n";
        cout<<"buy_property <user_id> <property_id>\n";

        cout<<"\nProperty Seller Commands:\n";
        cout<<"list_property <user_id> <agent_id> <property_id>\n";
        cout<<"remove_listing <user_id> <property_id>\n";
        cout<<"view_my_listings <user_id>\n";
        cout<<"update_property_price <user_id> <property_id> <new_price>\n";

        cout<<"\nGeneral Commands:\n";
        cout<<"view_agents\n";
        cout<<"exit\n";
    }

    else if(action== "property_commands"){
        
        cout<<"\n"<<string(78, '=')<<endl;
        cout<<"REAL ESTATE MANAGEMENT SYSTEM — COMMAND REFERENCE"<<endl;
        cout<<string(78, '=')<<endl;
        cout<<left<<"\n"<<setw(45)<<"COMMAND"<<"DESCRIPTION\n"<<endl;
        cout<<""<<setw(45)<<"add_property <Type> <Location> <Sector>"<<"Add new property (prompts for"<<endl;
        cout<<""<<setw(45)<<"<Price> <Area> <Age> <Cond> <OwnerID>"<<"type-specific extra fields)"<<endl;
        cout<<""<<setw(45)<<"remove_property <propID>"<<"Delete a property from all files"<<endl;
        cout<<""<<setw(45)<<"view_property <propID>"<<"Show raw common fields from file"<<endl;
        cout<<""<<setw(45)<<"display_property <propID>"<<"Polymorphic full display (type-aware)"<<endl;
        cout<<""<<setw(45)<<"house_details <propID>"<<"Show house-specific fields only"<<endl;
        cout<<""<<setw(45)<<"renovate <propID> <amount>"<<"Add investment, upgrade condition"<<endl;
        cout<<""<<setw(45)<<"upgrade_room <propID> <amount>"<<"House-only room upgrade"<<endl;
        cout<<""<<setw(45)<<"price_per_sqft <propID>"<<"Current price / area (sq ft)"<<endl;
        cout<<""<<setw(45)<<"calculate_price <propID>"<<"Market-adjusted price formula"<<endl;
        cout<<""<<setw(45)<<"yearly_maintenance <propID>"<<"1.5% of base price (Apt / Comm)"<<endl;
        cout<<""<<setw(45)<<"list_properties"<<"Summary table of all properties"<<endl;
        cout<<""<<setw(45)<<"list_sectors"<<"All sectors with live indices"<<endl;
        cout<<""<<setw(45)<<"help"<<"Show this reference screen"<<endl;
        cout<<""<<setw(45)<<"exit"<<"Quit the program"<<endl;
        cout<<"\n"<<string(78, '-')<<endl;
        cout<<"Types : House | Apartment | Commercial"<<endl;
        cout<<"Conditions : Bad | Good | Fair | Excellent"<<endl;
        cout<<"Tip : Wrap multi-word locations in double quotes."<<endl;
        cout<<"e.g.  add_property House \"Green Avenue\"SectorB ..."<<endl;
        cout<<string(78, '=')<<"\n"<<endl;
        
    }

    else if (action == "market_commands") {

        cout << "\nAvailable Commands:\n";
        cout << "add_sector <sector_name>\n";
        cout << "add_property <name> <sector> <type> <price>\n";
        cout << "display_sectors\n";
        cout << "simulate_market\n";
        cout << "apply_shock\n";
        cout << "show_market\n";
        cout << "exit\n";
    }

    else if(action=="customer_support"|| action=="help" || action=="chatbot" ){
        startHelpMode();
    }


    else if(action=="exit"){
        cout<<"Exiting the Program!"<<endl<<endl;
        exit(0);
    }

    else{
        cout<<"Unknown command"<<endl;
    }
}

void ASCII(){
            cout << R"(

                        @-                                --.                                %
                        @=                              .====:.                              #
                        @-                        --:  -==::===:                             %
                        @=                      . ===:===:*#:====.%%*                        #
                        @-                    .:- ===:=:=##+%=--=.%%*-+-                     #
                        @-                   :=-: ===. %%+#%=%%=..#%*:.*#                    %
                        @-                 :=-:=- =--*%*=%%%%#*##-+%*:=-=+=.                 #
                        @-               .==:===- .*%#=%%-.+.#%%+%#:+:=====*-                %
                        @-             .:--:..:.- **+*%%%+-*-%%%%:##-:. . -:+*:              #
                        @-                ==....- ==-%%%%#*#*%%%%:##*:    -= ..              %
                        @-                ===---- ==-%%%%    %%%%:##*::::.-=                 %
                        @=                ==.   - ==-%%%%.   %%%%:##*:... -=.                #
                        @-                =-    - ==-%%%%    %%%%:##*:.   -=                 %
                        @-                ==    : :::+***----***+.---:    -=.                #
                        @-                -. :=%%##%%%%%%%%%%%%%%##%%%%*-  :                 #
                        @-           .--=*#*++==++-:::..       ..::-===+++*#*==-.            #
                        @=         +#*-:..                                 ....:*#*.         #
                        @-      .=.   :::- =::. :-  -     -::.:::::-:.--.:-:.=::   .-:       %
                        @-            --.# %:.  +%. #.    *   *:  .* .%=: *  %               #
                        @-            -#*= %=-.===+ #.    *==  =*..* =--+ *  %++             #
                        @-            -- *.%*+-%..*.%++:  *++=+=*:.* +..*:*  %++.            #
                        @-                                                               .:..%
                        @-                                                               -=+-+
    )";

    cout << R"(
                                     _____            _   ______     _        _      
                                    |  __ \          | | |  ____|   | |      | |      
                                    | |__) |___  __ _| | | |__   ___| |_ __ _| |_ ___ 
                                    |  _  // _ \/ _` | | |  __| / __| __/ _` | __/ _ \
                                    |   | \ \  __/ (_| | | | |____\__ \ || (_| | || __/
                                    |_|  \_\___|\__,_|_| |______|___/\__\__,_|\__\___|
)" << endl;
}