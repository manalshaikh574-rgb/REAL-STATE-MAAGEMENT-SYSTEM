#include "market_system.h"
#include "user.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cstdlib>
#include <ctime>

//Creates the file if it is  not present or has no data
Market::Market(){

    ifstream check("database/market.csv");

    if (!check.is_open()) {
        ofstream file("database/market.csv");

        file << "0.95,0.85,0.04" << endl;
        file.close();
    }

    check.close();
}

//Updates data in the file

void Market::saveMarketData(double demand, double supply, double interest){

    ofstream file("database/market.csv");

    if (file.is_open()) {
        file << demand << "," << supply << "," << interest << endl;
        file.close();
    }
}

// Randomly changes the market factors(Either rise or decline)

void Market::simulateMarket(){

    ifstream file("database/market.csv");

    string d, s, i;
    double demand, supply, interest;

    if (getline(file, d, ',') &&
        getline(file, s, ',') &&
        getline(file, i)) {

        try {
            demand = stod(d);
            supply = stod(s);
            interest = stod(i);
        } catch (...) {
            cout << "Conversion error.\n";
            return;
        }
    }

    file.close();

    srand(time(0));

    demand += ((rand() % 7) - 3.5) / 100.0;
    supply += ((rand() % 7) - 3.5) / 100.0;
    interest += ((rand() % 7) - 3.5) / 100.0;

    saveMarketData(demand, supply, interest);

    cout<<"Market simulated successfully." << endl;
}

void Market::applyEconomicShock(){
    ifstream file("database/market.csv");

    string d, s, i;
    double demand, supply, interest;

    if (getline(file, d, ',') && getline(file, s, ',') && getline(file, i)) {
        demand = stod(d);
        supply = stod(s);
        interest = stod(i);
    }

    file.close();

    demand *= 0.90;
    supply *= 0.90;
    interest += 0.05;

    saveMarketData(demand, supply, interest);

    cout<<"Economic shock applied."<<endl;
}

//Show Market parameters

void Market::showMarket() {

    ifstream file("database/market.csv");

    if (!file.is_open()) {
        cout << "Error opening market.txt\n";
        return;
    }

    string demand, supply, interest;

    cout << "\n========== Market Data ==========\n";

    if (getline(file, demand, ',') &&
        getline(file, supply, ',') &&
        getline(file, interest)) {

        cout<<"Demand: " <<demand << endl;
        cout<<"Supply: " <<supply << endl;
        cout<<"Interest: " <<interest << endl;
    }

    else {
        cout << "No market data available.\n";
    }

    cout << "=================================\n";

    file.close();
}

void Market::showMarketwithSectors() {
    showMarket();                 // existing function
    sectorManager.displayAll();   // composed object
}

// ---------- SECTOR CLASS ----------

void Sector::addSector(string sector_name) {
    ifstream inFile("database/sectors.csv");

    string line, fName;
    bool exists = false;

    while (getline(inFile, line)) {
        stringstream ss(line);
        getline(ss, fName, ',');

        if (normalize(fName) == normalize(sector_name)) {
            exists=true;
            break;
        }
    }

    inFile.close();

    if (exists){
        cout << "Sector already exists." << endl;
        return;
    }

    ofstream outFile("database/sectors.csv", ios::app);

    outFile << sector_name << ",0.65,0.6,0.55,0,0" << endl;
    outFile.close();

    cout << "Sector created: " << sector_name << endl;
}

//Displays all sectors

void Sector::displayAll() {

    ifstream file("database/sectors.csv");

    bool isEmpty=true;

    if (!file.is_open()) {
        cout << "Error opening sectors.csv\n";
        return;
    }


    string name, demand, safety, development, properties, valuation;

    cout << "\n========== Sector Details ==========\n";

    while (getline(file, name, ',') &&
           getline(file, demand, ',') &&
           getline(file, safety, ',') &&                 //reads the file
           getline(file, development, ',') &&
           getline(file, properties, ',') &&
           getline(file, valuation)) {

        isEmpty = false;

        cout<<"Sector Name: " << name << endl;
        cout<<"Demand Level: " << demand << endl;
        cout<<"Safety Index: " << safety << endl;
        cout<<"Development Index: " << development << endl;
        cout<<"No of Properties: " << properties << endl;
        cout<<"Sector Valuation: "<< valuation << endl;
        cout<<"-------------------------------------"<<endl;
    }

    cout<<endl<<"===================================="<<endl;

    if(isEmpty){
        cout<<"No Sectors are present in the file!"<<endl;
    }

    file.close();
}